// NSO loading, relocation, and symbol resolution.
#include <stdlib.h>
#include <string.h>

#include "codepatch.h"
#include "gamebuild.h"
#include "gamelib.h"
#include "native.h"
#include "rt.h"

Module g_modules[4];
int g_nmodules;

enum { DT_NULL = 0, DT_PLTRELSZ = 2, DT_HASH = 4, DT_STRTAB = 5, DT_SYMTAB = 6, DT_RELA = 7, DT_RELASZ = 8,
       DT_JMPREL = 23, DT_INIT_ARRAY = 25, DT_FINI_ARRAY = 26, DT_INIT_ARRAYSZ = 27, DT_FINI_ARRAYSZ = 28 };
enum { R_ABS64 = 257, R_GLOB_DAT = 1025, R_JUMP_SLOT = 1026, R_RELATIVE = 1027 };
enum { R_X64_64 = 1, R_X64_GLOB_DAT = 6, R_X64_JUMP_SLOT = 7, R_X64_RELATIVE = 8 };  // (the native program: native.h)

typedef struct { uint32_t name; uint8_t info, other; uint16_t shndx; uint64_t value, size; } Elf64Sym;
typedef struct { uint64_t off, info; int64_t addend; } Elf64Rela;

static size_t lz4_decompress(const uint8_t *src, size_t srclen, uint8_t *dst, size_t dstlen) {
    const uint8_t *s = src, *se = src + srclen;
    uint8_t *d = dst, *de = dst + dstlen;
    while (s < se) {
        uint8_t tok = *s++;
        size_t lit = tok >> 4;
        if (lit == 15) { uint8_t b; do { b = *s++; lit += b; } while (b == 255); }
        if (d + lit > de || s + lit > se) break;
        memcpy(d, s, lit);
        d += lit; s += lit;
        if (s >= se) break;
        size_t off = s[0] | (s[1] << 8);
        s += 2;
        size_t ml = tok & 15;
        if (ml == 15) { uint8_t b; do { b = *s++; ml += b; } while (b == 255); }
        ml += 4;
        uint8_t *m = d - off;
        if (m < dst || d + ml > de) break;
        while (ml--) *d++ = *m++;
    }
    return d - dst;
}

static uint8_t *read_file(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    *len = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *p = malloc(*len);
    if (p) *len = fread(p, 1, *len, f);
    fclose(f);
    return p;
}

// An NSO's three segments into its memory image (size bytes at dst). seg: file offset, image offset, size of each
static bool nso_segments(const uint8_t *raw, size_t len, uint8_t *dst, uint64_t size, uint32_t seg[3][3]) {
    if (!raw || len < 0x100 || memcmp(raw, "NSO0", 4)) return false;
    uint32_t flags = *(const uint32_t *)(raw + 0xC);
    for (int i = 0; i < 3; i++) memcpy(seg[i], raw + 0x10 + i * 0x10, 12);
    for (int i = 0; i < 3 && dst; i++) {
        uint32_t stored = flags & (1 << i) ? *(const uint32_t *)(raw + 0x60 + i * 4) : seg[i][2];
        if ((uint64_t)seg[i][0] + stored > len || (uint64_t)seg[i][1] + seg[i][2] > size) return false;
        if (!(flags & (1 << i))) memcpy(dst + seg[i][1], raw + seg[i][0], stored);
        else if (lz4_decompress(raw + seg[i][0], stored, dst + seg[i][1], seg[i][2]) != seg[i][2]) return false;
    }
    return true;
}

uint8_t *loader_nso_image(const char *path, uint64_t *size, uint32_t seg[3][3]) {
    size_t len = 0;
    uint8_t *raw = read_file(path, &len), *image = NULL;
    if (nso_segments(raw, len, NULL, 0, seg)) {
        *size = (uint64_t)seg[2][1] + seg[2][2];
        image = calloc(1, *size + 8);
        if (image && !nso_segments(raw, len, image, *size, seg)) free(image), image = NULL;
    }
    free(raw);
    return image;
}

