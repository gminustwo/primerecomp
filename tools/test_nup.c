// Tests of the .nup reader (runtime/nup.c) on packages made here: no game files needed. Build and run:
//   cc -Iruntime -DZSTD_DISABLE_ASM -DXXH_NAMESPACE=ZSTD_ tools/test_nup.c runtime/nup.c runtime/zstd_unity.c -o test_nup
//   ./test_nup <empty scratch folder>
// A package: titles (version, their exefs files, romfs files), each file stored raw or as a zstd frame made here (one
// raw block: a real frame without needing a compressor).
#include "nup.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define mk(p) _mkdir(p)
#else
#define mk(p) mkdir(p, 0755)
#endif

typedef struct { const char *name; const uint8_t *data; size_t n; int zstd; int dir; } F;  // dir: a folder (name only)

static uint8_t buf[1 << 20];
static size_t len;
static void put(size_t off, const void *d, size_t n) { memcpy(buf + off, d, n); if (off + n > len) len = off + n; }
static void p32(size_t off, uint32_t v) { uint8_t b[4] = {v, v >> 8, v >> 16, v >> 24}; put(off, b, 4); }
static void p64(size_t off, uint64_t v) { p32(off, (uint32_t)v); p32(off + 4, (uint32_t)(v >> 32)); }

// One raw-block zstd frame holding d (up to 255 bytes: a one-byte content size)
static size_t zframe(uint8_t *out, const uint8_t *d, size_t n) {
    uint8_t h[] = {0x28, 0xb5, 0x2f, 0xfd, 0x20, (uint8_t)n, (uint8_t)(1 | n << 3), (uint8_t)(n >> 5), (uint8_t)(n >> 13)};
    memcpy(out, h, sizeof h), memcpy(out + sizeof h, d, n);
    return sizeof h + n;
}

