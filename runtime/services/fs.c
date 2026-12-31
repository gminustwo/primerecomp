// fsp-srv: RomFS as a raw storage image, save data and SD card backed by host directories.
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <pthread.h>

#include "../achievements.h"
#include "../costumes.h"
#include "../hle.h"
#include "../ipc.h"
#include "../romfs_build.h"
#include "../mods.h"
#include "../save_sync.h"

#define FS_PATH_NOT_FOUND MAKE_RESULT(2, 1)
#define FS_PATH_EXISTS MAKE_RESULT(2, 2)
#define FS_TARGET_LOCKED MAKE_RESULT(2, 7)
#define FS_NOT_EMPTY MAKE_RESULT(2, 8)

const char *g_save_dir = "save";

// ------------------------------------------------------------------ the base RomFS image
// The game reads its data as one raw RomFS image. It's served from the player's romfs/ folder: the header and tables
// laid out in memory (runtime/romfs_build.c), each file's bytes read from its own file, the gaps between files zeros -
// no image file on disk, so the game data isn't kept twice (issues #11, #15: setup kept romfs/ and the romfs.bin built
// from it, 6.8 GB each; as LAS Recomp has done since its Beta 5). A romfs.bin from an older version is used only when
// there's no folder.
static RomfsLayout g_base;
static bool g_base_open;
static int g_base_fd = -1;  // (an older version's romfs.bin)
static pthread_mutex_t g_base_lock = PTHREAD_MUTEX_INITIALIZER;
#define BASE_FDS 32  // files kept open (macOS allows 256 open files by default)
static struct { int file, fd; uint64_t used; } g_base_fds[BASE_FDS];
static uint64_t g_base_tick;

static int base_file_fd(int i) {  // (g_base_lock held)
    int slot = 0;
    for (int k = 0; k < BASE_FDS; k++) {
        if (g_base_fds[k].fd > 0 && g_base_fds[k].file == i) { g_base_fds[k].used = ++g_base_tick; return g_base_fds[k].fd; }
        if (g_base_fds[k].used < g_base_fds[slot].used) slot = k;
    }
    if (g_base_fds[slot].fd > 0) close(g_base_fds[slot].fd);
    int fd = open(g_base.files[i].path, O_RDONLY);
    g_base_fds[slot].file = i, g_base_fds[slot].fd = fd > 0 ? fd : 0, g_base_fds[slot].used = ++g_base_tick;
    return fd;
}

static uint64_t base_size(void) {
    if (g_base_fd >= 0) {
        struct stat sb;
        fstat(g_base_fd, &sb);
        return (uint64_t)sb.st_size;
    }
    return g_base.size;
}

// n bytes of the base image at off (past its end: zeros)
static ssize_t base_pread(void *dst_, uint64_t n, uint64_t off) {
    if (g_base_fd >= 0) return pread(g_base_fd, dst_, n, (off_t)off);
    uint8_t *dst = dst_;
    memset(dst, 0, n);
    uint64_t end = off + n;
    if (off < ROMFS_DATA_START) memcpy(dst, g_base.header + off, (end < ROMFS_DATA_START ? end : ROMFS_DATA_START) - off);
    uint64_t ta = g_base.tables_off, tb = ta + g_base.tables_size;
    if (off < tb && end > ta) {
        uint64_t a = off > ta ? off : ta, b = end < tb ? end : tb;
        memcpy(dst + (a - off), g_base.tables + (a - ta), b - a);
    }
    // the files overlapping [off, end): the first by binary search, then in order
    int lo = 0, hi = g_base.nfiles - 1, first = g_base.nfiles;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (g_base.files[mid].start + g_base.files[mid].size > off) first = mid, hi = mid - 1;
        else lo = mid + 1;
    }
    pthread_mutex_lock(&g_base_lock);
    for (int i = first; i < g_base.nfiles && g_base.files[i].start < end; i++) {
        const RomfsLayoutFile *f = &g_base.files[i];
        uint64_t a = off > f->start ? off : f->start, b = end < f->start + f->size ? end : f->start + f->size;
        if (a >= b) continue;
        int fd = base_file_fd(i);
        if (fd <= 0 || pread(fd, dst + (a - off), b - a, (off_t)(a - f->start)) != (ssize_t)(b - a)) {
            pthread_mutex_unlock(&g_base_lock);
            LOG("[fs] can't read %s\n", f->path);
            return -1;
        }
    }
    pthread_mutex_unlock(&g_base_lock);
    return (ssize_t)n;
}

static void base_close(void) {
    for (int k = 0; k < BASE_FDS; k++) if (g_base_fds[k].fd > 0) close(g_base_fds[k].fd);
    memset(g_base_fds, 0, sizeof g_base_fds);
    romfs_layout_free(&g_base);
    if (g_base_fd >= 0) close(g_base_fd);
    g_base_fd = -1;
    g_base_open = false;
}

// A romfs folder short of the game's files: each one named in the log (issue #34: one 20 files short crashed as the
// game started, in CPakFile::CheckLoaded, with nothing saying why)
static void log_odd_file(void *ctx, const char *path, long long have, unsigned long long want) {
    int *n = ctx;
    if ((*n)++ >= 40) return;
    if (have < 0) LOG("[fs] romfs: missing %s\n", path);
    else LOG("[fs] romfs: %s is %lld bytes, the game's is %llu\n", path, have, want);
}