// The program built from decomp/ comes with a few tables of game data left empty (tools/decomp_main.py GAME_DATA) and,
// at its end, where they are: entries of three numbers (offset in this file, address in the game's main, size), their
// count, "REPRDATA". Setup fills them in from the player's own main; the result is what decomp_main.py makes itself.
bool loader_fill_decomp(const char *tmpl, const char *game_main, const char *out, char *why, size_t why_size) {
    size_t len = 0;
    uint8_t *t = read_file(tmpl, &len), *game = NULL;
    uint64_t size = 0;
    uint32_t seg[3][3], n = 0;
    bool ok = false;
    if (t && len > 0x10C && !memcmp(t, "NSO0", 4) && !memcmp(t + len - 8, "REPRDATA", 8)) memcpy(&n, t + len - 12, 4);
    if (!n || n > 1000) {
        snprintf(why, why_size, "the game's program is damaged in this copy");
    } else if (!(game = loader_nso_image(game_main, &size, seg))) {
        snprintf(why, why_size, "exefs/main can't be read");
    } else {
        size_t body = len - 12 - 12 * (size_t)n;
        ok = body < len;
        for (uint32_t i = 0; i < n && ok; i++) {
            uint32_t e[3];
            memcpy(e, t + body + 12 * (size_t)i, 12);
            ok = (uint64_t)e[0] + e[2] <= body && (uint64_t)e[1] + e[2] <= size;
            if (ok) memcpy(t + e[0], game + e[1], e[2]);
        }
        remove(out);  // (it can be a hard link to an earlier copy's: runtime/romfs_files.h)
        FILE *f = ok ? fopen(out, "wb") : NULL;
        ok = f && fwrite(t, 1, body, f) == body;
        if (f && fclose(f)) ok = false;
        if (!ok) snprintf(why, why_size, "the game's program couldn't be saved");
    }
    free(t);
    free(game);
    return ok;
}

static bool g_native;  // (main is the native program)

static bool g_patch_used[64];  // (a mod's code patch applied to one of the modules, or unreadable: logged)

static void load_nso(Module *m, const char *path, uint64_t base) {
    size_t len;
    uint8_t *raw = read_file(path, &len);
    if (!raw || memcmp(raw, "NSO0", 4)) FATAL("cannot load %s\n", path);
    uint32_t flags = *(uint32_t *)(raw + 0xC);
    uint32_t seg[3][3];  // file_off, mem_off, size
    for (int i = 0; i < 3; i++) memcpy(seg[i], raw + 0x10 + i * 0x10, 12);
    uint32_t bss = *(uint32_t *)(raw + 0x3C);
    uint64_t size = (seg[2][1] + seg[2][2] + bss + 0x3FFF) & ~0x3FFFull;
    plat_commit(base, size);  // inside the guest window: zero-filled, read/write
    for (int i = 0; i < 3; i++) {
        uint32_t csize = *(uint32_t *)(raw + 0x60 + i * 4);
        uint8_t *dst = (uint8_t *)base + seg[i][1];
        if (flags & (1 << i)) {
            size_t got = lz4_decompress(raw + seg[i][0], csize, dst, seg[i][2]);
            if (got != seg[i][2]) FATAL("lz4 %s seg %d: %zu != %u\n", path, i, got, seg[i][2]);
        } else {
            memcpy(dst, raw + seg[i][0], seg[i][2]);
        }
    }
    {   // code patches from mods (runtime/codepatch.h), as Atmosphere applies them: on the loaded image, before it's
        // relocated - their code changes are built into the game code too (runtime/gamebuild.c), their data's here
        uint8_t id[32];
        memcpy(id, raw + 0x40, 32);
        const char *patch[64];
        int np = gamebuild_code_patches(patch, 64);
        for (int i = 0; i < np && i < 64; i++) {
            int changes;
            size_t bytes;
            char why[160];
            bool mine = codepatch_apply(patch[i], id, (uint8_t *)base, (size_t)size, &changes, &bytes, why, sizeof why);
            if (mine) {
                g_patch_used[i] = true;
                LOG("[mods] code patch %s on %s: %d change(s), %zu bytes%s%s\n", patch[i], m->name, changes, bytes,
                    why[0] ? "; " : "", why);
            } else if (!strstr(why, "made for build")) {  // (another module's: said once, at the end, if none's)
                g_patch_used[i] = true;
                LOG("[mods] code patch %s: %s\n", patch[i], why);
            }
        }
    }
    bool native = !memcmp(raw + 0x48, "x86_64", 6);
    free(raw);
    if (native) g_native = true, native_loaded(base + seg[0][1], seg[0][2]);
    m->base = base;
    m->size = size;
    m->text_off = seg[0][1]; m->text_size = seg[0][2];
    m->ro_off = seg[1][1];   m->ro_size = seg[1][2];
    m->data_off = seg[2][1]; m->data_size = seg[2][2] + bss;

    uint32_t mod0 = *(uint32_t *)(base + 4);
    uint64_t mod = base + mod0;
    m->dynamic = mod + *(int32_t *)(mod + 4);
    for (uint64_t *d = (uint64_t *)m->dynamic; d[0] != DT_NULL; d += 2) {
        switch (d[0]) {
        case DT_SYMTAB: m->symtab = base + d[1]; break;
        case DT_STRTAB: m->strtab = base + d[1]; break;
        case DT_HASH: m->nsyms = *(uint32_t *)(base + d[1] + 4); break;
        case 12: m->init = base + d[1]; break;  // DT_INIT
        case 13: m->fini = base + d[1]; break;  // DT_FINI
        case DT_INIT_ARRAY: m->init_array = base + d[1]; break;
        case DT_INIT_ARRAYSZ: m->init_array_sz = d[1]; break;
        case DT_FINI_ARRAY: m->fini_array = base + d[1]; break;
        case DT_FINI_ARRAYSZ: m->fini_array_sz = d[1]; break;
        }
    }
    LOG("loaded %-5s at %llx size %llx syms %llu\n", m->name, base, size, m->nsyms);
}

