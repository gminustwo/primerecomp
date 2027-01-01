// The C library's memory and string functions for the native program (tools/decomp_units.py --arch x86_64): the game calls
// them too often to go out to the console library for them. Everything else of it still comes from there.
typedef unsigned long size_t;
typedef unsigned char u8;
typedef long long v32 __attribute__((vector_size(32), aligned(1), may_alias));
typedef long long v16 __attribute__((vector_size(16), aligned(1), may_alias));
typedef unsigned long long u64 __attribute__((aligned(1), may_alias));
typedef unsigned u32 __attribute__((aligned(1), may_alias));
typedef unsigned short u16 __attribute__((aligned(1), may_alias));
#define API __attribute__((visibility("hidden"), no_builtin))

API void *memmove(void *d, const void *s, size_t n) {
    u8 *a = d;
    const u8 *b = s;
    if (n <= 16) {  // (both ends are read before anything is written)
        if (n >= 8) { u64 x = *(u64 *)b, y = *(u64 *)(b + n - 8); *(u64 *)a = x, *(u64 *)(a + n - 8) = y; }
        else if (n >= 4) { u32 x = *(u32 *)b, y = *(u32 *)(b + n - 4); *(u32 *)a = x, *(u32 *)(a + n - 4) = y; }
        else if (n >= 2) { u16 x = *(u16 *)b, y = *(u16 *)(b + n - 2); *(u16 *)a = x, *(u16 *)(a + n - 2) = y; }
        else if (n) *a = *b;
        return d;
    }
    if (n <= 32) {
        v16 x = *(v16 *)b, y = *(v16 *)(b + n - 16);
        *(v16 *)a = x, *(v16 *)(a + n - 16) = y;
        return d;
    }
    if ((size_t)(a - b) >= n) {  // forward
        if (n >= 4096) { __asm__ volatile("rep movsb" : "+D"(a), "+S"(b), "+c"(n) : : "memory"); return d; }
        v32 last = *(v32 *)(b + n - 32);
        u8 *e = a + n - 32;
        for (; a < e; a += 32, b += 32) *(v32 *)a = *(v32 *)b;
        *(v32 *)e = last;
    } else {
        v32 first = *(v32 *)b;
        while (n > 32) n -= 32, *(v32 *)(a + n) = *(v32 *)(b + n);
        *(v32 *)a = first;
    }
    return d;
}
API void *memcpy(void *d, const void *s, size_t n) { return memmove(d, s, n); }

API void *memset(void *d, int c, size_t n) {
    u8 *a = d;
    unsigned long long x = (u8)c * 0x0101010101010101ull;
    if (n < 8) { for (size_t i = 0; i < n; i++) { a[i] = (u8)c; __asm__ volatile("" : : : "memory"); } return d; }
    if (n <= 32) {
        for (size_t i = 0; i + 8 <= n; i += 8) *(u64 *)(a + i) = x;
        *(u64 *)(a + n - 8) = x;
        return d;
    }
    if (n >= 4096) { size_t k = n; u8 *p = a; __asm__ volatile("rep stosb" : "+D"(p), "+c"(k) : "a"(c) : "memory"); return d; }
    v32 v = {(long long)x, (long long)x, (long long)x, (long long)x};
    for (size_t i = 0; i + 32 <= n; i += 32) *(v32 *)(a + i) = v;
    *(v32 *)(a + n - 32) = v;
    return d;
}

API int memcmp(const void *p, const void *q, size_t n) {
    const u8 *a = p, *b = q;
    for (; n >= 8; n -= 8, a += 8, b += 8) {
        unsigned long long x = *(u64 *)a, y = *(u64 *)b;
        if (x != y) { int k = __builtin_ctzll(x ^ y) & 56; return (int)(x >> k & 255) - (int)(y >> k & 255); }
    }
    for (; n; n--, a++, b++) if (*a != *b) return *a - *b;
    return 0;
}
API size_t strlen(const char *s) { const char *p = s; while (*p) { p++; __asm__ volatile("" : : : "memory"); } return (size_t)(p - s); }
API int strcmp(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *(const u8 *)a - *(const u8 *)b; }
API int strncmp(const char *a, const char *b, size_t n) {
    for (; n; n--, a++, b++) if (*a != *b || !*a) return *(const u8 *)a - *(const u8 *)b;
    return 0;
}