static void base_open(void) {
    if (g_base_open) return;
    char path[1100], why[256] = "";
    snprintf(path, sizeof path, "%s/Worlds", g_romfs_dir);
    struct stat sb;
    if (stat(path, &sb) == 0 && romfs_layout(g_romfs_dir, &g_base, why, sizeof why)) {
        LOG("[fs] romfs: %d files served from %s\n", g_base.nfiles, g_romfs_dir);
        int odd = 0, wrong = 0, missing = romfs_check_files(g_romfs_dir, &wrong, log_odd_file, &odd);
        if (missing)
            LOG("[fs] romfs: %d of the game's %d files missing - the game can't start without them: set the game "
                "files up again on the start screen (from a new extract of the game's romfs)\n",
                missing, romfs_game_file_count());
        if (wrong) LOG("[fs] romfs: %d of the game's files at another size than v1.0.0's (changed, or cut short)\n", wrong);
        if (getenv("LARECOMP_ROMFS_VERIFY")) {  // (debug) the served image against a romfs.bin built before, byte for byte
            snprintf(path, sizeof path, "%s.bin", g_romfs_dir);
            int fd = open(path, O_RDONLY);
            struct stat bs;
            if (fd >= 0 && fstat(fd, &bs) == 0) {
                const uint64_t chunk = 8 << 20;
                uint8_t *a = malloc(chunk), *b = malloc(chunk);
                uint64_t bad = ~0ull, n = (uint64_t)bs.st_size;
                for (uint64_t o = 0; o < n && bad == ~0ull; o += chunk) {
                    uint64_t k = n - o < chunk ? n - o : chunk;
                    if (pread(fd, a, k, (off_t)o) != (ssize_t)k || base_pread(b, k, o) != (ssize_t)k) { bad = o; break; }
                    for (uint64_t i = 0; i < k; i++) if (a[i] != b[i]) { bad = o + i; break; }
                }
                LOG("[fs] verify: served image %llu bytes, %s %llu bytes: %s at %llx\n", (unsigned long long)g_base.size, path,
                    (unsigned long long)n, bad == ~0ull && n == g_base.size ? "identical" : "DIFFERENT",
                    (unsigned long long)(bad == ~0ull ? 0 : bad));
                free(a), free(b);
                close(fd);
            }
        }
    } else {
        snprintf(path, sizeof path, "%s.bin", g_romfs_dir);  // (an older version's image)
        g_base_fd = open(path, O_RDONLY);
        if (g_base_fd < 0) FATAL("cannot read the game data in %s %s(set up the game files on the start screen)\n",
                                 g_romfs_dir, why);
        LOG("[fs] romfs: %s (no romfs folder)\n", path);
    }
    g_base_open = true;
}

// ------------------------------------------------------------------ RomFS file index (offset -> path)
typedef struct { uint64_t start, size; char *path; int fd; const uint8_t *mem; } Overlay;
// in-image patches (copies of RomFS tables with changes): header, dir meta, file hash, file meta
typedef struct { uint64_t off, size; uint8_t *data; } Patch;
static Patch patches[8];
static int npatches;
static Overlay *ov;
static int ov_n, ov_cap;
static uint8_t *ov_meta;
static uint64_t ov_meta_off, ov_meta_size, ov_end;
// Lets the runtime see which game files are being streamed (e.g. which level is loading).
typedef struct { uint64_t off, size; char *path; uint32_t meta; } RomFile;
static RomFile *rom_files;
static int rom_nfiles;
static uint64_t rom_data_off;

// Reboot: the next seed builds its own index / overlay when the game opens the RomFS again.
RT_ON_RESET(fs_reset) {
    for (int i = 0; i < ov_n; i++) {
        if (ov[i].fd >= 0) close(ov[i].fd);
        free(ov[i].path);
    }
    for (int i = 0; i < npatches; i++) free(patches[i].data);  // (ov_meta and the extended table are among these)
    for (int i = 0; i < rom_nfiles; i++) free(rom_files[i].path);
    free(ov), free(rom_files);
    ov = NULL, ov_n = ov_cap = 0;
    ov_meta = NULL, ov_meta_off = ov_meta_size = ov_end = 0;
    npatches = 0;
    rom_files = NULL, rom_nfiles = 0, rom_data_off = 0;
    base_close();
    g_save_dir = "save";
}

static int rom_cmp(const void *a, const void *b) {
    const RomFile *x = a, *y = b;
    return x->off < y->off ? -1 : x->off > y->off;
}

static void rom_dir_path(const uint8_t *dmeta, uint32_t dsize, uint32_t dir, char *out, size_t cap) {
    char parts[16][256];
    int n = 0;
    while (dir != 0 && dir < dsize && n < 16) {  // root (offset 0) has an empty name
        uint32_t parent, namelen;
        memcpy(&parent, dmeta + dir, 4);
        memcpy(&namelen, dmeta + dir + 0x14, 4);
        if (namelen > 255) namelen = 255;
        memcpy(parts[n], dmeta + dir + 0x18, namelen);
        parts[n][namelen] = 0;
        n++;
        dir = parent;
    }
    out[0] = 0;
    for (int i = n - 1; i >= 0; i--) { strlcat(out, parts[i], cap); strlcat(out, "/", cap); }
}

// ---- files a seed ADDS (names the game's RomFS doesn't have: generated dungeon cells...). The game parses the
// RomFS tables itself, so they're extended: a copy of the file-meta table with the new entries appended (linked
// into their directory's file list and the name hash buckets) is placed past the end of the image, the header,
// directory table and hash table are patched to match. New files must go into existing directories.
static uint32_t romfs_hash(uint32_t parent, const char *name, uint32_t len) {
    uint32_t hash = parent ^ 123456789;
    for (uint32_t i = 0; i < len; i++) { hash = (hash >> 5) | (hash << 27); hash ^= (uint8_t)name[i]; }
    return hash;
}