static Elf64Sym *sym(Module *m, uint64_t i) { return (Elf64Sym *)m->symtab + i; }
static const char *symname(Module *m, Elf64Sym *s) { return (const char *)(m->strtab + s->name); }

uint64_t loader_find_symbol(const char *name) {
    for (int mi = 0; mi < g_nmodules; mi++) {
        Module *m = &g_modules[mi];
        for (uint64_t i = 1; i < m->nsyms; i++) {
            Elf64Sym *s = sym(m, i);
            if (s->shndx && !strcmp(symname(m, s), name)) return m->base + s->value;
        }
    }
    return 0;
}

const char *loader_symbol_at(uint64_t addr, uint64_t *offset) {
    const char *best = NULL;
    uint64_t best_addr = 0;
    for (int mi = 0; mi < g_nmodules; mi++) {
        Module *m = &g_modules[mi];
        if (addr < m->base || addr >= m->base + m->size) continue;
        for (uint64_t i = 1; i < m->nsyms; i++) {
            Elf64Sym *s = sym(m, i);
            uint64_t a = m->base + s->value;
            if (s->shndx && (s->info & 0xF) == 2 && a <= addr && a > best_addr) {
                best = symname(m, s);
                best_addr = a;
            }
        }
    }
    if (offset) *offset = addr - best_addr;
    return best;
}

static int loader_symbol_type(uint64_t addr) {  // (ELF: 1 data, 2 function)
    for (int mi = 0; mi < g_nmodules; mi++) {
        Module *m = &g_modules[mi];
        if (addr < m->base || addr >= m->base + m->size) continue;
        for (uint64_t i = 1; i < m->nsyms; i++)
            if (sym(m, i)->shndx && m->base + sym(m, i)->value == addr) return sym(m, i)->info & 15;
    }
    return 0;
}

static uint64_t resolve(Module *m, uint32_t symidx) {
    Elf64Sym *s = sym(m, symidx);
    const char *name = symname(m, s);
    if (s->shndx) return m->base + s->value;
    HostFn impl = hle_lookup_impl(name);
    if (g_native && m == &g_modules[0]) {  // (functions: an address native code can call; data stays where it is)
        uint64_t a = impl ? 0 : loader_find_symbol(name);
        bool data = a && loader_symbol_type(a) == 1;
        if (!data && !(a == 0 && !impl && (s->info >> 4) == 2)) return native_import(name, impl, a);
        return a;
    }
    if (impl) return hle_register(name, impl);  // host implementation wins over the guest SDK's
    uint64_t a = loader_find_symbol(name);
    if (a) return a;
    if ((s->info >> 4) == 2) return 0;  // weak undefined
    return hle_register(name, NULL);
}

