// The costume converter's slow parts (tools/costumes/native.py): the packages' LZ unpacking and the ASTC decoder of the
// port itself. A small library beside the helper program (Makefile, gen-helper).
#include "../../runtime/nvn/astc.c"

#define BCDEC_IMPLEMENTATION
#include "../../third_party/bcdec/bcdec.h"

#ifdef _WIN32
#define API __declspec(dllexport)
#else
#define API __attribute__((visibility("default")))
#endif

// Metroid Prime 4's packing: the same LZ as one stream of bits, a unit as it is after a 0, a copy after a 1: its length and
// the low and high byte of its distance, each in a fixed canonical prefix code: how many codes there are of 1, 2, ... 18
// bits, then what they stand for, in order.
static const struct { uint8_t count[18], symbol[256]; } CODES[3] = {
    {{1, 1, 0, 1, 3, 3, 2, 1, 5, 3, 9, 11, 24, 30, 46, 70, 42, 4},
    {0, 1, 2, 3, 4, 5, 6, 7, 9, 8, 255, 10, 11, 12, 13, 14, 15, 16, 17, 19, 18, 20, 21, 22,
     30, 31, 47, 63, 71, 23, 24, 25, 27, 32, 33, 35, 38, 39, 51, 62, 26, 28, 29, 34, 36, 37, 40, 41,
     43, 46, 48, 54, 55, 64, 65, 70, 72, 94, 95, 103, 123, 126, 127, 131, 42, 44, 45, 49, 50, 52, 53, 56,
     57, 59, 61, 66, 67, 69, 73, 74, 78, 79, 83, 86, 87, 96, 97, 102, 111, 142, 143, 159, 199, 247, 58, 60,
     68, 75, 76, 77, 80, 81, 82, 88, 91, 93, 98, 99, 104, 105, 106, 107, 110, 118, 119, 125, 128, 129, 130, 134,
     135, 144, 147, 163, 165, 175, 176, 179, 183, 185, 189, 190, 191, 239, 243, 246, 249, 251, 252, 253, 84, 85, 89, 90,
     92, 100, 101, 108, 109, 112, 113, 115, 117, 120, 121, 122, 124, 132, 133, 136, 137, 139, 141, 145, 146, 148, 149, 150,
     151, 155, 158, 160, 164, 166, 167, 171, 172, 173, 174, 177, 180, 181, 182, 184, 186, 187, 195, 198, 201, 203, 206, 207,
     211, 215, 219, 222, 223, 227, 229, 230, 231, 235, 238, 240, 241, 244, 245, 248, 250, 254, 114, 116, 138, 140, 152, 153,
     154, 156, 157, 161, 162, 168, 169, 170, 178, 188, 192, 193, 194, 196, 197, 200, 202, 204, 205, 208, 209, 210, 212, 213,
     214, 216, 220, 221, 224, 225, 228, 232, 233, 236, 237, 242, 217, 218, 226, 234}},
    {{0, 0, 0, 0, 5, 31, 27, 7, 11, 56, 65, 54, 0, 0, 0, 0, 0, 0},
    {0, 8, 16, 24, 32, 4, 12, 18, 36, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128, 136, 144, 152,
     160, 168, 176, 184, 192, 200, 208, 216, 224, 232, 240, 248, 1, 20, 28, 44, 52, 60, 68, 76, 84, 92, 100, 108,
     116, 124, 132, 140, 156, 164, 172, 180, 188, 196, 204, 212, 228, 244, 252, 2, 6, 14, 54, 148, 220, 236, 3, 9,
     10, 22, 30, 42, 66, 90, 126, 162, 198, 5, 7, 11, 15, 23, 26, 34, 38, 46, 50, 58, 62, 70, 74, 78,
     82, 86, 94, 98, 102, 106, 110, 114, 118, 122, 130, 134, 138, 142, 146, 150, 154, 158, 166, 170, 174, 178, 182, 186,
     190, 194, 202, 206, 210, 214, 218, 222, 226, 230, 234, 238, 242, 246, 250, 254, 255, 13, 17, 21, 25, 27, 31, 33,
     39, 41, 45, 47, 49, 55, 57, 63, 65, 69, 71, 73, 79, 81, 87, 89, 95, 97, 103, 105, 107, 109, 111, 113,
     119, 121, 127, 129, 135, 137, 143, 145, 151, 153, 159, 161, 167, 169, 175, 177, 183, 185, 191, 193, 199, 201, 207, 209,
     215, 217, 223, 225, 231, 233, 239, 241, 247, 249, 19, 29, 35, 37, 43, 51, 53, 59, 61, 67, 75, 77, 83, 85,
     91, 93, 99, 101, 115, 117, 123, 125, 131, 133, 139, 141, 147, 149, 155, 157, 163, 165, 171, 173, 179, 181, 187, 189,
     195, 197, 203, 205, 211, 213, 219, 221, 227, 229, 235, 237, 243, 245, 251, 253}},
    {{0, 1, 0, 0, 3, 8, 16, 38, 74, 116, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 2, 7, 3, 4, 5, 6, 8, 14, 15, 16, 9, 10, 11, 12, 13, 17, 18, 19, 20, 23, 24, 28,
     30, 31, 32, 48, 21, 22, 25, 26, 27, 29, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46,
     47, 49, 50, 51, 53, 54, 55, 56, 62, 63, 64, 65, 79, 80, 88, 95, 96, 176, 52, 57, 58, 59, 60, 61,
     66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 81, 82, 83, 84, 85, 86, 87, 89, 90, 91, 92,
     93, 94, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 118, 119,
     120, 121, 125, 126, 127, 128, 129, 130, 134, 135, 136, 137, 143, 144, 159, 160, 168, 175, 177, 192, 117, 122, 123, 124,
     131, 132, 133, 138, 139, 140, 141, 142, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 161, 162,
     163, 164, 165, 166, 167, 169, 170, 171, 172, 173, 174, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190,
     191, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215,
     216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239,
     240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255}},
};