static int path_cmp(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

// Replacement game files: the emulator mods switched on (runtime/mods.c, Mods tab), the highest first. A mod's
// romfs/<path> is served in place of the game's file of that path (the file table patched, in a copy, to point past
// the end of the image, where reads go to the mod's file), and its files the RomFS doesn't have are added to it, in
// folders it has (LAS Recomp's randomizer seeds came this way). When two mods have a file, the higher one's is used.
// Taken as the game opens its RomFS (rom_index): a change is used from the game's next start.
#define OV_MODS MODS_MAX
static char ov_root[OV_MODS][1100], ov_name[OV_MODS][256];
static int ov_nroots, ov_rep[OV_MODS], ov_add[OV_MODS], ov_cov[OV_MODS];
// ... and the player's costume and the original doors, added at the top of the RomFS (runtime/costumes.c)
static CostumeFile ov_costume[4];
static int ov_ncostume;

static bool overlay_file(const char *path, char *out, size_t cap) {
    bool found = false;
    for (int k = 0; k < ov_nroots; k++) {
        char p[1400];
        struct stat sb;
        snprintf(p, sizeof p, "%s/%s", ov_root[k], path);
        if (stat(p, &sb) || !S_ISREG(sb.st_mode)) continue;
        if (found) { ov_cov[k]++; continue; }  // (a higher mod has it)
        snprintf(out, cap, "%s", p);
        ov_rep[k]++;
        found = true;
    }
    return found;
}

typedef struct { char rel[1024]; char host[1200]; uint64_t size; int mod; } NewFile;  // (mod -1: a costume)

static void walk_new(const char *root, const char *rel, char **known, int nknown, NewFile **out, int *n, int *cap) {
    char dirp[1200];
    snprintf(dirp, sizeof dirp, "%s/%s", root, rel);
    DIR *d = opendir(dirp);
    if (!d) return;
    struct dirent *e;
    while ((e = readdir(d))) {
        if (e->d_name[0] == '.') continue;
        char r2[1024], h2[1200];
        snprintf(r2, sizeof r2, "%s%s%s", rel, rel[0] ? "/" : "", e->d_name);
        snprintf(h2, sizeof h2, "%s/%s", root, r2);
        struct stat sb;
        if (stat(h2, &sb)) continue;
        if (S_ISDIR(sb.st_mode)) { walk_new(root, r2, known, nknown, out, n, cap); continue; }
        const char *key = r2;
        if (bsearch(&key, known, nknown, sizeof *known, path_cmp)) continue;  // replaces an existing file
        if (*n == *cap) { *cap = *cap ? *cap * 2 : 64; *out = realloc(*out, sizeof **out * *cap); }
        strlcpy((*out)[*n].rel, r2, sizeof (*out)[*n].rel);
        strlcpy((*out)[*n].host, h2, sizeof (*out)[*n].host);
        (*out)[*n].size = (uint64_t)sb.st_size;
        (*n)++;
    }
    closedir(d);
}

// directory entry offset for "a/b/c" (NULL-terminated walk from the root, offset 0), -1 if missing
static int64_t dir_lookup(const uint8_t *dm, uint64_t dsz, const char *path) {
    uint32_t cur = 0;
    char buf[1024];
    strlcpy(buf, path, sizeof buf);
    for (char *tok = strtok(buf, "/"); tok; tok = strtok(NULL, "/")) {
        uint32_t child;
        memcpy(&child, dm + cur + 8, 4);
        while (child != 0xFFFFFFFFu && child + 0x18 <= dsz) {
            uint32_t nl;
            memcpy(&nl, dm + child + 0x14, 4);
            if (nl == strlen(tok) && !memcmp(dm + child + 0x18, tok, nl)) break;
            memcpy(&child, dm + child + 4, 4);
        }
        if (child == 0xFFFFFFFFu || child + 0x18 > dsz) return -1;
        cur = child;
    }
    return cur;
}

static void add_new_files(const uint64_t *h, const uint8_t *dmeta, uint64_t dsz, uint64_t fsz) {
    if (!ov_nroots && !ov_ncostume) return;
    char **known = malloc(sizeof *known * (rom_nfiles + 1));
    for (int i = 0; i < rom_nfiles; i++) known[i] = rom_files[i].path;
    qsort(known, rom_nfiles, sizeof *known, path_cmp);
    NewFile *nf = NULL;
    int n = 0, cap = 0;
    for (int k = 0; k < ov_nroots; k++) {  // (the highest mod first: a file a higher mod adds isn't a lower one's)
        int before = n;
        walk_new(ov_root[k], "", known, rom_nfiles, &nf, &n, &cap);
        int kept = before;
        for (int i = before; i < n; i++) {
            bool dup = false;
            for (int j = 0; j < before && !dup; j++) dup = !strcmp(nf[j].rel, nf[i].rel);
            if (dup) { ov_cov[k]++; continue; }
            nf[i].mod = k;
            if (kept != i) nf[kept] = nf[i];
            kept++;
        }
        n = kept;
    }
    free(known);
    for (int k = 0; k < ov_ncostume; k++) {
        struct stat sb;
        if (stat(ov_costume[k].host, &sb)) continue;
        if (n == cap) { cap = cap ? cap * 2 : 4; nf = realloc(nf, sizeof *nf * cap); }
        strlcpy(nf[n].rel, ov_costume[k].rel, sizeof nf[n].rel);
        strlcpy(nf[n].host, ov_costume[k].host, sizeof nf[n].host);
        nf[n].size = (uint64_t)sb.st_size, nf[n].mod = -1;
        n++;
    }
    if (!n) return;
    rom_files = realloc(rom_files, sizeof(RomFile) * (rom_nfiles + n));
    uint64_t hoff = h[5], hsz = h[6];
    uint8_t *dcopy = malloc(dsz), *hcopy = malloc(hsz), *head = malloc(0x50);
    memcpy(dcopy, dmeta, dsz);
    if (base_pread(hcopy, hsz, hoff) != (ssize_t)hsz || base_pread(head, 0x50, 0) != 0x50) return;
    // the file-meta table to extend: the override-patched copy if there is one
    const uint8_t *base_meta = ov_meta;
    uint8_t *tmp = NULL;
    if (!base_meta) { tmp = malloc(fsz); base_pread(tmp, fsz, h[7]); base_meta = tmp; }
    uint64_t extra = 0;
    for (int i = 0; i < n; i++) {
        const char *name = strrchr(nf[i].rel, '/');
        name = name ? name + 1 : nf[i].rel;
        extra += 0x20 + ((strlen(name) + 3) & ~3u);
    }
    uint64_t nsz = fsz + extra;
    uint8_t *meta = calloc(1, nsz);
    memcpy(meta, base_meta, fsz);
    free(tmp);
    if (!ov_end) ov_end = (base_size() + 0xF) & ~0xFull;
    uint64_t meta_at = ov_end;  // the new table first, then the new files' data
    uint64_t data_at = (meta_at + nsz + 0xF) & ~0xFull;
    uint32_t nb = (uint32_t)(hsz / 4);
    uint64_t o = fsz;
    int added = 0;
    for (int i = 0; i < n; i++) {
        char dirp[1024];
        strlcpy(dirp, nf[i].rel, sizeof dirp);
        char *slash = strrchr(dirp, '/');
        const char *name = slash ? slash + 1 : nf[i].rel;
        if (slash) *slash = 0; else dirp[0] = 0;
        int64_t dir = dir_lookup(dcopy, dsz, dirp);
        if (dir < 0) {
            LOG("[mods] %s (%s): the game has no such folder - not added\n", nf[i].rel,
                nf[i].mod < 0 ? "costume" : ov_name[nf[i].mod]);
            continue;
        }
        uint32_t nl = (uint32_t)strlen(name), d32 = (uint32_t)dir, entry = (uint32_t)o, child;
        memcpy(&child, dcopy + dir + 0xC, 4);  // dir's first file -> becomes our sibling
        uint64_t rel = data_at - rom_data_off, size = nf[i].size;
        uint32_t bucket = romfs_hash(d32, name, nl) % nb, prev;
        memcpy(&prev, hcopy + 4 * bucket, 4);
        memcpy(meta + o, &d32, 4);
        memcpy(meta + o + 4, &child, 4);
        memcpy(meta + o + 8, &rel, 8);
        memcpy(meta + o + 0x10, &size, 8);
        memcpy(meta + o + 0x18, &prev, 4);
        memcpy(meta + o + 0x1C, &nl, 4);
        memcpy(meta + o + 0x20, name, nl);
        memcpy(dcopy + dir + 0xC, &entry, 4);
        memcpy(hcopy + 4 * bucket, &entry, 4);
        o += 0x20 + ((nl + 3) & ~3u);
        if (ov_n == ov_cap) { ov_cap = ov_cap ? ov_cap * 2 : 256; ov = realloc(ov, sizeof *ov * ov_cap); }
        ov[ov_n++] = (Overlay){data_at, size, strdup(nf[i].host), -1, NULL};
        rom_files[rom_nfiles++] = (RomFile){data_at, size, strdup(nf[i].rel), entry};
        data_at = (data_at + size + 0xF) & ~0xFull;
        added++;
        if (nf[i].mod >= 0) ov_add[nf[i].mod]++;
    }
    // the new table goes before the new data (keep the overlay list sorted by start)
    if (ov_n == ov_cap) { ov_cap = ov_cap ? ov_cap * 2 : 256; ov = realloc(ov, sizeof *ov * ov_cap); }
    memmove(ov + (ov_n - added) + 1, ov + (ov_n - added), sizeof *ov * added);
    ov[ov_n - added] = (Overlay){meta_at, nsz, NULL, -1, meta};
    ov_n++;
    ov_end = data_at;
    uint64_t fmeta_off = meta_at, fmeta_size = o;
    memcpy(head + 7 * 8, &fmeta_off, 8);
    memcpy(head + 8 * 8, &fmeta_size, 8);
    patches[npatches++] = (Patch){0, 0x50, head};
    patches[npatches++] = (Patch){h[3], dsz, dcopy};
    patches[npatches++] = (Patch){hoff, hsz, hcopy};
    LOG("[fs] overlay: %d new romfs files\n", added);
    free(nf);
}

static void rom_index(void) {
    uint64_t h[10];
    if (base_pread(h, sizeof h, 0) != (ssize_t)sizeof h) return;
    mods_scan();  // (the mods folder as it is now, the Mods tab's order and switches)
    ov_nroots = mods_romfs_roots(ov_root, ov_name, OV_MODS);
    ov_ncostume = costumes_romfs_files(ov_costume, 4);
    memset(ov_rep, 0, sizeof ov_rep), memset(ov_add, 0, sizeof ov_add), memset(ov_cov, 0, sizeof ov_cov);
    // header: size, dir hash (off,size), dir meta (off,size), file hash (off,size), file meta (off,size), data off
    uint64_t doff = h[3], dsz = h[4], foff = h[7], fsz = h[8];
    rom_data_off = h[9];
    uint8_t *dmeta = malloc(dsz), *fmeta = malloc(fsz);
    if (base_pread(dmeta, dsz, doff) != (ssize_t)dsz || base_pread(fmeta, fsz, foff) != (ssize_t)fsz) return;
    int cap = 4096;
    rom_files = malloc(sizeof(RomFile) * cap);
    for (uint64_t o = 0; o + 0x20 <= fsz;) {
        uint32_t parent, namelen;
        uint64_t data, size;
        memcpy(&parent, fmeta + o, 4);
        memcpy(&data, fmeta + o + 8, 8);
        memcpy(&size, fmeta + o + 0x10, 8);
        memcpy(&namelen, fmeta + o + 0x1C, 4);
        char dir[1024], name[256];
        rom_dir_path(dmeta, (uint32_t)dsz, parent, dir, sizeof dir);
        uint32_t nl = namelen > 255 ? 255 : namelen;
        memcpy(name, fmeta + o + 0x20, nl);
        name[nl] = 0;
        if (rom_nfiles == cap) { cap *= 2; rom_files = realloc(rom_files, sizeof(RomFile) * cap); }
        char *path = malloc(strlen(dir) + nl + 1);
        strcpy(path, dir);
        strcat(path, name);
        rom_files[rom_nfiles++] = (RomFile){rom_data_off + data, size, path, (uint32_t)o};
        o += 0x20 + ((namelen + 3) & ~3u);
    }
    // Replacement files (overlay_dir): the file-meta table is patched (in a copy) to point them at data appended
    // past the end of the image; reads there go to host files.
    for (int i = 0; i < rom_nfiles; i++) {
        char host[1200];
        if (!overlay_file(rom_files[i].path, host, sizeof host)) continue;
        struct stat sb;
        if (stat(host, &sb)) continue;
        if (!ov_meta) {
            ov_meta = malloc(fsz);
            memcpy(ov_meta, fmeta, fsz);
            ov_meta_off = foff;
            ov_meta_size = fsz;
            ov_end = (base_size() + 0xF) & ~0xFull;
        }
        uint64_t rel = ov_end - rom_data_off, size = (uint64_t)sb.st_size;
        memcpy(ov_meta + rom_files[i].meta + 8, &rel, 8);
        memcpy(ov_meta + rom_files[i].meta + 0x10, &size, 8);
        if (ov_n == ov_cap) { ov_cap = ov_cap ? ov_cap * 2 : 256; ov = realloc(ov, sizeof *ov * ov_cap); }
        ov[ov_n].start = ov_end;
        ov[ov_n].size = size;
        ov[ov_n].path = strdup(host);
        ov[ov_n].fd = -1;
        ov[ov_n].mem = NULL;
        ov_n++;
        ov_end = (ov_end + size + 0xF) & ~0xFull;
    }
    if (ov_n) LOG("[fs] overlay: %d romfs files replaced\n", ov_n);
    if (ov_meta) { patches[npatches++] = (Patch){ov_meta_off, ov_meta_size, ov_meta}; }
    add_new_files(h, dmeta, dsz, fsz);
    for (int k = 0; k < ov_nroots; k++) mods_note_romfs(ov_name[k], ov_rep[k], ov_add[k], ov_cov[k]);
    qsort(rom_files, rom_nfiles, sizeof *rom_files, rom_cmp);
    free(dmeta);
    free(fmeta);
    LOG("[fs] romfs index: %d files\n", rom_nfiles);
}

// Virtual RomFS image read: original bytes, with the patched file table and appended replacement files.
static ssize_t romfs_read(uint8_t *dst, uint64_t size, uint64_t off) {
    if (!ov_n) return base_pread(dst, size, off);
    uint64_t done = 0;
    while (done < size) {
        uint64_t o = off + done, n = size - done;
        if (o >= ov[0].start) {  // appended region
            int i = 0;
            while (i < ov_n && !(o >= ov[i].start && o < ov[i].start + ((ov[i].size + 0xF) & ~0xFull))) i++;
            if (i == ov_n) { memset(dst + done, 0, n); done += n; break; }
            uint64_t in = o - ov[i].start, avail = ((ov[i].size + 0xF) & ~0xFull) - in;
            if (n > avail) n = avail;
            ssize_t r;
            if (ov[i].mem) {  // in-memory blob (the extended file table)
                r = in < ov[i].size ? (ssize_t)(n < ov[i].size - in ? n : ov[i].size - in) : 0;
                memcpy(dst + done, ov[i].mem + in, (size_t)r);
            } else {
                // (shared: a costume can be made again from its disc while the game wears it)
                if (ov[i].fd < 0) ov[i].fd = plat_open_shared(ov[i].path);
                r = in < ov[i].size ? pread(ov[i].fd, dst + done, n < ov[i].size - in ? n : ov[i].size - in, (off_t)in) : 0;
            }
            if (r < 0) r = 0;
            if ((uint64_t)r < n) memset(dst + done + r, 0, n - r);
        } else {
            if (o + n > ov[0].start) n = ov[0].start - o;
            ssize_t r = base_pread(dst + done, n, o);
            if (r < 0) r = 0;
            if ((uint64_t)r < n) memset(dst + done + r, 0, n - r);
            // overlay the patched tables (file meta, and with added files: header, dir meta, file hash)
            for (int k = 0; k < npatches; k++) {
                uint64_t a = o > patches[k].off ? o : patches[k].off;
                uint64_t b = o + n < patches[k].off + patches[k].size ? o + n : patches[k].off + patches[k].size;
                if (a < b) memcpy(dst + done + (a - o), patches[k].data + (a - patches[k].off), b - a);
            }
        }
        done += n;
    }
    return (ssize_t)done;
}

// Path of the RomFS file containing image offset `off` (NULL if none).
const char *romfs_file_at(uint64_t off) {
    int lo = 0, hi = rom_nfiles - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (off < rom_files[mid].off) hi = mid - 1;
        else if (off >= rom_files[mid].off + rom_files[mid].size) lo = mid + 1;
        else return rom_files[mid].path;
    }
    return NULL;
}

