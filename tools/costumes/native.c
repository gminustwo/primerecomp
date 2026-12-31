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

// b: a compressed block after its mode word. mode 1..3: lengths in 4 bits, 4..6: in 8. Returns the bytes written, n if all
// is well.
API int64_t costume_lz(const uint8_t *b, int64_t size, uint8_t *out, int64_t n, int mode) {
    static const struct { int unit, least; } M[7] = {{0, 0}, {1, 3}, {2, 2}, {4, 1}, {1, 3}, {2, 2}, {4, 1}};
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

// w, h: whole blocks of 4x4
API void costume_bc7(const uint8_t *blocks, uint32_t w, uint32_t h, uint8_t *out) {
    for (uint32_t y = 0; y + 4 <= h; y += 4)
        for (uint32_t x = 0; x + 4 <= w; x += 4, blocks += 16) bcdec_bc7(blocks, out + ((size_t)y * w + x) * 4, (int)w * 4);
}
