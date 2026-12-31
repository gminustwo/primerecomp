// The game's own pictures, title movie and menu font from its paks (game_art.h).
//
// A pak: RFRM "PACK" (0x20-byte form header: "RFRM", size u64 at +4, the form's id at +0x14), then a TOCC form at
// +0x20 holding chunks (id, size u64 at +4, the body at +0x18):
//   ADIR - u32 count, then 52 bytes an asset: its type ("TXTR"...), id (16 bytes), two u32s, its offset in the pak
//          (u64 at +28), its size (u64 at +36) and the size it's stored in (u64 at +44: smaller when the whole asset
//          is compressed - a FONT is);
//   META - u32 count, then {id, u32 offset} each; at the offset (from the chunk's body) a texture's data layout:
//          u32 length, u32 x 7 (+0x10: where its GPU chunk is, +0x18: the GPU data's full size, +0x1c: sections), the
//          sections ({u8, u32 offset in the asset, u32 size} each), u32 buffers, the buffers ({u32 section, u32
//          offset in it, u32 stored size, u32 offset in the GPU data, u32 size} each).
// Compressed data (a whole asset, a texture buffer) starts with a u32 mode: 0 stored, 1 / 2 / 3 Retro's LZSS on
// 1, 2 or 4-byte units (the game's CLZSSDecompressor DecompressBuffer8 / 16 / 32): a flag byte for each 8 items, its
// bits from the top; a 1 bit a back-reference - 2 bytes, big-endian: the count (top 4 bits, plus 3, 2 or 1) and the
// distance (12 bits), in units - a 0 bit one unit as it is. (Found from the data: every texture of the front-end paks
// decompresses to exactly the size META gives.)
// A TXTR: HEAD chunk (u32 kind, format, width, height, depth, tiling, swizzle, levels, level 0's size, ...) and the
// GPU chunk: the levels block-linear (Tegra GOBs; nvn/tegra.c), level 0 first, as META's buffers put them; the rows
// bottom first, as the game's UI images are. Formats here: 0 R8, 13 RGBA8, 84 BC7.
// A FONT: u32 pages, their texture ids, ... and its glyph table: u32 count, then 48 bytes a glyph (u32 codepoint,
// u32 page, floats left, top, width, height, u0, v0, u1, v1 - the box on its page, v from the bottom - advance, u32).
// Its pages are signed distance fields (Deface, the game's menu font: a 32-pixel em).
#include "game_art.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "nvn/tegra.h"

#define BCDEC_IMPLEMENTATION
#define BCDEC_STATIC
#include "../third_party/bcdec/bcdec.h"

#define LOG(...) fprintf(stderr, __VA_ARGS__)

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint64_t rd64(const uint8_t *p) { return rd32(p) | (uint64_t)rd32(p + 4) << 32; }
static float rdf(const uint8_t *p) {
    uint32_t u = rd32(p);
    float f;
    memcpy(&f, &u, 4);
    return f;
}

struct GamePak {
    FILE *f;
    char name[160];
    uint8_t *toc;  // the TOCC form's body
    uint64_t toc_n;
    const uint8_t *adir, *meta;  // chunk bodies in toc
    uint64_t adir_n, meta_n;
};

static bool read_at(FILE *f, uint64_t off, void *dst, uint64_t n) {
    return fseeko(f, (off_t)off, SEEK_SET) == 0 && fread(dst, 1, (size_t)n, f) == n;
}

GamePak *game_pak_open(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { LOG("[art] can't open %s\n", path); return NULL; }
    uint8_t h[0x40];
    GamePak *p = NULL;
    if (!read_at(f, 0, h, sizeof h) || memcmp(h, "RFRM", 4) || memcmp(h + 0x14, "PACK", 4) || memcmp(h + 0x20, "RFRM", 4) ||
        memcmp(h + 0x34, "TOCC", 4) || rd64(h + 0x24) > (64u << 20)) {
        LOG("[art] %s isn't a pak\n", path);
        fclose(f);
        return NULL;
    }
    p = calloc(1, sizeof *p);
    p->f = f;
    const char *b = strrchr(path, '/');
    snprintf(p->name, sizeof p->name, "%s", b ? b + 1 : path);
    p->toc_n = rd64(h + 0x24);
    p->toc = malloc(p->toc_n ? (size_t)p->toc_n : 1);
    if (!p->toc || !read_at(f, 0x40, p->toc, p->toc_n)) { game_pak_close(p); return NULL; }
    for (uint64_t o = 0; o + 0x18 <= p->toc_n;) {
        uint64_t n = rd64(p->toc + o + 4);
        if (n > p->toc_n - o - 0x18) break;
        if (!memcmp(p->toc + o, "ADIR", 4)) p->adir = p->toc + o + 0x18, p->adir_n = n;
        if (!memcmp(p->toc + o, "META", 4)) p->meta = p->toc + o + 0x18, p->meta_n = n;
        o += 0x18 + n;
    }
    if (!p->adir || p->adir_n < 4 || 4 + 52ull * rd32(p->adir) > p->adir_n) {
        LOG("[art] %s: no table of contents\n", path);
        game_pak_close(p);
        return NULL;
    }
    return p;
}

