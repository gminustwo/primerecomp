// Nintendo Switch .nup game packages (nup.h): the game's own files, extracted and packed in one file, as RecompLauncher
// reads them (its src-tauri/src/nup.rs; little-endian):
//   0x00  "NUP\x01"; 0x40: u64 the whole file's size (0: not given)
//   0x80  the table of contents: "TOC\x01", u32 titles, u64 dirs, u64 files, u64 the names' offset from 0x80, u64 their size
//   0xb0  the titles, 0x40 bytes each: u64 title ID, u32 root dir, u32 exefs dir, u32 romfs dir, u32 version
//         then the dirs, 24 bytes each: u32 name offset, u32 name length, u32 first child, u32 children, u64
//         then the files, 80 bytes each: u32 name offset, u32 name length, u64 size, u64 data offset (from the file's
//         start), u64 stored size, a hash, and at +64 u8 how it's stored: 0 as is, 1 zstd
//         then the children lists (u32 nodes: below the dirs' count a dir, else a file) and the names
// Nothing is encrypted: no keys. Setup unpacks one title - the one whose exefs/main (an NSO; its module ID at 0x40) is
// the build it needs - into its own exefs and romfs folders (runtime/ui/launcher.mm), the rest as from a copied folder.
// A package's contents are the player's file, not trusted: every table read is bounded, and names that would leave
// the folder they belong in ("..", "/", "\", ":") make the package unreadable.
#include "nup.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define nup_mkdir(p) _mkdir(p)
#define nup_seek(f, o, w) _fseeki64(f, (__int64)(o), w)
#define nup_tell(f) ((uint64_t)_ftelli64(f))
#else
#include <sys/types.h>
#include <unistd.h>
#define nup_mkdir(p) mkdir(p, 0755)
#define nup_seek(f, o, w) fseeko(f, (off_t)(o), w)
#define nup_tell(f) ((uint64_t)ftello(f))
#endif

#include "../third_party/zstd/zstd.h"

#define NONE 0xffffffffu
#define CHUNK (1u << 20)

typedef struct {
    FILE *f;
    uint64_t len;
    uint32_t nt;
    uint64_t nd, nf, nk, ssz;
    uint8_t *titles, *dirs, *files, *names;
    uint32_t *kids;
    uint64_t total, done;
    void (*progress)(uint64_t done, uint64_t total);
    uint8_t *in, *out;
    ZSTD_DCtx *z;
    int err;
    char *why;
    size_t why_size;
} Pkg;

static uint32_t u32le(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }
static uint64_t u64le(const uint8_t *b) { return u32le(b) | (uint64_t)u32le(b + 4) << 32; }

static int fail(Pkg *p, int code, const char *fmt, ...) {
    if (!p->err) {
        p->err = code;
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(p->why, p->why_size, fmt, ap);
        va_end(ap);
    }
    return p->err;
}

static bool rd(Pkg *p, uint64_t off, void *dst, size_t n) {
    return off <= p->len && n <= p->len - off && nup_seek(p->f, off, SEEK_SET) == 0 && fread(dst, 1, n, p->f) == n;
}

static uint8_t *rd_alloc(Pkg *p, uint64_t off, uint64_t n) {
    uint8_t *b = malloc(n ? n : 1);
    if (b && !rd(p, off, b, n)) free(b), b = NULL;
    return b;
}

// (Android's picker gives an open file, not a path: "fd:<number>", which stays the caller's to close)
static FILE *open_package(const char *path) {
#ifndef _WIN32
    if (!strncmp(path, "fd:", 3)) {
        int fd = dup(atoi(path + 3));
        FILE *f = fd >= 0 ? fdopen(fd, "rb") : NULL;
        if (!f && fd >= 0) close(fd);
        if (f) rewind(f);
        return f;
    }
#endif
    return fopen(path, "rb");
}

bool nup_is_package(const char *path) {
    FILE *f = open_package(path);
    uint8_t m[4] = {0};
    bool yes = f && fread(m, 1, 4, f) == 4 && !memcmp(m, "NUP\x01", 4);
    if (f) fclose(f);
    return yes;
}

// A node's name, checked: a plain file or folder name. false: missing or unsafe.
static bool node_name(Pkg *p, const uint8_t *rec, char *out, size_t cap) {
    uint32_t off = u32le(rec), n = u32le(rec + 4);
    if (!n || n >= cap || (uint64_t)off + n > p->ssz) return false;
    memcpy(out, p->names + off, n);
    out[n] = 0;
    if (!strcmp(out, ".") || !strcmp(out, "..")) return false;
    for (uint32_t i = 0; i < n; i++)
        if (out[i] == '/' || out[i] == '\\' || out[i] == ':' || out[i] == 0) return false;
    return true;
}