static void relocate(Module *m) {
    uint64_t rela = 0, relasz = 0, jmprel = 0, pltsz = 0;
    for (uint64_t *d = (uint64_t *)m->dynamic; d[0] != DT_NULL; d += 2) {
        if (d[0] == DT_RELA) rela = m->base + d[1];
        if (d[0] == DT_RELASZ) relasz = d[1];
        if (d[0] == DT_JMPREL) jmprel = m->base + d[1];
        if (d[0] == DT_PLTRELSZ) pltsz = d[1];
    }
    int unresolved = 0;
    for (int pass = 0; pass < 2; pass++) {
        Elf64Rela *r = (Elf64Rela *)(pass ? jmprel : rela);
        uint64_t n = (pass ? pltsz : relasz) / sizeof(Elf64Rela);
        for (uint64_t i = 0; i < n; i++) {
            uint64_t *where = (uint64_t *)(m->base + r[i].off);
            uint32_t type = (uint32_t)r[i].info, si = r[i].info >> 32;
            switch (type) {
            case R_X64_RELATIVE:
            case R_RELATIVE: *where = m->base + r[i].addend; break;
            case R_X64_64:
            case R_X64_GLOB_DAT:
            case R_X64_JUMP_SLOT:
            case R_ABS64:
            case R_GLOB_DAT:
            case R_JUMP_SLOT: {
                uint64_t s = resolve(m, si);
                *where = s ? s + r[i].addend : 0;
                if (s >= HLE_BASE && s < HLE_BASE + HLE_SIZE) unresolved++;
                break;
            }
            default: FATAL("%s: reloc type %u\n", m->name, type);
            }
        }
    }
    LOG("relocated %-5s (%d imports bound to host stubs)\n", m->name, unresolved);
}

static bool g_decompiled;
bool loader_decompiled(void) { return g_decompiled; }

void loader_load(const char *exefs) {
    char path[1024];
    static const struct { const char *name; uint64_t base; } mods[] = GAME_MODULES;
    for (unsigned i = 0; i < GAME_NMODULES; i++) {
        Module *m = &g_modules[g_nmodules++];
        m->name = mods[i].name;
        // the game built from its decompiled source (decomp/, tools/decomp_main.py) stands next to the player's own main
        FILE *f = NULL;
#if defined(__x86_64__)
        char why[200] = "";
        if (i == 0 && gamebuild_native() && !gamebuild_native_program(exefs, why, sizeof why))
            LOG("[gamebuild] the game's program for this processor: %s\n", why);
        snprintf(path, sizeof path, "%s/%s.x86_64", exefs, m->name);
        const char *e = getenv("LARECOMP_NATIVE");
        f = i == 0 && !(e && *e == '0') && gamebuild_x86_level() == 3 ? fopen(path, "rb") : NULL;
        if (i == 0 && !f && !*gamelib_tables()->counts[0])  // (a library without the game's part can't do without it)
            FATAL("the game's program %s can't be opened%s%s\n", path, why[0] ? ": " : "", why);
#endif
#ifdef __ANDROID__  // (the app's own game code: its program, made again after an update that changed it)
        char why[200] = "";
        if (i == 0 && gamelib_game_shipped() && !gamebuild_native_program(exefs, why, sizeof why))
            FATAL("the game's program in %s can't be made: %s\n", exefs, why);
#endif
        if (!f) snprintf(path, sizeof path, "%s/%s.decomp", exefs, m->name), f = i == 0 ? fopen(path, "rb") : NULL;
        if (f) fclose(f), g_decompiled = true, LOG("[decomp] the game runs its decompiled code\n");
        else snprintf(path, sizeof path, "%s/%s", exefs, m->name);
        load_nso(m, path, mods[i].base);
    }
    const char *patch[64];
    int np = gamebuild_code_patches(patch, 64);
    for (int i = 0; i < np && i < 64; i++)
        if (!g_patch_used[i])
            LOG("[mods] code patch %s: made for none of the game's modules (%s): not used\n", patch[i],
                g_decompiled ? "it changes the original program's code, and this version runs the decompiled one"
                             : "another game version's?");
    for (int i = 0; i < g_nmodules; i++) relocate(&g_modules[i]);
    if (g_native) native_ready();
}