// Titles: each an exefs list and a romfs list. romfs entries with dir=1 open a folder holding the entries after it up to
// one named ".." (a marker, not written). Layout: root dir 0, then per title exefs, romfs and their folders.
typedef struct { uint32_t version; F *exefs; int ne; F *romfs; int nr; } T;
static size_t build(T *t, int nt, const char *bad_name, int cut) {
    memset(buf, 0, sizeof buf), len = 0;
    // nodes: dirs first, then files
    struct { int name; int first, count; } dirs[64];
    struct { int name; size_t size, off, stored; int zstd; const uint8_t *d; size_t n; } files[64];
    uint32_t kids[256];
    char names[2048];
    int nd = 1, nf = 0, nk = 0, ns = 0;
    int title_dirs[8][2];
    dirs[0].name = -1, dirs[0].first = 0, dirs[0].count = 0;
    // first pass: count dirs to know where files start (node numbers of files are nd + i)
    int total_dirs = 1;
    for (int i = 0; i < nt; i++) {
        total_dirs += 2;
        for (int k = 0; k < t[i].nr; k++) total_dirs += t[i].romfs[k].dir && strcmp(t[i].romfs[k].name, "..");
    }
    for (int i = 0; i < nt; i++) {
        for (int side = 0; side < 2; side++) {
            F *list = side ? t[i].romfs : t[i].exefs;
            int n = side ? t[i].nr : t[i].ne;
            int stack[8], sp = 0, cur = nd++;
            title_dirs[i][side] = cur;
            dirs[cur].name = -1;
            // children are gathered per dir, then written to kids in order of dirs: do it with a small list per dir
            static uint32_t per[64][32];
            static int pern[64];
            pern[cur] = 0;
            for (int k = 0; k < n; k++) {
                F *f = &list[k];
                if (f->dir && !strcmp(f->name, "..")) { cur = stack[--sp]; continue; }
                const char *nm = f->name;
                if (bad_name && !strcmp(nm, "BAD")) nm = bad_name;
                int no = ns;
                memcpy(names + ns, nm, strlen(nm)), ns += (int)strlen(nm);
                if (f->dir) {
                    int d = nd++;
                    dirs[d].name = no, pern[d] = 0;
                    dirs[d].first = (int)strlen(nm);  // (name length, kept here until the kids are laid out)
                    per[cur][pern[cur]++] = (uint32_t)d;
                    stack[sp++] = cur, cur = d;
                } else {
                    files[nf].name = no, files[nf].d = f->data, files[nf].n = f->n, files[nf].zstd = f->zstd;
                    files[nf].size = f->n;
                    files[nf].stored = (size_t)(int)strlen(nm);  // (name length for now)
                    per[cur][pern[cur]++] = (uint32_t)(total_dirs + nf);
                    nf++;
                }
            }
            (void)stack;
            // lay out this side's dirs' kids now (dirs made in this pass: title_dirs[i][side] .. nd-1)
            for (int d = title_dirs[i][side]; d < nd; d++) {
                int nlen = d == title_dirs[i][side] ? 0 : dirs[d].first;
                dirs[d].first = nk, dirs[d].count = pern[d];
                for (int q = 0; q < pern[d]; q++) kids[nk++] = per[d][q];
                if (d != title_dirs[i][side]) dirs[d].count |= nlen << 16;  // (name length smuggled; split below)
            }
        }
    }
    assert(nd == total_dirs);
    size_t dirs_at = 0xb0 + 0x40 * (size_t)nt, files_at = dirs_at + 24 * (size_t)nd, kids_at = files_at + 80 * (size_t)nf;
    size_t names_at = kids_at + 4 * (size_t)nk, data_at = (names_at + ns + 15) & ~(size_t)15;
    put(0, "NUP\x01", 4);
    put(0x80, "TOC\x01", 4);
    p32(0x84, (uint32_t)nt), p64(0x88, (uint64_t)nd), p64(0x90, (uint64_t)nf), p64(0x98, names_at - 0x80), p64(0xa0, (uint64_t)ns);
    for (int i = 0; i < nt; i++) {
        size_t o = 0xb0 + 0x40 * (size_t)i;
        p64(o, 0x0100000000000000ull + (uint64_t)i), p32(o + 8, 0), p32(o + 12, (uint32_t)title_dirs[i][0]);
        p32(o + 16, (uint32_t)title_dirs[i][1]), p32(o + 20, t[i].version);
    }
    for (int d = 0; d < nd; d++) {
        size_t o = dirs_at + 24 * (size_t)d;
        int nlen = dirs[d].count >> 16, count = dirs[d].count & 0xffff;
        p32(o, dirs[d].name < 0 ? 0 : (uint32_t)dirs[d].name), p32(o + 4, dirs[d].name < 0 ? 0 : (uint32_t)nlen);
        p32(o + 8, (uint32_t)dirs[d].first), p32(o + 12, (uint32_t)count);
    }
    size_t pos = data_at;
    for (int i = 0; i < nf; i++) {
        size_t o = files_at + 80 * (size_t)i, nlen = files[i].stored;
        uint8_t z[512];
        size_t stored = files[i].zstd ? zframe(z, files[i].d, files[i].n) : files[i].n;
        put(pos, files[i].zstd ? z : files[i].d, stored);
        p32(o, (uint32_t)files[i].name), p32(o + 4, (uint32_t)nlen), p64(o + 8, files[i].size), p64(o + 16, pos);
        p64(o + 24, stored), buf[o + 64] = (uint8_t)files[i].zstd;
        pos += stored;
    }
    for (int k = 0; k < nk; k++) p32(kids_at + 4 * (size_t)k, kids[k]);
    put(names_at, names, (size_t)ns);
    p64(0x40, len);
    return cut ? len - (size_t)cut : len;
}

static void write_file(const char *path, size_t n) {
    FILE *f = fopen(path, "wb");
    assert(f && fwrite(buf, 1, n, f) == n);
    fclose(f);
}

static int same(const char *path, const uint8_t *d, size_t n) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    uint8_t b[512];
    size_t got = fread(b, 1, sizeof b, f);
    fclose(f);
    return got == n && !memcmp(b, d, n);
}