static const uint8_t *dir_rec(Pkg *p, uint64_t i) { return i < p->nd ? p->dirs + 24 * i : NULL; }
static const uint8_t *file_rec(Pkg *p, uint64_t i) { return i < p->nf ? p->files + 80 * i : NULL; }

// The children of dir d: their nodes (first, count) within the children lists; false: out of bounds
static bool children(Pkg *p, uint32_t d, uint64_t *first, uint64_t *count) {
    const uint8_t *r = dir_rec(p, d);
    if (!r) return false;
    *first = u32le(r + 8), *count = u32le(r + 12);
    return *first <= p->nk && *count <= p->nk - *first;
}

// Decodes the file's data from its start into out, `want` bytes at most (or to its size); its first bytes, or all of
// it to the writer. write(ctx, data, n) false: stop with NUP_WRITE.
static int file_data(Pkg *p, const uint8_t *fr, uint64_t want, bool (*write)(void *ctx, const void *d, size_t n),
                     void *ctx) {
    uint64_t size = u64le(fr + 8), off = u64le(fr + 16), stored = u64le(fr + 24), got = 0;
    uint8_t codec = fr[64];
    if (want > size) want = size;
    if (off > p->len || stored > p->len - off) return fail(p, NUP_UNREADABLE, "a file's data is past the package's end");
    if (codec == 0) {
        if (stored < size) return fail(p, NUP_UNREADABLE, "a file is shorter than its size");
        if (nup_seek(p->f, off, SEEK_SET)) return fail(p, NUP_UNREADABLE, "can't read the package");
        while (got < want) {
            size_t n = want - got < CHUNK ? (size_t)(want - got) : CHUNK;
            if (fread(p->out, 1, n, p->f) != n) return fail(p, NUP_UNREADABLE, "can't read the package");
            if (!write(ctx, p->out, n)) return fail(p, NUP_WRITE, "a game file couldn't be written");
            got += n;
        }
        return 0;
    }
    if (codec != 1) return fail(p, NUP_UNREADABLE, "a file is stored a way this version can't read (%u)", codec);
    if (!p->z && !(p->z = ZSTD_createDCtx())) return fail(p, NUP_UNREADABLE, "out of memory");
    ZSTD_DCtx_reset(p->z, ZSTD_reset_session_only);
    if (nup_seek(p->f, off, SEEK_SET)) return fail(p, NUP_UNREADABLE, "can't read the package");
    uint64_t left = stored;
    size_t last = 1;  // (ZSTD_decompressStream: 0 once a frame has ended)
    ZSTD_inBuffer in = {p->in, 0, 0};
    while (got < want) {
        if (in.pos == in.size) {
            if (!left) break;
            size_t n = left < CHUNK ? (size_t)left : CHUNK;
            if (fread(p->in, 1, n, p->f) != n) return fail(p, NUP_UNREADABLE, "can't read the package");
            in.size = n, in.pos = 0, left -= n;
        }
        ZSTD_outBuffer out = {p->out, CHUNK, 0};
        last = ZSTD_decompressStream(p->z, &out, &in);
        if (ZSTD_isError(last)) return fail(p, NUP_UNREADABLE, "a file's data is damaged (%s)", ZSTD_getErrorName(last));
        if (out.pos > size - got) return fail(p, NUP_UNREADABLE, "a file holds more than its size");
        size_t n = out.pos < want - got ? out.pos : (size_t)(want - got);
        if (n && !write(ctx, p->out, n)) return fail(p, NUP_WRITE, "a game file couldn't be written");
        got += out.pos;
        if (!out.pos && in.pos == in.size && !left) break;
    }
    if (got < want) return fail(p, NUP_UNREADABLE, "a file is shorter than its size");
    if (want == size && last != 0) return fail(p, NUP_UNREADABLE, "a file's data is cut short");
    return 0;
}

typedef struct { uint8_t *b; size_t n, cap; } Mem;
static bool to_mem(void *ctx, const void *d, size_t n) {
    Mem *m = ctx;
    size_t k = n < m->cap - m->n ? n : m->cap - m->n;
    memcpy(m->b + m->n, d, k), m->n += k;
    return true;
}