// ------------------------------------------------------------------ IStorage (raw RomFS image)
typedef struct { uint64_t size; } Storage;

static void storage(Service *s, IpcReq *req, IpcResp *resp) {
    Storage *st = s->state;
    switch (req->cmd) {
    case 0: {  // Read(offset, size) -> B buffer
        uint64_t off = IN(uint64_t, 0), size = IN(uint64_t, 8);
        IpcBuf *b = out_buf(req, 0);
        if (!b) { resp->result = MAKE_RESULT(2, 6001); break; }
        if (size > b->size) size = b->size;
        ssize_t n = romfs_read((uint8_t *)(uintptr_t)b->addr, size, off);
        if (n < 0) LOG("[fs] storage read failed at %llx: %s\n", off, strerror(errno));
        {
            const char *path = romfs_file_at(off);
            static const char *last;
            if (path && path != last) {
                last = path;
                if (getenv("LARECOMP_LOG_FILES")) LOG("[fs] read %s\n", path);
            }
        }
        static uint64_t reads, bytes;
        reads++;
        bytes += size;
        if ((reads & (reads - 1)) == 0) LOG("[fs] romfs reads: %llu (%llu KB)\n", reads, bytes >> 10);
        break;
    }
    case 4: OUT(uint64_t, 0) = ov_n ? ov_end : st->size; resp_size(resp, 8); break;  // GetSize
    default: LOG("[fs] IStorage cmd %u (ok)\n", req->cmd);
    }
}