int main(int argc, char **argv) {
    assert(argc == 2);
    char pkg[1024], ex[1024], ro[1024], p[1100];
    snprintf(pkg, sizeof pkg, "%s/game.nup", argv[1]);
    uint8_t want[8] = {0x67, 0xc9, 0xca, 0x14, 0x28, 0x22, 0x27, 0x52}, other[8] = {0x11, 2, 3, 4, 5, 6, 7, 8};
    uint8_t main_a[0x80] = {'N', 'S', 'O', '0'}, main_b[0x80] = {'N', 'S', 'O', '0'};
    memcpy(main_a + 0x40, want, 8), memcpy(main_b + 0x40, other, 8);
    const uint8_t npdm[] = "META npdm", pak[] = "a world's pak, stored as a zstd frame", txt[] = "a plain file";
    F ex_a[] = {{"main", main_a, sizeof main_a, 1, 0}, {"main.npdm", npdm, sizeof npdm, 0, 0}};
    F ro_a[] = {{"Worlds", 0, 0, 0, 1}, {"MP1", 0, 0, 0, 1}, {"Intro.pak", pak, sizeof pak, 1, 0}, {"..", 0, 0, 0, 1},
                {"..", 0, 0, 0, 1}, {"BAD", txt, sizeof txt, 0, 0}};
    F ex_b[] = {{"main", main_b, sizeof main_b, 0, 0}};
    F ro_b[] = {{"Worlds", 0, 0, 0, 1}, {"..", 0, 0, 0, 1}};
    T base = {0, ex_a, 2, ro_a, 6}, update = {65536, ex_b, 1, ro_b, 2};
    char why[256];

    // a base game and an update: the base's build is the one taken, its files written as they were
    T both[2] = {update, base};
    write_file(pkg, build(both, 2, "readme.txt", 0));
    assert(nup_is_package(pkg));
    snprintf(ex, sizeof ex, "%s/x1", argv[1]), mk(ex);
    snprintf(p, sizeof p, "%s/exefs", ex), snprintf(ro, sizeof ro, "%s/x1/romfs", argv[1]);
    int r = nup_extract(pkg, want, 8, p, ro, NULL, why, sizeof why);
    if (r) printf("extract: %d %s\n", r, why);
    assert(r == NUP_OK);
    snprintf(p, sizeof p, "%s/exefs/main", ex), assert(same(p, main_a, sizeof main_a));
    snprintf(p, sizeof p, "%s/exefs/main.npdm", ex), assert(same(p, npdm, sizeof npdm));
    snprintf(p, sizeof p, "%s/Worlds/MP1/Intro.pak", ro), assert(same(p, pak, sizeof pak));
    snprintf(p, sizeof p, "%s/readme.txt", ro), assert(same(p, txt, sizeof txt));

    // only the update's build there: the version wanted isn't, and why lists what is
    write_file(pkg, build(&update, 1, NULL, 0));
    snprintf(ex, sizeof ex, "%s/x2", argv[1]), mk(ex), snprintf(p, sizeof p, "%s/exefs", ex), snprintf(ro, sizeof ro, "%s/romfs", ex);
    assert(nup_extract(pkg, want, 8, p, ro, NULL, why, sizeof why) == NUP_VERSION && strstr(why, "11020304"));

    // a name that would leave its folder: refused, nothing written outside
    const char *bad[] = {"..", "../escape", "a/b", "a\\b", "c:x"};
    for (int i = 0; i < 5; i++) {
        write_file(pkg, build(&base, 1, bad[i], 0));
        snprintf(ex, sizeof ex, "%s/x3_%d", argv[1], i), mk(ex);
        snprintf(p, sizeof p, "%s/exefs", ex), snprintf(ro, sizeof ro, "%s/romfs", ex);
        assert(nup_extract(pkg, want, 8, p, ro, NULL, why, sizeof why) == NUP_UNREADABLE);
    }
    struct stat st;
    snprintf(p, sizeof p, "%s/escape", argv[1]), assert(stat(p, &st) != 0);

    // cut short: the header's size says so
    write_file(pkg, build(&base, 1, "ok.txt", 40));
    snprintf(ex, sizeof ex, "%s/x4", argv[1]), mk(ex), snprintf(p, sizeof p, "%s/exefs", ex), snprintf(ro, sizeof ro, "%s/romfs", ex);
    assert(nup_extract(pkg, want, 8, p, ro, NULL, why, sizeof why) == NUP_UNREADABLE && strstr(why, "incomplete"));

    // not a package
    snprintf(p, sizeof p, "%s/not.nup", argv[1]);
    FILE *f = fopen(p, "wb");
    fputs("NSP0 something else entirely", f), fclose(f);
    assert(!nup_is_package(p) && nup_extract(p, want, 8, ex, ro, NULL, why, sizeof why) == NUP_NOT_PACKAGE);
    puts("nup tests passed.");
    return 0;
}