typedef struct { Pkg *p; FILE *f; } Out;
static bool to_file(void *ctx, const void *d, size_t n) {
    Out *o = ctx;
    if (fwrite(d, 1, n, o->f) != n) return false;
    o->p->done += n;
    if (o->p->progress) o->p->progress(o->p->done, o->p->total);
    return true;
}

// The node of the file or dir called `name` among dir d's children; NONE when there's none
static uint32_t child_named(Pkg *p, uint32_t d, const char *name, bool want_dir) {
    uint64_t first, count;
    if (!children(p, d, &first, &count)) return NONE;
    for (uint64_t k = 0; k < count; k++) {
        uint64_t node = p->kids[first + k];
        bool is_dir = node < p->nd;
        const uint8_t *r = is_dir ? dir_rec(p, node) : file_rec(p, node - p->nd);
        char n[256];
        if (r && is_dir == want_dir && node_name(p, r, n, sizeof n) && !strcmp(n, name)) return (uint32_t)node;
    }
    return NONE;
}

static int tree_bytes(Pkg *p, uint32_t d, int depth, uint64_t *sum) {
    uint64_t first, count;
    if (depth > 32 || !children(p, d, &first, &count)) return fail(p, NUP_UNREADABLE, "its folders are damaged");
    for (uint64_t k = 0; k < count; k++) {
        uint64_t node = p->kids[first + k];
        if (node < p->nd) {
            if (tree_bytes(p, (uint32_t)node, depth + 1, sum)) return p->err;
        } else if (node - p->nd < p->nf) {
            *sum += u64le(file_rec(p, node - p->nd) + 8);
        } else {
            return fail(p, NUP_UNREADABLE, "its folders are damaged");
        }
    }
    return 0;
}

static int extract_tree(Pkg *p, uint32_t d, const char *dst, int depth) {
    uint64_t first, count;
    if (depth > 32 || !children(p, d, &first, &count)) return fail(p, NUP_UNREADABLE, "its folders are damaged");
    nup_mkdir(dst);
    struct stat st;
    if (stat(dst, &st) || !S_ISDIR(st.st_mode)) return fail(p, NUP_WRITE, "can't make the folder %s", dst);
    for (uint64_t k = 0; k < count; k++) {
        uint64_t node = p->kids[first + k];
        bool is_dir = node < p->nd;
        const uint8_t *r = is_dir ? dir_rec(p, node) : file_rec(p, node - p->nd);
        char name[256], path[4096];
        if (!r || !node_name(p, r, name, sizeof name)) return fail(p, NUP_UNREADABLE, "a file in it has no usable name");
        if (snprintf(path, sizeof path, "%s/%s", dst, name) >= (int)sizeof path)
            return fail(p, NUP_WRITE, "a path is too long: %s/%s", dst, name);
        if (is_dir) {
            if (extract_tree(p, (uint32_t)node, path, depth + 1)) return p->err;
            continue;
        }
        Out o = {p, fopen(path, "wb")};
        if (!o.f) return fail(p, NUP_WRITE, "can't write %s", path);
        int e = file_data(p, r, UINT64_MAX, to_file, &o);
        if (fclose(o.f) && !e) e = fail(p, NUP_WRITE, "can't write %s", path);
        if (e) return e;
    }
    return 0;
}