void game_pak_close(GamePak *p) {
    if (!p) return;
    if (p->f) fclose(p->f);
    free(p->toc);
    free(p);
}

int game_pak_count(const GamePak *p) { return (int)rd32(p->adir); }

const uint8_t *game_pak_id(const GamePak *p, int i) { return p->adir + 4 + 52ull * (uint32_t)i + 4; }

bool game_pak_has(const GamePak *p, const uint8_t id[16]) {
    for (int i = 0, n = game_pak_count(p); i < n; i++)
        if (!memcmp(game_pak_id(p, i), id, 16)) return true;
    return false;
}

bool game_pak_whole(const GamePak *p) {
    if (fseeko(p->f, 0, SEEK_END)) return false;
    uint64_t size = (uint64_t)ftello(p->f);
    for (int i = 0, n = game_pak_count(p); i < n; i++) {
        const uint8_t *e = game_pak_id(p, i) - 4;
        uint64_t off = rd64(e + 28), stored = rd64(e + 44);
        if (off > size || stored > size - off) return false;
    }
    return true;
}

// The ADIR entry of that asset (NULL: not in this pak)
static const uint8_t *find_asset(GamePak *p, const char *type, const uint8_t id[16]) {
    uint32_t n = rd32(p->adir);
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t *e = p->adir + 4 + 52ull * i;
        if (!memcmp(e, type, 4) && !memcmp(e + 4, id, 16)) return e;
    }
    return NULL;
}

// That asset's META entry and its length (NULL: none)
static const uint8_t *find_meta(GamePak *p, const uint8_t id[16], uint32_t *len) {
    if (!p->meta || p->meta_n < 4) return NULL;
    uint32_t n = rd32(p->meta);
    if (4 + 20ull * n > p->meta_n) return NULL;
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t *e = p->meta + 4 + 20ull * i;
        if (memcmp(e, id, 16)) continue;
        uint32_t off = rd32(e + 16);
        if ((uint64_t)off + 4 > p->meta_n) return NULL;
        *len = rd32(p->meta + off) + 4;
        return (uint64_t)off + *len <= p->meta_n ? p->meta + off : NULL;
    }
    return NULL;
}

// Compressed data (u32 mode first) into exactly `want` bytes
static bool decompress(const uint8_t *src, uint64_t n, uint8_t *dst, uint64_t want) {
    if (n < 4) return false;
    uint32_t mode = rd32(src);
    src += 4, n -= 4;
    if (mode == 0) {
        if (n < want) return false;
        memcpy(dst, src, (size_t)want);
        return true;
    }
    if (mode < 1 || mode > 3) { LOG("[art] compression mode %u isn't read\n", mode); return false; }
    uint32_t unit = mode == 1 ? 1 : mode == 2 ? 2 : 4, minc = mode == 1 ? 3 : mode == 2 ? 2 : 1;
    uint64_t i = 0, o = 0;
    while (o < want) {
        if (i >= n) return false;
        uint8_t flags = src[i++];
        for (int b = 0; b < 8 && o < want; b++, flags = (uint8_t)(flags << 1)) {
            if (flags & 0x80) {
                if (i + 2 > n) return false;
                uint32_t v = (uint32_t)src[i] << 8 | src[i + 1];
                i += 2;
                uint64_t cnt = ((v >> 12) + minc) * unit, dist = (uint64_t)(v & 0xfff) * unit;
                if (!dist || dist > o) return false;
                if (cnt > want - o) cnt = want - o;
                for (uint64_t k = 0; k < cnt; k++) dst[o + k] = dst[o + k - dist];  // (may overlap: byte by byte)
                o += cnt;
            } else {
                uint64_t c = unit < want - o ? unit : want - o;
                if (i + c > n) return false;
                memcpy(dst + o, src + i, (size_t)c);
                i += unit, o += c;
            }
        }
    }
    return true;
}

// An asset's bytes, decompressed if the whole of it is stored compressed (malloc'd; *n its size)
static uint8_t *read_asset(GamePak *p, const uint8_t *e, uint64_t *n) {
    uint64_t off = rd64(e + 28), size = rd64(e + 36), stored = rd64(e + 44);
    *n = 0;
    if (size > (256u << 20) || stored > (256u << 20) || !size || !stored) return NULL;
    uint8_t *raw = malloc((size_t)stored);
    if (!raw || !read_at(p->f, off, raw, stored)) { free(raw); return NULL; }
    if (stored == size) { *n = size; return raw; }
    uint8_t *d = malloc((size_t)size);
    bool ok = d && decompress(raw, stored, d, size);
    free(raw);
    if (!ok) { free(d); return NULL; }
    *n = size;
    return d;
}

