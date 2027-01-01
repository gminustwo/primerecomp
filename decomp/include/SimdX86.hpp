#pragma once
// The few NEON operations the decompiled source uses, for x86-64 (clang 20 or newer), with the console's results bit for bit: the estimates
// (FRSQRTE, FRECPE) are ARM's tables, the steps (FRSQRTS, FRECPS) fused and with ARM's answers for 0 * infinity. NaNs keep x86's bits.
#include "SimdTables.h"  // simd_recip_tab, simd_rsqrt_tab: from runtime/simd.h
typedef float float32x2_t __attribute__((ext_vector_type(2)));
typedef float float32x4_t __attribute__((ext_vector_type(4)));
typedef unsigned uint32x2_t __attribute__((ext_vector_type(2)));
typedef unsigned uint32x4_t __attribute__((ext_vector_type(4)));
typedef int int32x2_t __attribute__((ext_vector_type(2)));
typedef int int32x4_t __attribute__((ext_vector_type(4)));
typedef unsigned char uint8x16_t __attribute__((ext_vector_type(16)));
#define SI static inline __attribute__((always_inline))
SI unsigned simd_bits(float a) { unsigned u; __builtin_memcpy(&u, &a, 4); return u; }
SI float simd_float(unsigned u) { float a; __builtin_memcpy(&a, &u, 4); return a; }
SI float32x2_t vdup_n_f32(float a) { return (float32x2_t)(a); }
SI float32x4_t vdupq_n_f32(float a) { return (float32x4_t)(a); }
SI float32x2_t vld1_f32(const float* p) { float32x2_t r; __builtin_memcpy(&r, p, 8); return r; }
SI float32x4_t vld1q_f32(const float* p) { float32x4_t r; __builtin_memcpy(&r, p, 16); return r; }
SI void vst1_f32(float* p, float32x2_t a) { __builtin_memcpy(p, &a, 8); }
SI void vst1q_f32(float* p, float32x4_t a) { __builtin_memcpy(p, &a, 16); }
SI float32x2_t vcreate_f32(unsigned long a) { float32x2_t r; __builtin_memcpy(&r, &a, 8); return r; }
#define vget_lane_f32(v, n) ((v)[n])
#define vgetq_lane_f32(v, n) ((v)[n])
#define vget_lane_u32(v, n) ((v)[n])
#define vgetq_lane_u32(v, n) ((v)[n])
#define vget_lane_s32(v, n) ((v)[n])
#define vset_lane_f32(x, v, n) ({ float32x2_t r_ = (v); r_[n] = (x); r_; })
#define vsetq_lane_f32(x, v, n) ({ float32x4_t r_ = (v); r_[n] = (x); r_; })
#define vsetq_lane_u32(x, v, n) ({ uint32x4_t r_ = (v); r_[n] = (x); r_; })
#define B2(n, op) SI float32x2_t v##n##_f32(float32x2_t a, float32x2_t b) { return a op b; } \
  SI float32x4_t v##n##q_f32(float32x4_t a, float32x4_t b) { return a op b; }