static Service *open_romfs_storage(void) {
    if (!g_base_open) {
        base_open();
        rom_index();
    }
    Storage *st = calloc(1, sizeof *st);
    st->size = base_size();
    return service_new("IStorage(romfs)", storage, st);
}

// ------------------------------------------------------------------ host-directory filesystem
// Saves are all-or-nothing, as on the Switch (its save storage commits a mount's changes at once): a save file opened
// for writing works on a copy, <file>.pending, which the game's Commit syncs and renames over the file in one step. A
// crash or power loss mid-save leaves the last committed save, never a half-written one (the game writes the whole
// save.bin, 140 KB, at every save). Reads see the working copy until then, as the Switch's do; the save folder's
// listing never shows it. A copy left by a crash is dropped at the next mount: never committed, as on the Switch. The
// SD card mount writes in place. As LAS Recomp's e56bb74 / 1c805c2 (the files closed when the game closes them -
// Windows can't rename over a file that's still open).
// A save that can't be staged or committed is logged ("[save] SAVE FAILED") and the game is told it worked: its SDK
// aborts on a failed fs call (LAS Recomp 366d6a7), and the committed save stays as it was.
#define PENDING_MAX 16
typedef struct {
    char root[1024];
    bool journaled;                   // a save mount (not the SD card)
    bool live;                        // mounted and not closed yet (g_mount_lock)
    int npending;
    char pending[PENDING_MAX][1100];  // files with a working copy, to be swapped in at the Commit
} HostFs;
typedef struct { int fd; char path[1100]; } HostFile;
typedef struct { DIR *d; char path[1024]; int mode; bool journaled; } HostDir;

// The game mounts its save folder again for each save. A mount drops the working copies a crash left behind - never
// while another mount of the same folder is open: those could be its copies, mid-save.
static pthread_mutex_t g_mount_lock = PTHREAD_MUTEX_INITIALIZER;
#define LIVE_MOUNTS_MAX 16
static HostFs *g_live_mounts[LIVE_MOUNTS_MAX];
RT_ON_RESET(mounts_reset) {
    pthread_mutex_lock(&g_mount_lock);
    memset(g_live_mounts, 0, sizeof g_live_mounts);
    pthread_mutex_unlock(&g_mount_lock);
}

static bool is_pending_name(const char *name) {
    size_t l = strlen(name);
    return l > 8 && !strcmp(name + l - 8, ".pending");
}

// in -> out from the start (errno set on failure)
static bool copy_fd(int in, int out) {
    char buf[65536];
    ssize_t n;
    while ((n = read(in, buf, sizeof buf)) > 0)
        for (ssize_t done = 0; done < n;) {
            ssize_t w = write(out, buf + done, (size_t)(n - done));
            if (w < 0 && errno == EINTR) continue;
            if (w <= 0) { if (!w) errno = EIO; return false; }
            done += w;
        }
    return n == 0;
}