typedef struct { const uint8_t *b; int64_t bits, at; } Bits;

static inline int bit(Bits *s) {
    if (s->at >= s->bits) return s->at++, 0;  // (past the end: seen by whoever asks for more than there is)
    int v = s->b[s->at >> 3] >> (7 - (s->at & 7)) & 1;
    return s->at++, v;
}

static int symbol(Bits *s, int table) {
    int code = 0, first = 0, before = 0;
    for (int n = 0; n < 18; n++) {
        code = code << 1 | bit(s), first <<= 1;
        int c = CODES[table].count[n];
        if (code - first < c) return CODES[table].symbol[before + code - first];
        before += c, first += c;
    }
    return -1;
}

// mode 12, 13, 14: units of 1, 2 and 4 bytes
static int64_t unpack_bits(const uint8_t *b, int64_t size, uint8_t *out, int64_t n, int mode) {
    int unit = 1 << (mode - 12), least = mode == 12 ? 3 : mode == 13 ? 2 : 1;
    Bits s = {b, size * 8, 0};
    int64_t w = 0;
    while (w < n && s.at < s.bits) {
        if (!bit(&s)) {
            for (int i = 0; i < unit; i++) {
                int v = 0;
                for (int k = 0; k < 8; k++) v = v << 1 | bit(&s);
                if (w < n) out[w++] = (uint8_t)v;
            }
        } else {
            int c = symbol(&s, 0), lo = symbol(&s, 1), hi = symbol(&s, 2);
            int64_t d = (int64_t)(hi << 8 | lo) * unit;
            if (c < 0 || lo < 0 || hi < 0 || d < 1 || d > w) return w;
            for (int64_t i = 0; i < (int64_t)(c + least) * unit && w < n; i++, w++) out[w] = out[w - d];
        }
    }
    return s.at > s.bits ? -1 : w;
}

// b: a compressed block after its mode word. mode 1..3: lengths in 4 bits, 4..6: in 8, 12..14: Metroid Prime 4's. Returns
// the bytes written, n if all is well.
API int64_t costume_lz(const uint8_t *b, int64_t size, uint8_t *out, int64_t n, int mode) {
    static const struct { int unit, least; } M[7] = {{0, 0}, {1, 3}, {2, 2}, {4, 1}, {1, 3}, {2, 2}, {4, 1}};
    if (mode >= 12 && mode <= 14) return unpack_bits(b, size, out, n, mode);
    if (mode < 1 || mode > 6) return -1;
    int unit = M[mode].unit, least = M[mode].least, flags = 0, left = 0;
    int64_t o = 0, w = 0;
    while (w < n) {
        if (!left) {
            if (o >= size) return w;
            flags = b[o++], left = 8;
        }
        if (!(flags & 0x80)) {
            if (o + unit > size) return w;
            for (int i = 0; i < unit; i++, o++)
                if (w < n) out[w++] = b[o];
        } else {
            int64_t c, d;
            if (mode > 3) {
                if (o + 3 > size) return w;
                c = (int64_t)(b[o] + least) * unit, d = (int64_t)(b[o + 1] << 8 | b[o + 2]) * unit, o += 3;
            } else {
                if (o + 2 > size) return w;
                c = (int64_t)((b[o] >> 4) + least) * unit, d = (int64_t)((b[o] & 15) << 8 | b[o + 1]) * unit, o += 2;
            }
            if (d < 1 || d > w) return w;
            for (int64_t i = 0; i < c && w < n; i++, w++) out[w] = out[w - d];
        }
        flags = flags << 1 & 255, left--;
    }
    return w;
}

API void costume_astc(const uint8_t *blocks, uint32_t w, uint32_t h, uint32_t bw, uint32_t bh, int srgb, uint8_t *out) {
    astc_decode_ldr(blocks, w, h, bw, bh, srgb != 0, out);
}

// BC3 as RGBA, BC4 as RRR1, BC5 as RG01; w, h: whole blocks of 4x4
API void costume_bc(const uint8_t *blocks, uint32_t w, uint32_t h, int kind, uint8_t *out) {
    for (uint32_t y = 0; y + 4 <= h; y += 4)
        for (uint32_t x = 0; x + 4 <= w; x += 4, blocks += kind == 4 ? 8 : 16) {
            uint8_t *to = out + ((size_t)y * w + x) * 4, c[32];
            if (kind == 3) {
                bcdec_bc3(blocks, to, (int)w * 4);
                continue;
            }
            if (kind == 4) bcdec_bc4(blocks, c, 4);
            else bcdec_bc5(blocks, c, 8);
            for (int i = 0; i < 16; i++) {
                uint8_t *p = to + (size_t)(i >> 2) * w * 4 + (i & 3) * 4;
                p[0] = kind == 4 ? c[i] : c[2 * i], p[1] = kind == 4 ? c[i] : c[2 * i + 1];
                p[2] = kind == 4 ? c[i] : 0, p[3] = 255;
            }
        }
}

// w, h: whole blocks of 4x4
API void costume_bc7(const uint8_t *blocks, uint32_t w, uint32_t h, uint8_t *out) {
    for (uint32_t y = 0; y + 4 <= h; y += 4)
        for (uint32_t x = 0; x + 4 <= w; x += 4, blocks += 16) bcdec_bc7(blocks, out + ((size_t)y * w + x) * 4, (int)w * 4);
}