B2(add, +) B2(sub, -) B2(mul, *) B2(div, /)
SI float32x2_t vmul_n_f32(float32x2_t a, float b) { return a * b; }
SI float32x4_t vmulq_n_f32(float32x4_t a, float b) { return a * b; }
#define vmulq_lane_f32(a, v, n) ((a) * (float)(v)[n])
#define vmulq_laneq_f32(a, v, n) ((a) * (float)(v)[n])
#define vmul_lane_f32(a, v, n) ((a) * (float)(v)[n])
#define vmul_laneq_f32(a, v, n) ((a) * (float)(v)[n])
SI float simd_mulx(float a, float b) {  // 0 * infinity: 2, with the product's sign
  const float r = a * b;
  return __builtin_expect(r != r, 0) && a == a && b == b ? simd_float(((simd_bits(a) ^ simd_bits(b)) & 0x80000000u) | 0x40000000u) : r;
}
SI float32x4_t vmulxq_f32(float32x4_t a, float32x4_t b) {
  const float32x4_t r = a * b;
  if (__builtin_expect(__builtin_reduce_and((int32x4_t)(r == r)), -1)) return r;
  return (float32x4_t){simd_mulx(a[0], b[0]), simd_mulx(a[1], b[1]), simd_mulx(a[2], b[2]), simd_mulx(a[3], b[3])};
}
#define vmulxq_lane_f32(a, v, n) vmulxq_f32(a, vdupq_n_f32((v)[n]))
#define vmulxq_laneq_f32(a, v, n) vmulxq_f32(a, vdupq_n_f32((v)[n]))
SI float32x4_t vfmaq_f32(float32x4_t a, float32x4_t b, float32x4_t c) { return __builtin_elementwise_fma(b, c, a); }
SI float32x2_t vfma_f32(float32x2_t a, float32x2_t b, float32x2_t c) { return __builtin_elementwise_fma(b, c, a); }
SI float32x4_t vfmsq_f32(float32x4_t a, float32x4_t b, float32x4_t c) { return __builtin_elementwise_fma(-b, c, a); }
#define vfmaq_n_f32(a, b, x) vfmaq_f32(a, b, vdupq_n_f32(x))
#define vfmaq_lane_f32(a, b, v, n) vfmaq_f32(a, b, vdupq_n_f32((v)[n]))
#define vfmaq_laneq_f32(a, b, v, n) vfmaq_f32(a, b, vdupq_n_f32((v)[n]))
SI float32x4_t vminq_f32(float32x4_t a, float32x4_t b) { return __builtin_elementwise_minimum(a, b); }
SI float32x4_t vmaxq_f32(float32x4_t a, float32x4_t b) { return __builtin_elementwise_maximum(a, b); }
SI float32x2_t vmin_f32(float32x2_t a, float32x2_t b) { return __builtin_elementwise_minimum(a, b); }
SI float32x2_t vmax_f32(float32x2_t a, float32x2_t b) { return __builtin_elementwise_maximum(a, b); }
SI float32x2_t vpadd_f32(float32x2_t a, float32x2_t b) { return (float32x2_t){a[0] + a[1], b[0] + b[1]}; }
SI uint32x2_t vadd_u32(uint32x2_t a, uint32x2_t b) { return a + b; }
SI uint32x2_t vpadd_u32(uint32x2_t a, uint32x2_t b) { return (uint32x2_t){a[0] + a[1], b[0] + b[1]}; }
static __attribute__((noinline, cold, unused)) float simd_rsqrte_rare(float a) {  // zero, denormal, negative, infinite, not a number
  unsigned x = simd_bits(a), s = x & 0x80000000u;
  if (a != a) return a;
  if (!(x << 1)) return simd_float(s | 0x7f800000u);
  if (s) return simd_float(0x7fc00000u);
  if (x == 0x7f800000u) return 0.f;
  int e = 0;
  unsigned frac = x & 0x7fffff;
  while (!(frac >> 22)) frac <<= 1, e--;
  frac = (frac << 1) & 0x7fffff;
  const int scaled = (e & 1) ? 128 | int(frac >> 16) : 256 | int(frac >> 15);
  return simd_float((unsigned((380 - e) / 2) << 23) | (unsigned(simd_rsqrt_tab[scaled - 128]) << 15));
}
SI float simd_rsqrte(float a) {
  const unsigned x = simd_bits(a);
  if (__builtin_expect(x - 0x00800000u >= 0x7f000000u, 0)) return simd_rsqrte_rare(a);
  const unsigned e = x >> 23, frac = x & 0x7fffff;
  return simd_float(((380 - e) / 2 << 23) | (unsigned(simd_rsqrt_tab[(e & 1) ? frac >> 16 : 128 + (frac >> 15)]) << 15));
}
static __attribute__((noinline, cold, unused)) float simd_recpe_rare(float a) {
  const unsigned x = simd_bits(a), s = x & 0x80000000u, mag = x & 0x7fffffffu;
  if (a != a) return a;
  if (mag == 0x7f800000u) return simd_float(s);
  if (mag < (1u << 21)) return simd_float(s | 0x7f800000u);  // (zero, and what overflows)
  int e = int(mag >> 23);
  unsigned frac = mag & 0x7fffff;
  if (!e) {
    if (!(frac >> 22)) e = -1, frac = (frac << 2) & 0x7fffff;
    else frac = (frac << 1) & 0x7fffff;
  }
  int re = 253 - e;
  unsigned f = unsigned(simd_recip_tab[frac >> 15]) << 15;
  if (re == 0) f = (f >> 1) | (1u << 22);
  else if (re == -1) f = (f >> 2) | (1u << 21), re = 0;
  return simd_float(s | (unsigned(re) << 23) | f);
}
SI float simd_recpe(float a) {
  const unsigned x = simd_bits(a), e = (x >> 23) & 255;
  if (__builtin_expect(e - 1 >= 252, 0)) return simd_recpe_rare(a);
  return simd_float((x & 0x80000000u) | ((253 - e) << 23) | (unsigned(simd_recip_tab[(x >> 15) & 255]) << 15));
}
SI float simd_rsqrts(float a, float b) {
  const float r = __builtin_fmaf(-a, b, 3.f) * .5f;
  if (__builtin_expect(!(__builtin_fabsf(r) < __builtin_inff()), 0)) {
    if (a != a || b != b) return r;
    if (a == 0.f || b == 0.f) return 1.5f;  // (0 * infinity)
    return __builtin_fabsf(a) >= 2.3509887e-38f ? __builtin_fmaf(-a * .5f, b, 1.5f) : __builtin_fmaf(-a, b * .5f, 1.5f);
  }
  return r;
}
SI float simd_recps(float a, float b) {
  const float r = __builtin_fmaf(-a, b, 2.f);
  return __builtin_expect(r != r, 0) && a == a && b == b ? 2.f : r;
}
SI float32x2_t vrsqrte_f32(float32x2_t a) { return (float32x2_t){simd_rsqrte(a[0]), simd_rsqrte(a[1])}; }
SI float32x2_t vrsqrts_f32(float32x2_t a, float32x2_t b) { return (float32x2_t){simd_rsqrts(a[0], b[0]), simd_rsqrts(a[1], b[1])}; }
SI float32x2_t vrecpe_f32(float32x2_t a) { return (float32x2_t){simd_recpe(a[0]), simd_recpe(a[1])}; }
SI float32x2_t vrecps_f32(float32x2_t a, float32x2_t b) { return (float32x2_t){simd_recps(a[0], b[0]), simd_recps(a[1], b[1])}; }
SI uint32x2_t vreinterpret_u32_f32(float32x2_t a) { return (uint32x2_t)a; }
SI float32x2_t vreinterpret_f32_u32(uint32x2_t a) { return (float32x2_t)a; }
SI uint32x4_t vreinterpretq_u32_f32(float32x4_t a) { return (uint32x4_t)a; }
SI float32x4_t vreinterpretq_f32_u32(uint32x4_t a) { return (float32x4_t)a; }
SI float32x2_t vget_low_f32(float32x4_t a) { return a.lo; }
SI float32x2_t vget_high_f32(float32x4_t a) { return a.hi; }
SI uint32x2_t vget_low_u32(uint32x4_t a) { return a.lo; }
SI uint32x2_t vget_high_u32(uint32x4_t a) { return a.hi; }
SI float32x4_t vcombine_f32(float32x2_t a, float32x2_t b) { return __builtin_shufflevector(a, b, 0, 1, 2, 3); }
SI uint32x2_t vclez_f32(float32x2_t a) { return (uint32x2_t)(a <= 0.f); }
SI uint32x4_t vcgtq_f32(float32x4_t a, float32x4_t b) { return (uint32x4_t)(a > b); }
SI uint32x2_t vbic_u32(uint32x2_t a, uint32x2_t b) { return a & ~b; }
SI uint32x4_t vorrq_u32(uint32x4_t a, uint32x4_t b) { return a | b; }
SI float32x4_t vzip1q_f32(float32x4_t a, float32x4_t b) { return __builtin_shufflevector(a, b, 0, 4, 1, 5); }
SI float32x4_t vzip2q_f32(float32x4_t a, float32x4_t b) { return __builtin_shufflevector(a, b, 2, 6, 3, 7); }
SI float32x4_t vnegq_f32(float32x4_t a) { return -a; }
SI float32x2_t vneg_f32(float32x2_t a) { return -a; }