static bool copy_file(const char *from, const char *to) {
    int in = open(from, O_RDONLY);
    if (in < 0) return false;
    int out = open(to, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    bool ok = out >= 0 && copy_fd(in, out);
    int error = errno;
    close(in);
    if (out >= 0 && close(out)) { error = errno; ok = false; }
    errno = error;
    return ok;
}

// The working copy of save file p, made on its first open for writing (create): its slot in fs->pending and its path
// in out; -1 for the SD card, a file with none (create false), or (errno set) a copy that can't be made
static int pending_of(HostFs *fs, const char *p, bool create, char *out, size_t n) {
    if (!fs->journaled) return -1;
    snprintf(out, n, "%s.pending", p);
    for (int i = 0; i < fs->npending; i++) if (!strcmp(fs->pending[i], p)) return i;
    if (!create) return -1;
    if (fs->npending == PENDING_MAX) { errno = ENOSPC; return -1; }
    if (strlen(p) >= sizeof fs->pending[0]) { errno = ENAMETOOLONG; return -1; }
    if (!copy_file(p, out)) { int error = errno; unlink(out); errno = error; return -1; }
    snprintf(fs->pending[fs->npending], sizeof fs->pending[0], "%s", p);
    return fs->npending++;
}

static void pending_forget(HostFs *fs, int slot) {
    memmove(fs->pending[slot], fs->pending[slot + 1], (size_t)(fs->npending - slot - 1) * sizeof fs->pending[0]);
    fs->npending--;
}

static bool sync_file(const char *path) {
    int fd = open(path, O_RDWR);
    if (fd < 0) return false;
    bool ok = fsync(fd) == 0;
    int error = errno;
    if (close(fd)) return false;
    if (!ok) errno = error;
    return ok;
}

// A working copy renamed over its file. Windows refuses while another handle has the file open without letting it be
// deleted - save sync reading the save (runtime/save_sync.c), an antivirus scan: a few milliseconds, so tried again
// for up to a second.
static bool replace_saved(const char *work, const char *path) {
    for (int tries = 0;; tries++) {
        if (plat_replace_file(work, path)) return true;
        if (tries == 20) return false;
        plat_sleep_until_ns(plat_now_ns() + 50000000ull);
    }
}

// The game's Commit: each working copy synced and renamed over its file (then the folder synced, where that's how a
// rename reaches the disk). One that can't be is dropped, the committed file kept as it was.
static void commit_files(HostFs *fs) {
    for (int i = 0; i < fs->npending; i++) {
        const char *path = fs->pending[i];
        char work[1200];
        snprintf(work, sizeof work, "%s.pending", path);
        struct stat sb;
        if (stat(work, &sb)) { LOG("[save] %s: its working copy is gone (deleted with its folder?)\n", path); continue; }
        if (!sync_file(work) || !replace_saved(work, path)) {
            LOG("[save] SAVE FAILED: could not commit %s (%s) - not saved, the last committed save is kept\n", path,
                strerror(errno));
            unlink(work);
            continue;
        }
#ifndef _WIN32
        char dir[1100];
        snprintf(dir, sizeof dir, "%s", path);
        char *slash = strrchr(dir, '/');
        if (slash) {
            *slash = 0;
            int dfd = open(dir, O_RDONLY);
            if (dfd >= 0) { fsync(dfd); close(dfd); }
        }
#endif
        LOG("[save] committed %s (%lld bytes)\n", path, (long long)sb.st_size);
        if (fs->journaled) { extern void save_here_committed(const char *); save_here_committed(path); }
    }
    fs->npending = 0;
}

// ... with save sync told around it: it reads the save between commits, and uploads it once they stop
static void commit(HostFs *fs) {
    bool save = fs->journaled && fs->npending > 0;
    if (save) recomp_saves_write_begin();
    commit_files(fs);
    if (save) recomp_saves_write_end();
}

// The game closed the file / directory / mount: the host one too (they used to stay open for the whole run)
static void file_close(Service *s) {
    HostFile *f = s->state;
    if (f) { if (f->fd >= 0) close(f->fd); free(f); s->state = NULL; }
}
static void dir_close(Service *s) {
    HostDir *d = s->state;
    if (d) { if (d->d) closedir(d->d); free(d); s->state = NULL; }
}
static void fs_unmount(Service *s) {  // (the HostFs stays: a file opened through it may outlive it)
    HostFs *fs = s->state;
    pthread_mutex_lock(&g_mount_lock);
    for (int i = 0; fs && i < LIVE_MOUNTS_MAX; i++) if (g_live_mounts[i] == fs) g_live_mounts[i] = NULL;
    if (fs) fs->live = false;
    pthread_mutex_unlock(&g_mount_lock);
}

static const char *in_path(IpcReq *req, int i) {
    if (i < req->nx) return (const char *)(uintptr_t)req->x[i].addr;
    if (i < req->na) return (const char *)(uintptr_t)req->a[i].addr;
    return "";
}

static void host_path(HostFs *fs, const char *p, char *out, size_t n) {
    snprintf(out, n, "%s%s%s", fs->root, p[0] == '/' ? "" : "/", p);
}

static uint32_t errno_result(void) {
    if (errno == ENOENT || errno == ENOTDIR) return FS_PATH_NOT_FOUND;
    if (errno == EEXIST) return FS_PATH_EXISTS;
    if (errno == ENOTEMPTY) return FS_NOT_EMPTY;
    return MAKE_RESULT(2, 4000);
}

// files under the host save directory (logged)
static bool is_save_path(const char *p) { return !strncmp(p, g_save_dir, strlen(g_save_dir)); }

static void file(Service *s, IpcReq *req, IpcResp *resp) {
    HostFile *f = s->state;
    switch (req->cmd) {
    case 0: {  // Read(option, offset, size) -> B
        int64_t off = IN(int64_t, 8), size = IN(int64_t, 16);
        IpcBuf *b = out_buf(req, 0);
        if ((uint64_t)size > b->size) size = (int64_t)b->size;
        ssize_t n = pread(f->fd, (void *)(uintptr_t)b->addr, (size_t)size, off);
        if (is_save_path(f->path)) {
            LOG("[save] read %s off %lld size %lld -> guest %llx\n", f->path, (long long)off, (long long)size, (unsigned long long)b->addr);
            // (a save loaded: what it holds isn't earned again - runtime/hle/achievements.c)
            const char *name = strrchr(f->path, '/');
            if (off == 0 && n > 0 && name && !strcmp(name + 1, "save.bin")) {
                achievements_save_read();
                extern void save_here_save_read(const char *);  // (runtime/hle/saveanywhere.c: back to the saved spot)
                save_here_save_read(f->path);
            }
        }
        OUT(int64_t, 0) = n < 0 ? 0 : n;
        resp_size(resp, 8);
        break;
    }
    case 1: {  // Write(option, offset, size) <- A
        int64_t off = IN(int64_t, 8), size = IN(int64_t, 16);
        IpcBuf *a = in_buf(req, 0);
        if (is_save_path(f->path))
            LOG("[save] write %s off %lld size %lld <- guest %llx\n", f->path, (long long)off, (long long)size, (unsigned long long)a->addr);
        if (pwrite(f->fd, (void *)(uintptr_t)a->addr, (size_t)size, off) < 0) resp->result = errno_result();
        break;
    }
    case 2: fsync(f->fd); break;
    case 3: if (ftruncate(f->fd, IN(int64_t, 0))) resp->result = errno_result(); break;
    case 4: {
        struct stat sb;
        fstat(f->fd, &sb);
        OUT(int64_t, 0) = sb.st_size;
        resp_size(resp, 8);
        break;
    }
    default: LOG("[fs] IFile cmd %u (ok)\n", req->cmd);
    }
}

static void directory(Service *s, IpcReq *req, IpcResp *resp) {
    HostDir *d = s->state;
    switch (req->cmd) {
    case 0: {  // Read -> B buffer of 0x310-byte entries
        IpcBuf *b = out_buf(req, 0);
        uint8_t *out = (uint8_t *)(uintptr_t)b->addr;
        int64_t max = (int64_t)(b->size / 0x310), n = 0;
        struct dirent *e;
        while (n < max && (e = readdir(d->d))) {
            if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
            if (d->journaled && is_pending_name(e->d_name)) continue;  // (a working copy: not one of the game's files)
#ifdef _WIN32  // no d_type
            char full[2048];
            struct stat es;
            snprintf(full, sizeof full, "%s/%s", d->path, e->d_name);
            bool isdir = !stat(full, &es) && S_ISDIR(es.st_mode);
#else
            bool isdir = e->d_type == DT_DIR;
#endif
            if ((isdir && !(d->mode & 1)) || (!isdir && !(d->mode & 2))) continue;
            uint8_t *ent = out + n * 0x310;
            memset(ent, 0, 0x310);
            strncpy((char *)ent, e->d_name, 0x300);
            ent[0x304] = isdir ? 0 : 1;
            if (!isdir) {  // (the size its working copy has, mid-save)
                char p[2048];
                struct stat sb;
                snprintf(p, sizeof p, "%s/%s.pending", d->path, e->d_name);
                if (!d->journaled || stat(p, &sb)) {
                    snprintf(p, sizeof p, "%s/%s", d->path, e->d_name);
                    if (stat(p, &sb)) sb.st_size = 0;
                }
                *(int64_t *)(ent + 0x308) = sb.st_size;
            }
            n++;
        }
        OUT(int64_t, 0) = n;
        resp_size(resp, 8);
        break;
    }
    case 1: {  // GetEntryCount
        long pos = telldir(d->d);
        rewinddir(d->d);
        int64_t n = 0;
        struct dirent *e;
        while ((e = readdir(d->d)))
            if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..") && !(d->journaled && is_pending_name(e->d_name))) n++;
        seekdir(d->d, pos);
        OUT(int64_t, 0) = n;
        resp_size(resp, 8);
        break;
    }
    }
}

static int rm_rf(const char *p, bool keep_root) {
    DIR *d = opendir(p);
    if (!d) return unlink(p);
    struct dirent *e;
    while ((e = readdir(d))) {
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        char c[2048];
        snprintf(c, sizeof c, "%s/%s", p, e->d_name);
        rm_rf(c, false);
    }
    closedir(d);
    return keep_root ? 0 : rmdir(p);
}

static void filesystem(Service *s, IpcReq *req, IpcResp *resp) {
    HostFs *fs = s->state;
    char p[2048], p2[2048];
    host_path(fs, in_path(req, 0), p, sizeof p);
    switch (req->cmd) {
    case 0: {  // CreateFile(option, size)
        int fd = open(p, O_CREAT | O_EXCL | O_RDWR, 0644);
        if (fd < 0) { resp->result = errno_result(); break; }
        if (ftruncate(fd, IN(int64_t, 8))) resp->result = errno_result();
        close(fd);
        break;
    }
    case 1: {  // DeleteFile (its working copy too)
        char work[2100];
        int slot = pending_of(fs, p, false, work, sizeof work);
        if (slot >= 0) unlink(work), pending_forget(fs, slot);
        if (unlink(p)) resp->result = errno_result();
        break;
    }
    case 2: if (mkdir(p, 0755)) resp->result = errno_result(); break;
    case 3: if (rmdir(p)) resp->result = errno_result(); break;
    case 4: if (rm_rf(p, false)) resp->result = errno_result(); break;
    case 5: case 6: {  // RenameFile / RenameDirectory (a file's working copy goes with it)
        host_path(fs, in_path(req, 1), p2, sizeof p2);
        if (rename(p, p2)) { resp->result = errno_result(); break; }
        char work[2100], work2[2200];
        int slot = req->cmd == 5 ? pending_of(fs, p, false, work, sizeof work) : -1;
        if (slot >= 0) {
            snprintf(work2, sizeof work2, "%s.pending", p2);
            if (strlen(p2) < sizeof fs->pending[0] && !rename(work, work2))
                snprintf(fs->pending[slot], sizeof fs->pending[0], "%s", p2);
            else unlink(work), pending_forget(fs, slot);
        }
        break;
    }
    case 7: {  // GetEntryType
        struct stat sb;
        if (stat(p, &sb)) { resp->result = FS_PATH_NOT_FOUND; break; }
        OUT(uint32_t, 0) = S_ISDIR(sb.st_mode) ? 0 : 1;
        resp_size(resp, 4);
        break;
    }
    case 8: {  // OpenFile(mode): a save file opened for writing works on its working copy; reads see one made already
        uint32_t mode = IN(uint32_t, 0);
        char work[2100];
        struct stat sb;
        if (fs->journaled && !stat(p, &sb)) {
            int slot = pending_of(fs, p, (mode & 2) != 0, work, sizeof work);
            if (slot >= 0) snprintf(p, sizeof p, "%s", work);
            else if (mode & 2)
                LOG("[save] SAVE FAILED: could not make a working copy of %s (%s) - writing it in place\n", p,
                    strerror(errno));
        }
        int fd = open(p, (mode & 2) ? O_RDWR : O_RDONLY);
        if (fd < 0) { resp->result = errno_result(); break; }
        HostFile *f = calloc(1, sizeof *f);
        f->fd = fd;
        strlcpy(f->path, p, sizeof f->path);
        Service *fsvc = service_new("IFile", file, f);
        fsvc->on_close = file_close;
        ipc_return_object(resp, fsvc);
        break;
    }
    case 9: {  // OpenDirectory(mode)
        DIR *d = opendir(p);
        if (!d) { resp->result = errno_result(); break; }
        HostDir *hd = calloc(1, sizeof *hd);
        hd->d = d;
        hd->mode = (int)IN(uint32_t, 0);
        hd->journaled = fs->journaled;
        snprintf(hd->path, sizeof hd->path, "%s", p);
        Service *dsvc = service_new("IDirectory", directory, hd);
        dsvc->on_close = dir_close;
        ipc_return_object(resp, dsvc);
        break;
    }
    case 10: commit(fs); break;  // Commit (always a success for the game: see the save notes above)
    case 11: case 12: OUT(int64_t, 0) = 0x40000000; resp_size(resp, 8); break;
    case 13: rm_rf(p, true); break;
    case 14: memset(resp->data, 0, 0x20); resp_size(resp, 0x20); break;
    default: LOG("[fs] IFileSystem cmd %u (ok)\n", req->cmd);
    }
}

static Service *open_host_fs(const char *sub) {
    HostFs *fs = calloc(1, sizeof *fs);
    if (getenv("LARECOMP_SAVE_DIR")) g_save_dir = getenv("LARECOMP_SAVE_DIR");  // test runs use a scratch copy
    snprintf(fs->root, sizeof fs->root, "%s/%s", g_save_dir, sub);
    char cmd[1200];
    snprintf(cmd, sizeof cmd, "%s", fs->root);
    for (char *q = cmd + 1; *q; q++)
        if (*q == '/') { *q = 0; mkdir(cmd, 0755); *q = '/'; }
    mkdir(cmd, 0755);
    fs->journaled = strcmp(sub, "sdcard") != 0;
    pthread_mutex_lock(&g_mount_lock);
    bool other_live = false;
    for (int i = 0; i < LIVE_MOUNTS_MAX; i++)
        if (g_live_mounts[i] && !strcmp(g_live_mounts[i]->root, fs->root)) other_live = true;
    if (fs->journaled && other_live) LOG("[save] %s is still mounted: its working copies are left alone\n", fs->root);
    if (fs->journaled && !other_live) {  // (a working copy a crash left: never committed - dropped, as on the Switch)
        DIR *d = opendir(fs->root);
        struct dirent *e;
        while (d && (e = readdir(d))) {
            if (!is_pending_name(e->d_name)) continue;
            char stale[1300];
            snprintf(stale, sizeof stale, "%s/%s", fs->root, e->d_name);
            LOG("[save] dropping uncommitted %s\n", stale);
            unlink(stale);
        }
        if (d) closedir(d);
    }
    for (int i = 0; fs->journaled && i < LIVE_MOUNTS_MAX; i++)
        if (!g_live_mounts[i]) { g_live_mounts[i] = fs, fs->live = true; break; }
    pthread_mutex_unlock(&g_mount_lock);
    LOG("[fs] mounted host directory %s\n", fs->root);
    Service *svc = service_new("IFileSystem", filesystem, fs);
    svc->on_close = fs_unmount;
    return svc;
}

// ------------------------------------------------------------------ the game's files, apart from the game's reads
// A game file's bytes by its romfs path ("Worlds/..."), from the romfs folder - through handles of their own: the game
// may be reading at the same time, and its base image is opened only when it starts (runtime/nvn/vulkan/exec.c: the
// shipped shader list, on the start screen). An older version's romfs.bin isn't read here.
typedef struct GameFiles { char dir[1100]; } GameFiles;

GameFiles *game_files_open(void) {
    if (!g_romfs_dir) return NULL;
    char p[1100];
    struct stat sb;
    snprintf(p, sizeof p, "%s/Worlds", g_romfs_dir);
    if (stat(p, &sb) != 0) return NULL;
    GameFiles *g = calloc(1, sizeof *g);
    if (g) snprintf(g->dir, sizeof g->dir, "%s", g_romfs_dir);  // (each file opened as it's read)
    return g;
}

bool game_files_read(GameFiles *g, const char *path, uint64_t off, void *dst, uint64_t n) {
    char p[1300];
    snprintf(p, sizeof p, "%s/%s", g->dir, path);
    int fd = open(p, O_RDONLY);
    if (fd < 0) return false;
    uint64_t done = 0;
    while (done < n) {
        ssize_t r = pread(fd, (uint8_t *)dst + done, n - done, (off_t)(off + done));
        if (r <= 0) break;
        done += (uint64_t)r;
    }
    close(fd);
    return done == n;
}

int64_t game_files_size(GameFiles *g, const char *path) {  // -1: no such file
    char p[1300];
    struct stat sb;
    snprintf(p, sizeof p, "%s/%s", g->dir, path);
    return stat(p, &sb) ? -1 : (int64_t)sb.st_size;
}

void game_files_close(GameFiles *g) {
    free(g);
}

// ------------------------------------------------------------------ fsp-srv
SERVICE("fsp-srv", fsp_srv) {
    (void)s;
    switch (req->cmd) {
    case 1: break;  // SetCurrentProcess
    case 18: ipc_return_object(resp, open_host_fs("sdcard")); break;
    case 22: break;  // CreateSaveDataFileSystem
    case 51: case 53: {  // OpenSaveDataFileSystem(space, attribute)
        uint8_t type = IN(uint8_t, 0x8 + 0x18);  // attribute.type
        char sub[64];
        snprintf(sub, sizeof sub, "save_%u", type);
        ipc_return_object(resp, open_host_fs(sub));
        break;
    }
    case 200: ipc_return_object(resp, open_romfs_storage()); break;  // OpenDataStorageByCurrentProcess
    case 202:  // OpenDataStorageByDataId (system data archives)
        LOG("[fs] OpenDataStorageByDataId %llx (not available)\n", IN(uint64_t, 8));
        resp->result = MAKE_RESULT(2, 1001);
        break;
    case 1005: OUT(uint32_t, 0) = 0; resp_size(resp, 4); break;  // GetGlobalAccessLogMode
    case 1003: case 1004: case 1006: break;
    case 1011: memset(resp->data, 0, 0x10); resp_size(resp, 0x10); break;
    default: LOG("[fs] fsp-srv cmd %u (ok)\n", req->cmd);
    }
}