static int load(Pkg *p, const char *path) {
    if (!(p->f = open_package(path))) return fail(p, NUP_NOT_PACKAGE, "can't open %s", path);
    if (nup_seek(p->f, 0, SEEK_END)) return fail(p, NUP_UNREADABLE, "can't read the package");
    p->len = nup_tell(p->f);
    uint8_t head[0xb0];
    if (!rd(p, 0, head, sizeof head) || memcmp(head, "NUP\x01", 4)) return fail(p, NUP_NOT_PACKAGE, "not a .nup package");
    uint64_t declared = u64le(head + 0x40);
    if (declared && p->len < declared)
        return fail(p, NUP_UNREADABLE, "the package is incomplete: it is %llu MB and its header says %llu MB",
                    (unsigned long long)(p->len >> 20), (unsigned long long)(declared >> 20));
    const uint8_t *toc = head + 0x80;
    if (memcmp(toc, "TOC\x01", 4)) return fail(p, NUP_UNREADABLE, "its table of contents is damaged");
    p->nt = u32le(toc + 4), p->nd = u64le(toc + 8), p->nf = u64le(toc + 16);
    uint64_t soff = u64le(toc + 24);
    p->ssz = u64le(toc + 32);
    if (!p->nt || p->nt > 64 || !p->nd || p->nd > 1u << 24 || p->nf > 1u << 24 || soff > p->len || p->ssz > p->len)
        return fail(p, NUP_UNREADABLE, "its table of contents is damaged");
    uint64_t dirs_at = 0xb0 + 0x40ull * p->nt, files_at = dirs_at + 24 * p->nd, kids_at = files_at + 80 * p->nf;
    uint64_t names_at = 0x80 + soff;
    if (kids_at > names_at || names_at + p->ssz > p->len || names_at + p->ssz > (1ull << 30))
        return fail(p, NUP_UNREADABLE, "its table of contents is damaged");
    p->nk = (names_at - kids_at) / 4;
    if (!(p->titles = rd_alloc(p, 0xb0, 0x40ull * p->nt)) || !(p->dirs = rd_alloc(p, dirs_at, 24 * p->nd)) ||
        !(p->files = rd_alloc(p, files_at, 80 * p->nf)) || !(p->kids = (uint32_t *)rd_alloc(p, kids_at, 4 * p->nk)) ||
        !(p->names = rd_alloc(p, names_at, p->ssz)))
        return fail(p, NUP_UNREADABLE, "its tables can't be read: the package may be incomplete");
    for (uint64_t i = 0; i < p->nk; i++) p->kids[i] = u32le((const uint8_t *)&p->kids[i]);  // (little-endian as read)
    if (!(p->in = malloc(CHUNK)) || !(p->out = malloc(CHUNK))) return fail(p, NUP_UNREADABLE, "out of memory");
    return 0;
}

int nup_extract(const char *path, const uint8_t *want, size_t want_n, const char *exefs_dir, const char *romfs_dir,
                void (*progress)(uint64_t done, uint64_t total), char *why, size_t why_size) {
    Pkg pk = {0}, *p = &pk;
    char dummy[8];
    p->why = why && why_size ? why : dummy, p->why_size = why && why_size ? why_size : sizeof dummy;
    p->why[0] = 0;
    p->progress = progress;
    if (want_n > 32) want_n = 32;
    if (!load(p, path)) {
        // The title wanted: its exefs/main's module ID (the NSO header's 0x40..0x60)
        int found = -1;
        char builds[160] = "";
        for (uint32_t t = 0; t < p->nt && !p->err; t++) {
            const uint8_t *tr = p->titles + 0x40 * t;
            uint32_t exefs = u32le(tr + 12), romfs = u32le(tr + 16), version = u32le(tr + 20);
            uint32_t mainf = exefs == NONE ? NONE : child_named(p, exefs, "main", false);
            if (mainf == NONE || mainf < p->nd) continue;
            uint8_t h[0x60] = {0};
            Mem m = {h, 0, sizeof h};
            if (file_data(p, file_rec(p, mainf - p->nd), sizeof h, to_mem, &m)) break;
            if (m.n < sizeof h || memcmp(h, "NSO0", 4)) continue;
            size_t l = strlen(builds);
            if (l < sizeof builds - 32)
                snprintf(builds + l, sizeof builds - l, "%s%02x%02x%02x%02x (version %u)", l ? ", " : "", h[0x40], h[0x41],
                         h[0x42], h[0x43], version);
            if (found < 0 && !memcmp(h + 0x40, want, want_n) && romfs != NONE) found = (int)t;
        }
        if (!p->err && found < 0)
            fail(p, builds[0] ? NUP_VERSION : NUP_NO_GAME, builds[0] ? "the package's game builds: %s" :
                 "the package has no game in it (no exefs/main)%s", builds);
        if (!p->err) {
            const uint8_t *tr = p->titles + 0x40 * found;
            uint32_t exefs = u32le(tr + 12), romfs = u32le(tr + 16);
            if (child_named(p, romfs, "Worlds", true) == NONE)
                fail(p, NUP_NO_GAME, "the package's romfs has no Worlds folder: not this game's data");
            if (!p->err && !tree_bytes(p, exefs, 0, &p->total) && !tree_bytes(p, romfs, 0, &p->total) &&
                !extract_tree(p, exefs, exefs_dir, 0))
                extract_tree(p, romfs, romfs_dir, 0);
        }
    }
    if (p->f) fclose(p->f);
    if (p->z) ZSTD_freeDCtx(p->z);
    free(p->titles), free(p->dirs), free(p->files), free(p->kids), free(p->names), free(p->in), free(p->out);
    return p->err;
}
