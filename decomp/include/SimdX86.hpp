#pragma once

// The vector operations of <arm_neon.h> that the source uses, for the PC's processors (the port's native build). Reciprocal
// estimates are exact quotients here, not the console's tables: the refinement steps after them end at the same value, give or
// take the last bit.
typedef float float32x2_t __attribute__((ext_vector_type(2)));
typedef float float32x4_t __attribute__((ext_vector_type(4)));
typedef unsigned uint32x2_t __attribute__((ext_vector_type(2)));
typedef unsigned uint32x4_t __attribute__((ext_vector_type(4)));
typedef int int32x2_t __attribute__((ext_vector_type(2)));
typedef int int32x4_t __attribute__((ext_vector_type(4)));
typedef unsigned char uint8x16_t __attribute__((ext_vector_type(16)));
#define SI static inline __attribute__((always_inline))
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
#define vmulxq_lane_f32(a, v, n) ((a) * (float)(v)[n])
#define vmulxq_laneq_f32(a, v, n) ((a) * (float)(v)[n])
SI float32x4_t vmulxq_f32(float32x4_t a, float32x4_t b) { return a * b; }
SI float32x2_t vmulx_f32(float32x2_t a, float32x2_t b) { return a * b; }
SI float32x4_t vfmaq_f32(float32x4_t a, float32x4_t b, float32x4_t c) { return __builtin_elementwise_fma(b, c, a); }
SI float32x2_t vfma_f32(float32x2_t a, float32x2_t b, float32x2_t c) { return __builtin_elementwise_fma(b, c, a); }
SI float32x4_t vfmsq_f32(float32x4_t a, float32x4_t b, float32x4_t c) { return __builtin_elementwise_fma(-b, c, a); }
#define vfmaq_n_f32(a, b, x) vfmaq_f32(a, b, vdupq_n_f32(x))
#define vfmaq_lane_f32(a, b, v, n) vfmaq_f32(a, b, vdupq_n_f32((v)[n]))
#define vfmaq_laneq_f32(a, b, v, n) vfmaq_f32(a, b, vdupq_n_f32((v)[n]))
SI float32x4_t vminq_f32(float32x4_t a, float32x4_t b) { return __builtin_elementwise_min(a, b); }
SI float32x4_t vmaxq_f32(float32x4_t a, float32x4_t b) { return __builtin_elementwise_max(a, b); }
SI float32x2_t vmin_f32(float32x2_t a, float32x2_t b) { return __builtin_elementwise_min(a, b); }
SI float32x2_t vmax_f32(float32x2_t a, float32x2_t b) { return __builtin_elementwise_max(a, b); }
SI float32x2_t vpadd_f32(float32x2_t a, float32x2_t b) { return (float32x2_t){a[0] + a[1], b[0] + b[1]}; }
SI uint32x2_t vadd_u32(uint32x2_t a, uint32x2_t b) { return a + b; }
SI uint32x2_t vpadd_u32(uint32x2_t a, uint32x2_t b) { return (uint32x2_t){a[0] + a[1], b[0] + b[1]}; }
SI float32x2_t vrsqrte_f32(float32x2_t a) { return 1.f / __builtin_elementwise_sqrt(a); }
SI float32x4_t vrsqrteq_f32(float32x4_t a) { return 1.f / __builtin_elementwise_sqrt(a); }
SI float32x2_t vrsqrts_f32(float32x2_t a, float32x2_t b) { return (3.f - a * b) * .5f; }
SI float32x2_t vrecpe_f32(float32x2_t a) { return 1.f / a; }
SI float32x2_t vrecps_f32(float32x2_t a, float32x2_t b) { return 2.f - a * b; }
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