static char *id_text(const uint8_t id[16], char out[33]) {
    for (int i = 0; i < 16; i++) snprintf(out + 2 * i, 3, "%02x", id[i]);
    return out;
}

bool game_pak_texture(GamePak *p, const uint8_t id[16], GameArt *out) {
    memset(out, 0, sizeof *out);
    char idt[33];
    const uint8_t *e = p ? find_asset(p, "TXTR", id) : NULL;
    uint32_t ml = 0;
    const uint8_t *m = e ? find_meta(p, id, &ml) : NULL;
    if (!e || !m || ml < 0x24) { LOG("[art] no texture %s in %s\n", id_text(id, idt), p ? p->name : "?"); return false; }
    uint64_t n = 0;
    uint8_t *a = read_asset(p, e, &n);
    if (!a || n < 0x38 + 0x24 || memcmp(a, "RFRM", 4) || memcmp(a + 0x14, "TXTR", 4) || memcmp(a + 0x20, "HEAD", 4)) {
        LOG("[art] texture %s: can't read it\n", id_text(id, idt));
        free(a);
        return false;
    }
    const uint8_t *hd = a + 0x38;
    uint32_t fmt = rd32(hd + 4), w = rd32(hd + 8), h = rd32(hd + 12), depth = rd32(hd + 16);
    uint32_t bpb = fmt == 84 ? 16 : fmt == 13 ? 4 : fmt == 0 ? 1 : 0, blk = fmt == 84 ? 4 : 1;
    if (!bpb || !w || !h || w > 8192 || h > 8192 || depth != 1) {
        LOG("[art] texture %s: format %u (%ux%u) isn't read\n", id_text(id, idt), fmt, w, h);
        free(a);
        return false;
    }
    // META: the GPU data's size, the sections, the buffers
    uint64_t total = rd32(m + 0x18);
    uint32_t nsec = rd32(m + 0x1c), mo = 0x20;
    uint64_t sec_off[8];
    if (nsec < 1 || nsec > 8 || mo + 9ull * nsec + 4 > ml || total > (256u << 20)) { free(a); return false; }
    for (uint32_t s = 0; s < nsec; s++) sec_off[s] = rd32(m + mo + 1), mo += 9;
    uint32_t nbuf = rd32(m + mo);
    mo += 4;
    if (nbuf < 1 || nbuf > 64 || mo + 20ull * nbuf > ml) { free(a); return false; }
    uint32_t wb = (w + blk - 1) / blk, hb = (h + blk - 1) / blk, bh = tegra_default_block_height_log2(hb);
    uint64_t gob_rows = 8ull << bh, need = (uint64_t)((wb * bpb + 63) / 64) * 512 * (1ull << bh) * ((hb + gob_rows - 1) / gob_rows);
    uint8_t *gpu = calloc(1, (size_t)(total > need ? total : need));
    bool ok = gpu != NULL;
    for (uint32_t b = 0; ok && b < nbuf; b++) {
        const uint8_t *r = m + mo + 20ull * b;
        uint32_t sec = rd32(r), src = rd32(r + 4), stored = rd32(r + 8), dst = rd32(r + 12), size = rd32(r + 16);
        uint64_t at = sec < nsec ? sec_off[sec] + src : UINT64_MAX;
        ok = at <= n && stored <= n - at && (uint64_t)dst + size <= total && decompress(a + at, stored, gpu + dst, size);
    }
    free(a);
    if (!ok) {
        LOG("[art] texture %s: its data doesn't decompress\n", id_text(id, idt));
        free(gpu);
        return false;
    }
    uint8_t *lin = malloc((size_t)wb * hb * bpb), *px = malloc((size_t)w * h * 4);
    if (!lin || !px) { free(gpu), free(lin), free(px); return false; }
    tegra_deswizzle(gpu, lin, wb, hb, 1, bpb, bh, 0);
    free(gpu);
    for (uint32_t by = 0; by < hb; by++)
        for (uint32_t bx = 0; bx < wb; bx++) {
            const uint8_t *s = lin + ((size_t)by * wb + bx) * bpb;
            uint8_t blkpx[4 * 4 * 4];
            if (fmt == 84) bcdec_bc7(s, blkpx, 4 * 4);
            else if (fmt == 13) memcpy(blkpx, s, 4);
            else blkpx[0] = blkpx[1] = blkpx[2] = s[0], blkpx[3] = 255;
            for (uint32_t y = 0; y < blk; y++)
                for (uint32_t x = 0; x < blk; x++) {
                    uint32_t X = bx * blk + x, Y = by * blk + y;
                    if (X >= w || Y >= h) continue;
                    memcpy(px + ((size_t)(h - 1 - Y) * w + X) * 4, blkpx + (y * 4 + x) * 4, 4);  // (bottom row first)
                }
        }
    free(lin);
    out->rgba = px, out->w = (int)w, out->h = (int)h;
    return true;
}

bool game_pak_movie(GamePak *p, const uint8_t id[16], const char *path) {
    char idt[33];
    const uint8_t *e = p ? find_asset(p, "FMV0", id) : NULL;
    if (!e) { LOG("[art] no movie %s in %s\n", id_text(id, idt), p ? p->name : "?"); return false; }
    uint64_t n = 0;
    uint8_t *a = read_asset(p, e, &n);
    uint64_t len = a && n >= 0x28 && !memcmp(a, "RFRM", 4) && !memcmp(a + 0x14, "FMV0", 4) ? rd64(a + 4) : 0;
    bool ok = len >= 8 && len <= n - 0x20 && !memcmp(a + 0x24, "ftyp", 4);
    FILE *o = ok ? fopen(path, "wb") : NULL;
    ok = o && fwrite(a + 0x20, 1, (size_t)len, o) == len;
    if (o && fclose(o) != 0) ok = false;
    if (!ok) { LOG("[art] movie %s: can't write it to %s\n", id_text(id, idt), path); remove(path); }
    free(a);
    return ok;
}

bool game_pak_font(GamePak *p, const uint8_t id[16], GameFont *out) {
    memset(out, 0, sizeof *out);
    char idt[33];
    const uint8_t *e = p ? find_asset(p, "FONT", id) : NULL;
    if (!e) { LOG("[art] no font %s in %s\n", id_text(id, idt), p ? p->name : "?"); return false; }
    uint64_t n = 0;
    uint8_t *a = read_asset(p, e, &n);
    uint32_t pages = a && n >= 0x24 && !memcmp(a, "RFRM", 4) && !memcmp(a + 0x14, "FONT", 4) ? rd32(a + 0x20) : 0;
    if (!pages || pages > 16 || 0x24 + 16ull * pages > n) { LOG("[art] font %s: can't read it\n", id_text(id, idt)); free(a); return false; }
    // the glyph table: a count, then that many 48-byte glyphs - the Latin ones first, codepoints ascending from the
    // space (Deface: 128 of them, up to the trademark sign; then a second run, the Japanese ones, left out)
    uint64_t at = 0;
    uint32_t count = 0;
    for (uint64_t o = 0x24 + 16ull * pages; o + 4 + 48 <= n && !at; o += 4) {
        uint32_t c = rd32(a + o), latin = 0;
        if (c < 32 || c > 100000 || o + 4 + 48ull * c > n || rd32(a + o + 4) != 0x20) continue;
        bool good = true;
        for (uint32_t i = 0; good && i < c; i++, latin++) {
            const uint8_t *g = a + o + 4 + 48ull * i;
            if (i && rd32(g) <= rd32(g - 48)) break;
            float u0 = rdf(g + 24), u1 = rdf(g + 32);
            good = rd32(g + 4) < pages && u0 >= 0 && u1 <= 1.001f;
        }
        if (good && latin >= 95) at = o + 4, count = latin;
    }
    GameArt page;
    if (!at || !game_pak_texture(p, a + 0x24, &page)) {
        LOG("[art] font %s: no glyph table or page\n", id_text(id, idt));
        free(a);
        return false;
    }
    out->g = malloc(sizeof *out->g * count);
    for (uint32_t i = 0; out->g && i < count; i++) {
        const uint8_t *g = a + at + 48ull * i;
        if (rd32(g + 4) != 0) continue;  // (the first page: the Latin glyphs)
        GameGlyph *o = &out->g[out->n++];
        o->cp = rd32(g);
        o->left = rdf(g + 8), o->top = rdf(g + 12), o->w = rdf(g + 16), o->h = rdf(g + 20);
        o->x0 = rdf(g + 24) * page.w, o->x1 = rdf(g + 32) * page.w;
        o->y0 = (1 - rdf(g + 28)) * page.h, o->y1 = (1 - rdf(g + 36)) * page.h;  // (v from the bottom)
        o->advance = rdf(g + 40);
    }
    free(a);
    out->page = page;
    return out->n > 0;
}

void game_art_free(GameArt *a) {
    free(a->rgba);
    a->rgba = NULL;
    a->w = a->h = 0;
}

void game_font_free(GameFont *f) {
    free(f->g);
    f->g = NULL;
    f->n = 0;
    game_art_free(&f->page);
}
