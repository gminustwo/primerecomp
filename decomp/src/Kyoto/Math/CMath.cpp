#include "Kyoto/Math/CMath.hpp"

#include "Kyoto/Math/CTransform4d.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "libm.h"

#include "Simd.hpp"

static const float kTwoPi = 6.2831855f;
static const float kHalfPi = 1.5707964f;

// What the processor's estimate instructions give for the top bits of a number.
struct SEstimates {
  uint mMantissas[256];
};

static constexpr SEstimates MakeReciprocalEstimates() {
  SEstimates table = {};
  for (uint i = 0; i < 256; ++i) {
    const uint estimate = ((1 << 19) / ((256 + i) * 2 + 1) + 1) / 2;
    table.mMantissas[i] = (estimate - 256) << 15;
  }
  return table;
}

// The top bit of the index is the lowest bit of the exponent.
static constexpr SEstimates MakeRootEstimates() {
  SEstimates table = {};
  for (uint i = 0; i < 256; ++i) {
    const uint v = i >= 128 ? i * 2 + 1 : (256 + i * 2 + 1) * 2;
    uint root = 512;
    while (v * (root + 1) * (root + 1) < 1 << 28) {
      ++root;
    }
    table.mMantissas[i] = (((root + 1) / 2) & 0xff) << 15;
  }
  return table;
}

static constexpr SEstimates kReciprocalEstimates = MakeReciprocalEstimates();
static constexpr SEstimates kRootEstimates = MakeRootEstimates();

static inline uint FloatBits(float v) { return __builtin_bit_cast(uint, v); }
static inline float FloatFromBits(uint v) { return __builtin_bit_cast(float, v); }

float CMath::ARM_rsqrte_f32(float v) {
  const uint bits = FloatBits(v);
  const uint exponent = (((bits >> 23) & 0xff) << 22) - 0x1fc00000;
  return FloatFromBits((0x3f000000 - (exponent & 0xff800000)) |
                       kRootEstimates.mMantissas[(bits >> 16) & 0xff]);
}

float CMath::ARM_recpe_f32(float v) {
  const uint bits = FloatBits(v);
  return FloatFromBits((bits & 0x80000000) | (0x7e800000 - (bits & 0x7f800000)) |
                       kReciprocalEstimates.mMantissas[(bits >> 15) & 0xff]);
}

float CMath::ARM_rsqrts_f32(float a, float b) { return float((3.0 - double(a) * b) * 0.5); }

float CMath::ARM_recps_f32(float a, float b) { return float(2.0 - double(a) * b); }

// The other lane is unused.
static inline float32x2_t InvSqrtLane(float v) {
  float32x2_t x = vset_lane_f32(v, vdup_n_f32(1.f), 0);
  x = vmax_f32(x, vset_lane_f32(1e-35f, vdup_n_f32(0.f), 0));
  float32x2_t e = vrsqrte_f32(x);
  e = vmul_f32(e, vrsqrts_f32(x, vmul_f32(e, e)));
  return vmul_f32(e, vrsqrts_f32(x, vmul_f32(e, e)));
}

int CMath::SqrtI(int v) {
  if (v < 1) {
    return 0;
  }
  const float f = float(v);
  return int(f * InvSqrtF(f));
}

float CMath::SqrtF(float v) {
  if (v > 0.f) {
    return v * InvSqrtF(v);
  }
  return 0.f;
}

double CMath::SqrtD(double v) { return v > 0.0 ? InvSqrtD(v) * v : 0.0; }

float CMath::InvSqrtI(int v) {
  if (v < 1) {
    return 0.f;
  }
  return InvSqrtF(float(v));
}

float CMath::InvSqrtF(float v) { return vget_lane_f32(InvSqrtLane(v), 0); }

double CMath::InvSqrtD(double v) {
  if (v > 0.0) {
    const double half = v * 0.5;
    double e = vget_lane_f32(vrsqrte_f32(vset_lane_f32(float(v), vdup_n_f32(1.f), 0)), 0);
    e = (1.5 - half * (e * e)) * e;
    e = (1.5 - half * (e * e)) * e;
    e = (1.5 - half * (e * e)) * e;
    e = (1.5 - half * (e * e)) * e;
    return e;
  }
  return 0.0;
}

static const double kSqrt3 = CMath::SqrtD(3.0);

float CMath::CeilingF(float v) {
  const float floor = __builtin_floorf(v);
  return floor == v ? v : floor + 1.f;
}

double CMath::CeilingD(double v) {
  const double floor = __builtin_floor(v);
  return floor == v ? v : floor + 1.0;
}

int CMath::ReverseBits(int v) {
  uint bits = uint(v);
  bits = (bits >> 16) | (bits << 16);
  bits = ((bits >> 8) & 0x00ff00ff) | ((bits << 8) & 0xff00ff00);
  bits = ((bits >> 4) & 0x0f0f0f0f) | ((bits << 4) & 0xf0f0f0f0);
  bits = ((bits >> 2) & 0x33333333) | ((bits << 2) & 0xcccccccc);
  bits = ((bits >> 1) & 0x55555555) | ((bits << 1) & 0xaaaaaaaa);
  return int(bits);
}

void CMath::BilinearFilter(uchar* src, int srcSize, uchar* dst, int dstSize) {
  if (dstSize < 1) {
    return;
  }

  // The weights are in halves of a destination pixel.
  const int scale = dstSize / srcSize;
  const int fullWeight = scale * 2;
  const int firstNear = scale - 1;
  const int firstFar = fullWeight - firstNear;
  const int divisor = scale * scale * 16;

  int topLeft = src[0];
  int bottomLeft = topLeft;
  int topRight = topLeft;
  int bottomRight = topLeft;

  int row = 0;
  int top = firstNear;
  int bottom = firstFar;
  for (int y = 0; y < dstSize; ++y) {
    const uchar* line = src + row * srcSize;
    int column = 0;
    int left = firstNear;
    int right = firstFar;
    for (int x = 0; x < dstSize; ++x) {
      dst[x] = uchar(((topLeft * top + bottomLeft * bottom) * left +
                      (topRight * top + bottomRight * bottom) * right) /
                     divisor);
      right += 2;
      if (left < 2) {
        left = right;
        right = fullWeight - right;
        if (column + 1 < srcSize) {
          ++column;
        }
        topLeft = topRight;
        bottomLeft = bottomRight;
        topRight = line[column];
        bottomRight = line[column + srcSize];
      } else {
        left -= 2;
      }
    }

    bottom += 2;
    if (top < 2) {
      top = bottom;
      bottom = fullWeight - bottom;
      if (row + 1 < srcSize) {
        ++row;
      }
    } else {
      top -= 2;
    }
    dst += dstSize;
  }
}

static inline CVector3f Blend(const CVector3f& a, float weightA, const CVector3f& b, float weightB,
                              const CVector3f& c, float weightC, const CVector3f& d,
                              float weightD) {
  return a * weightA + b * weightB + c * weightC + d * weightD;
}

static inline CVector3f HermitePoint(const CVector3f& a, const CVector3f& b,
                                     const CVector3f& tangentA, const CVector3f& tangentB,
                                     float t) {
  const float t2 = t * t;
  const float t3 = t2 * t;
  return Blend(a, 2.f * t3 - 3.f * t2 + 1.f, b, 3.f * t2 - 2.f * t3, tangentA, t3 - 2.f * t2 + t,
               tangentB, t3 - t2);
}

static inline CVector3f HermiteTangent(const CVector3f& a, const CVector3f& b,
                                       const CVector3f& tangentA, const CVector3f& tangentB,
                                       float t) {
  const float t2 = t * t;
  return Blend(a, 6.f * t2 - 6.f * t, b, 6.f * t - 6.f * t2, tangentA, 3.f * t2 - 4.f * t + 1.f,
               tangentB, 3.f * t2 - 2.f * t);
}

static inline CVector3f HermiteAcceleration(const CVector3f& a, const CVector3f& b,
                                            const CVector3f& tangentA, const CVector3f& tangentB,
                                            float t) {
  return Blend(a, 12.f * t - 6.f, b, 6.f - 12.f * t, tangentA, 6.f * t - 4.f, tangentB,
               6.f * t - 2.f);
}

CVector3f CMath::GetHermiteCurvePoint(const CVector3f& a, const CVector3f& b,
                                      const CVector3f& tangentA, const CVector3f& tangentB,
                                      float t) {
  if (t <= 0.f) {
    return a;
  }
  if (t >= 1.f) {
    return b;
  }
  return HermitePoint(a, b, tangentA, tangentB, t);
}

CVector3f CMath::GetHermiteCurveTangent(const CVector3f& a, const CVector3f& b,
                                        const CVector3f& tangentA, const CVector3f& tangentB,
                                        float t) {
  return HermiteTangent(a, b, tangentA, tangentB, t);
}

CVector3f CMath::GetHermiteCurveAcceleration(const CVector3f& a, const CVector3f& b,
                                             const CVector3f& tangentA, const CVector3f& tangentB,
                                             float t) {
  return HermiteAcceleration(a, b, tangentA, tangentB, t);
}

CVector3f CMath::GetCatmullRomSplinePoint(const CVector3f& a, const CVector3f& b,
                                          const CVector3f& c, const CVector3f& d, float t) {
  if (t <= 0.f) {
    return b;
  }
  if (t >= 1.f) {
    return c;
  }
  const float t2 = t * t;
  const float t3 = t2 * t;
  return Blend(a, t2 - 0.5f * t3 - 0.5f * t, b, 1.5f * t3 - 2.5f * t2 + 1.f, c,
               0.5f * t + (2.f * t2 - 1.5f * t3), d, 0.5f * t3 - 0.5f * t2);
}

CVector3f CMath::GetCatmullRomSplineTangent(const CVector3f& a, const CVector3f& b,
                                            const CVector3f& c, const CVector3f& d, float t) {
  const float t2 = t * t;
  return Blend(a, 4.f * t - 3.f * t2 - 1.f, b, 9.f * t2 - 10.f * t, c, 8.f * t - 9.f * t2 + 1.f, d,
               3.f * t2 - 2.f * t) *
         0.5f;
}

CVector3f CMath::GetCatmullRomSplineAcceleration(const CVector3f& a, const CVector3f& b,
                                                 const CVector3f& c, const CVector3f& d, float t) {
  return Blend(a, 2.f - 3.f * t, b, 9.f * t - 5.f, c, 4.f - 9.f * t, d, 3.f * t - 1.f);
}

float CMath::GetCatmullRomSplinePoint(float a, float b, float c, float d, float t) {
  if (t <= 0.f) {
    return b;
  }
  if (t >= 1.f) {
    return c;
  }
  const float t2 = t * t;
  const float t3 = t2 * t;
  return (t2 - 0.5f * t3 - 0.5f * t) * a + (1.5f * t3 - 2.5f * t2 + 1.f) * b +
         (0.5f * t + (2.f * t2 - 1.5f * t3)) * c + (0.5f * t3 - 0.5f * t2) * d;
}

static inline CVector3f DirectionOrForward(const CVector3f& v) {
  return v.IsNormalizable() ? v : CVector3f::skForwardVector;
}

static inline CVector3f NormalizedOrForward(CVector3f v) {
  if (v.IsNormalizable()) {
    v.Normalize();
  } else {
    v = CVector3f::skForwardVector;
  }
  return v;
}

// Tangents halfway between the directions to both neighbors. False if b and c are the same point.
static inline bool MakeRoundedTangents(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                       const CVector3f& d, CVector3f& tangentB,
                                       CVector3f& tangentC) {
  const CVector3f delta = c - b;
  if (!delta.IsNormalizable()) {
    return false;
  }
  const CVector3f previous = DirectionOrForward(a - b);
  tangentB = NormalizedOrForward(delta.AsNormalized() - previous.AsNormalized());
  const CVector3f next = DirectionOrForward(d - c);
  tangentC = NormalizedOrForward(next.AsNormalized() - (-delta).AsNormalized());
  const float distance = delta.Magnitude();
  tangentB = tangentB * distance;
  tangentC = tangentC * distance;
  return true;
}

CVector3f CMath::GetRoundedCatmullRomSplinePoint(const CVector3f& a, const CVector3f& b,
                                                 const CVector3f& c, const CVector3f& d, float t) {
  if (t <= 0.f) {
    return b;
  }
  if (t >= 1.f) {
    return c;
  }
  CVector3f tangentB;
  CVector3f tangentC;
  if (!MakeRoundedTangents(a, b, c, d, tangentB, tangentC)) {
    return b;
  }
  return HermitePoint(b, c, tangentB, tangentC, t);
}

CVector3f CMath::GetRoundedCatmullRomSplineTangent(const CVector3f& a, const CVector3f& b,
                                                   const CVector3f& c, const CVector3f& d,
                                                   float t) {
  CVector3f tangentB;
  CVector3f tangentC;
  if (!MakeRoundedTangents(a, b, c, d, tangentB, tangentC)) {
    return b;
  }
  return HermiteTangent(b, c, tangentB, tangentC, t);
}

CVector3f CMath::GetRoundedCatmullRomSplineAcceleration(const CVector3f& a, const CVector3f& b,
                                                        const CVector3f& c, const CVector3f& d,
                                                        float t) {
  CVector3f tangentB;
  CVector3f tangentC;
  if (!MakeRoundedTangents(a, b, c, d, tangentB, tangentC)) {
    return b;
  }
  return HermiteAcceleration(b, c, tangentB, tangentC, t);
}

CVector3f CMath::GetBezierPoint(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                const CVector3f& d, float t) {
  const float s = 1.f - t;
  const float s2 = s * s;
  const float t2 = t * t;
  return Blend(a, s * s2, b, 3.f * t * s2, c, 3.f * t2 * s, d, t2 * t);
}

CVector3f CMath::GetBezierTangent(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                  const CVector3f& d, float t) {
  const float t2 = t * t;
  return Blend(a, 6.f * t - 3.f - 3.f * t2, b, 3.f - 12.f * t + 9.f * t2, c, 6.f * t - 9.f * t2, d,
               3.f * t2);
}

CVector3f CMath::GetBezierAcceleration(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                       const CVector3f& d, float t) {
  return Blend(a, 6.f - 6.f * t, b, 18.f * t - 12.f, c, 6.f - 18.f * t, d, 6.f * t);
}

CVector3f CMath::GetBSplinePoint(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                 const CVector3f& d, float t) {
  const float u = Clamp(0.f, t, 1.f);
  const float u2 = u * u;
  const float u3 = u * u2;
  // Only the powers are clamped, not t itself.
  return Blend(a, 3.f * u2 - u3 - 3.f * t + 1.f, b, 3.f * u3 - 6.f * u2 + 4.f, c,
               3.f * t + (3.f * u2 - 3.f * u3) + 1.f, d, u3) *
         (1.f / 6.f);
}

CVector3f CMath::GetBSplineInitialPoint(const CVector3f& a, const CVector3f& b,
                                        const CVector3f& c) {
  return (b * 4.f + a + c) * (1.f / 6.f);
}

CVector3f CMath::GetBSplineTangent(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                   const CVector3f& d, float t) {
  t = Clamp(0.f, t, 1.f);
  const float t2 = t * t;
  return Blend(a, 6.f * t - 3.f * t2 - 3.f, b, 9.f * t2 - 12.f * t, c, 6.f * t - 9.f * t2 + 3.f, d,
               3.f * t2) *
         (1.f / 6.f);
}

CVector3f CMath::GetBSplineAcceleration(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                        const CVector3f& d, float t) {
  return Blend(a, 1.f - t, b, 3.f * t - 2.f, c, 1.f - 3.f * t, d, t);
}

bool CMath::IsEpsilon(float a, float b, float epsilon) {
  return __builtin_fabsf(a - b) < epsilon;
}

// Ken Perlin's permutation, twice so that sums needn't wrap.
#define PERLIN_PERMUTATION                                                                         \
    151, 160, 137, 91, 90, 15, 131, 13, 201, 95, 96, 53, 194, 233, 7, 225, 140, 36, 103, 30, 69, \
    142, 8, 99, 37, 240, 21, 10, 23, 190, 6, 148, 247, 120, 234, 75, 0, 26, 197, 62, 94, 252, 219, \
    203, 117, 35, 11, 32, 57, 177, 33, 88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175, \
    74, 165, 71, 134, 139, 48, 27, 166, 77, 146, 158, 231, 83, 111, 229, 122, 60, 211, 133, 230, \
    220, 105, 92, 41, 55, 46, 245, 40, 244, 102, 143, 54, 65, 25, 63, 161, 1, 216, 80, 73, 209, 76, \
    132, 187, 208, 89, 18, 169, 200, 196, 135, 130, 116, 188, 159, 86, 164, 100, 109, 198, 173, 186, \
    3, 64, 52, 217, 226, 250, 124, 123, 5, 202, 38, 147, 118, 126, 255, 82, 85, 212, 207, 206, 59, \
    227, 47, 16, 58, 17, 182, 189, 28, 42, 223, 183, 170, 213, 119, 248, 152, 2, 44, 154, 163, 70, \
    221, 153, 101, 155, 167, 43, 172, 9, 129, 22, 39, 253, 19, 98, 108, 110, 79, 113, 224, 232, 178, \
    185, 112, 104, 218, 246, 97, 228, 251, 34, 242, 193, 238, 210, 144, 12, 191, 179, 162, 241, 81, \
    51, 145, 235, 249, 14, 239, 107, 49, 192, 214, 31, 181, 199, 106, 157, 184, 84, 204, 176, 115, \
    121, 50, 45, 127, 4, 150, 254, 138, 236, 205, 93, 222, 114, 67, 29, 24, 72, 243, 141, 128, 195, \
    78, 66, 215, 61, 156, 180,
static const uchar kPermutation[512] = {PERLIN_PERMUTATION PERLIN_PERMUTATION};
#undef PERLIN_PERMUTATION

static inline float Fade(float t) { return t * (t * t) * (t * (t * 6.f - 15.f) + 10.f); }

static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }

static inline float Gradient3d(uint hash, float x, float y, float z) {
  const uint h = hash & 15;
  const float u = h < 8 ? x : y;
  const float v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
  return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

static inline float Gradient4d(uint hash, float x, float y, float z, float w) {
  float a = x;
  float b = y;
  float c = z;
  switch ((hash >> 3) & 3) {
  case 1:
    a = w;
    b = x;
    c = y;
    break;
  case 2:
    a = z;
    b = w;
    c = x;
    break;
  case 3:
    a = y;
    b = z;
    c = w;
    break;
  }
  return ((hash & 4) == 0 ? -a : a) + ((hash & 2) == 0 ? -b : b) + ((hash & 1) == 0 ? -c : c);
}

static float PerlinNoise(float x, float y, float z, uint size) {
  const int mask = int(size - 1);
  const int cellX = int(__builtin_floorf(x));
  const int cellY = int(__builtin_floorf(y));
  const int cellZ = int(__builtin_floorf(z));
  x -= __builtin_floorf(x);
  y -= __builtin_floorf(y);
  z -= __builtin_floorf(z);
  const float u = Fade(x);
  const float v = Fade(y);
  const float w = Fade(z);

  const uchar* p = kPermutation;
  const int x0 = cellX & mask;
  const int x1 = (cellX + 1) & mask;
  const int y0 = cellY & mask;
  const int y1 = (cellY + 1) & mask;
  const int z0 = cellZ & mask;
  const int z1 = (cellZ + 1) & mask;
  const int h00 = p[y0 + p[x0]];
  const int h01 = p[y1 + p[x0]];
  const int h10 = p[y0 + p[x1]];
  const int h11 = p[y1 + p[x1]];

  return Lerp(Lerp(Lerp(Gradient3d(p[z0 + h00], x, y, z), //
                        Gradient3d(p[z0 + h10], x - 1.f, y, z), u),
                   Lerp(Gradient3d(p[z0 + h01], x, y - 1.f, z),
                        Gradient3d(p[z0 + h11], x - 1.f, y - 1.f, z), u),
                   v),
              Lerp(Lerp(Gradient3d(p[z1 + h00], x, y, z - 1.f),
                        Gradient3d(p[z1 + h10], x - 1.f, y, z - 1.f), u),
                   Lerp(Gradient3d(p[z1 + h01], x, y - 1.f, z - 1.f),
                        Gradient3d(p[z1 + h11], x - 1.f, y - 1.f, z - 1.f), u),
                   v),
              w);
}

float CMath::Noise1d(float x, uint size) { return PerlinNoise(x, 0.f, 0.f, size); }

float CMath::Noise2d(float x, float y, uint size) { return PerlinNoise(x, y, 0.f, size); }

float CMath::Noise3d(float x, float y, float z, uint size) { return PerlinNoise(x, y, z, size); }

float CMath::Noise4d(float x, float y, float z, float w, uint size) {
  const int mask = int(size - 1);
  const int cellX = int(__builtin_floorf(x));
  const int cellY = int(__builtin_floorf(y));
  const int cellZ = int(__builtin_floorf(z));
  const int cellW = int(__builtin_floorf(w));
  x -= __builtin_floorf(x);
  y -= __builtin_floorf(y);
  z -= __builtin_floorf(z);
  w -= __builtin_floorf(w);

  const uchar* p = kPermutation;
  // The gradient's part of each corner of the cell, X the fastest.
  float corners[16];
  for (int i = 0; i < 16; ++i) {
    const int dx = i & 1;
    const int dy = (i >> 1) & 1;
    const int dz = (i >> 2) & 1;
    const int dw = (i >> 3) & 1;
    int hash = p[(cellX + dx) & mask];
    hash = p[((cellY + dy) & mask) + hash];
    hash = p[((cellZ + dz) & mask) + hash];
    hash = p[((cellW + dw) & mask) + hash];
    corners[i] = Gradient4d(uint(hash), dx != 0 ? x - 1.f : x, dy != 0 ? y - 1.f : y,
                            dz != 0 ? z - 1.f : z, dw != 0 ? w - 1.f : w);
  }

  const float fades[4] = {Fade(x), Fade(y), Fade(z), Fade(w)};
  for (int axis = 0, count = 8; axis < 4; ++axis, count /= 2) {
    for (int i = 0; i < count; ++i) {
      corners[i] = Lerp(corners[i * 2], corners[i * 2 + 1], fades[axis]);
    }
  }
  return corners[0];
}

CVector2f CMath::CurlNoise2d(float x, float y, float step, uint size) {
  return CurlNoise2dSliceXY(x, y, step, size);
}

CVector2f CMath::CurlNoise2dSliceXY(float x, float y, float step, uint size) {
  const float scale = 1.f / (step + step);
  const float dx = Noise3d(x + step, y, 0.f, size) - Noise3d(x - step, y, 0.f, size);
  const float dy = Noise3d(x, y + step, 0.f, size) - Noise3d(x, y - step, 0.f, size);
  return CVector2f(scale * dy, scale * -dx);
}

CVector2f CMath::CurlNoise2dSliceXZ(float x, float z, float step, uint size) {
  const float scale = 1.f / (step + step);
  const float dx = Noise3d(x + step, 0.f, z, size) - Noise3d(x - step, 0.f, z, size);
  const float dz = Noise3d(x, 0.f, z + step, size) - Noise3d(x, 0.f, z - step, size);
  return CVector2f(scale * dz, scale * -dx);
}

CVector2f CMath::CurlNoise2dSliceYZ(float y, float z, float step, uint size) {
  const float scale = 1.f / (step + step);
  const float dy = Noise3d(0.f, y + step, z, size) - Noise3d(0.f, y - step, z, size);
  const float dz = Noise3d(0.f, y, z + step, size) - Noise3d(0.f, y, z - step, size);
  return CVector2f(scale * dz, scale * -dy);
}

CVector3f CMath::CurlNoise3d(float x, float y, float z, float step, uint size) {
  const float scale = 1.f / (step + step);
  const float dx = scale * (Noise3d(x + step, y, z, size) - Noise3d(x - step, y, z, size));
  const float dy = scale * (Noise3d(x, y + step, z, size) - Noise3d(x, y - step, z, size));
  const float dz = scale * (Noise3d(x, y, z + step, size) - Noise3d(x, y, z - step, size));
  return CVector3f(dy - dz, dz - dx, dx - dy);
}

static inline float Cross2d(float ax, float ay, float bx, float by) { return ax * by - bx * ay; }

CVector3f CMath::ToBaryCoords(const CVector2f& a, const CVector2f& b, const CVector2f& c,
                              const CVector2f& point) {
  const float scale = 1.f / Cross2d(b.GetX() - a.GetX(), b.GetY() - a.GetY(), c.GetX() - a.GetX(),
                                    c.GetY() - a.GetY());
  const float ax = a.GetX() - point.GetX();
  const float ay = a.GetY() - point.GetY();
  const float bx = b.GetX() - point.GetX();
  const float by = b.GetY() - point.GetY();
  const float cx = c.GetX() - point.GetX();
  const float cy = c.GetY() - point.GetY();
  return CVector3f(scale * Cross2d(bx, by, cx, cy), scale * Cross2d(cx, cy, ax, ay),
                   scale * Cross2d(ax, ay, bx, by));
}

// The point is relative to the origin, the corners aren't.
CVector3f CMath::WorldToBary3d(const CVector3f& origin, const CVector3f& a, const CVector3f& b,
                               const CVector3f& c, const CVector3f& point) {
  const CVector3f toA = a - origin;
  const CVector3f toB = b - origin;
  const CVector3f toC = c - origin;
  const CVector3f pointCrossB = CVector3f::Cross(point, toB);
  const CVector3f cCrossA = CVector3f::Cross(toC, toA);
  const float scale = 1.f / CVector3f::Dot(toA, pointCrossB);
  return CVector3f(CVector3f::Dot(toB, cCrossA) * scale, CVector3f::Dot(toC, pointCrossB) * scale,
                   CVector3f::Dot(point, cCrossA) * scale);
}

CVector3f CMath::BaryToWorld(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                             const CVector3f& bary) {
  return a * bary.GetX() + b * bary.GetY() + c * bary.GetZ();
}

// David Eberly's method: which of the regions around the triangle the projected point is in.
float CMath::TrianglePointSquareDistance(const CVector3f& point, const CVector3f& a,
                                         const CVector3f& b, const CVector3f& c, float* alongC,
                                         float* alongB) {
  const CVector3f toA = a - point;
  const CVector3f edgeB = b - a;
  const CVector3f edgeC = c - a;
  const float bb = edgeB.MagSquared();
  const float bc = CVector3f::Dot(edgeB, edgeC);
  const float cc = edgeC.MagSquared();
  const float dotB = CVector3f::Dot(toA, edgeB);
  const float dotC = CVector3f::Dot(toA, edgeC);
  const float base = toA.MagSquared();
  const float det = __builtin_fabsf(bb * cc - bc * bc);
  float s = bc * dotC - cc * dotB;
  float t = bc * dotB - bb * dotC;
  float distance;

  // Along the edge from a to b, to c, and between b and c.
  const auto onEdgeB = [&] {
    t = 0.f;
    if (dotB >= 0.f) {
      s = 0.f;
      distance = base;
    } else if (bb <= -dotB) {
      s = 1.f;
      distance = base + (bb + 2.f * dotB);
    } else {
      s = -dotB / bb;
      distance = base + dotB * s;
    }
  };
  const auto onEdgeC = [&] {
    s = 0.f;
    if (dotC >= 0.f) {
      t = 0.f;
      distance = base;
    } else if (cc <= -dotC) {
      t = 1.f;
      distance = base + (cc + 2.f * dotC);
    } else {
      t = -dotC / cc;
      distance = base + dotC * t;
    }
  };
  const auto inside = [&] {
    distance = base + (s * (2.f * dotB + (bb * s + bc * t)) + t * (2.f * dotC + (bc * s + cc * t)));
  };
  const auto atB = [&] {
    s = 1.f;
    t = 0.f;
    distance = base + (bb + 2.f * dotB);
  };
  const auto atC = [&] {
    s = 0.f;
    t = 1.f;
    distance = base + (cc + 2.f * dotC);
  };

  if (s + t <= det) {
    if (s < 0.f) {
      if (t < 0.f && dotB < 0.f) {
        onEdgeB();
      } else {
        onEdgeC();
      }
    } else if (t < 0.f) {
      onEdgeB();
    } else {
      const float scale = 1.f / det;
      s *= scale;
      t *= scale;
      inside();
    }
  } else {
    const float edgeSquared = cc + (bb - 2.f * bc);
    if (s < 0.f) {
      const float fromC = cc + dotC;
      const float fromA = bc + dotB;
      if (fromC > fromA) {
        const float along = fromC - fromA;
        if (along >= edgeSquared) {
          atB();
        } else {
          s = along / edgeSquared;
          t = 1.f - s;
          inside();
        }
      } else if (fromC <= 0.f) {
        atC();
      } else {
        s = 0.f;
        if (dotC >= 0.f) {
          t = 0.f;
          distance = base;
        } else {
          t = -dotC / cc;
          distance = base + dotC * t;
        }
      }
    } else if (t < 0.f) {
      const float fromB = bb + dotB;
      const float fromA = bc + dotC;
      if (fromB > fromA) {
        const float along = fromB - fromA;
        if (along >= edgeSquared) {
          atC();
        } else {
          t = along / edgeSquared;
          s = 1.f - t;
          inside();
        }
      } else if (fromB <= 0.f) {
        atB();
      } else {
        t = 0.f;
        if (dotB >= 0.f) {
          s = 0.f;
          distance = base;
        } else {
          s = -dotB / bb;
          distance = base + dotB * s;
        }
      }
    } else {
      const float along = cc + dotC - bc - dotB;
      if (along <= 0.f) {
        atC();
      } else if (along >= edgeSquared) {
        atB();
      } else {
        s = along / edgeSquared;
        t = 1.f - s;
        inside();
      }
    }
  }

  if (alongC != nullptr) {
    *alongC = t;
  }
  if (alongB != nullptr) {
    *alongB = s;
  }
  return FastMax(0.f, distance);
}

CVector3f CMath::ClosestPointOnTriangle(const CVector3f& point, const CVector3f& a,
                                        const CVector3f& b, const CVector3f& c) {
  float alongB = 0.f;
  float alongC = 0.f;
  TrianglePointSquareDistance(point, a, b, c, &alongC, &alongB);
  return a + (b - a) * alongB + (c - a) * alongC;
}

// Young and van Vliet's recursive filter.
CVector4f CMath::GaussianFilterKernel(float sigma) {
  float q;
  if (sigma >= 2.5f) {
    q = sigma * 0.98711f - 0.9633f;
  } else if (sigma >= 0.5f) {
    q = 3.97156f - SqrtF(1.f - sigma * 0.26891f) * 4.14554f;
  } else {
    q = 2.f * (sigma * 0.1147705f);
  }
  const float q2 = q * q;
  const float q3 = q * q2;
  const float b0 = 1.57825f + q * 2.44413f + q2 * 1.4281f + q3 * 0.422205f;
  const float b1 = q * 2.44413f + q2 * 2.85619f + q3 * 1.26661f;
  const float b2 = -(q2 * 1.4281f + q3 * 1.26661f);
  const float b3 = q3 * 0.422205f;
  const float y = b1 / b0;
  const float z = b2 / b0;
  const float w = b3 / b0;
  return CVector4f(1.f - (y + z + w), y, z, w);
}

float CMath::GaussianFilterUpdate(const CVector4f& kernel, float v, float& last1, float& last2,
                                  float& last3) {
  const float result =
      kernel.GetX() * v + kernel.GetY() * last1 + kernel.GetZ() * last2 + kernel.GetW() * last3;
  last3 = last2;
  last2 = last1;
  last1 = result;
  return result;
}

CVector4f CMath::GaussianFilterUpdate(const CVector4f& kernel, CVector4f v, CVector4f& last1,
                                      CVector4f& last2, CVector4f& last3) {
  const float x = kernel.GetX();
  const float y = kernel.GetY();
  const float z = kernel.GetZ();
  const float w = kernel.GetW();
  const CVector4f result(
      v.GetX() * x + last1.GetX() * y + last2.GetX() * z + last3.GetX() * w,
      v.GetY() * x + last1.GetY() * y + last2.GetY() * z + last3.GetY() * w,
      v.GetZ() * x + last1.GetZ() * y + last2.GetZ() * z + last3.GetZ() * w,
      v.GetW() * x + last1.GetW() * y + last2.GetW() * z + last3.GetW() * w);
  last3 = last2;
  last2 = last1;
  last1 = result;
  return result;
}

CVector3f CMath::GaussianFilterUpdate(const CVector4f& kernel, CVector3f v, CVector3f& last1,
                                      CVector3f& last2, CVector3f& last3) {
  const CVector3f result = v * kernel.GetX() + last1 * kernel.GetY() + last2 * kernel.GetZ() +
                           last3 * kernel.GetW();
  last3 = last2;
  last2 = last1;
  last1 = result;
  return result;
}

static inline float WrapAngle(float radians) {
  if (!(__builtin_fabsf(radians) <= CMath::skPi)) {
    radians -= float(int(radians * (1.f / kTwoPi))) * kTwoPi;
    const float wrapped =
        CMath::FastFSel(-CMath::skPi - radians, radians + kTwoPi, radians);
    radians = CMath::FastFSel(radians - CMath::skPi, radians - kTwoPi, wrapped);
  }
  return radians;
}

float CMath::FastSinR(float radians) {
  const float v = WrapAngle(radians);
  const float v2 = v * v;
  const float v3 = v2 * v;
  const float v5 = v2 * v3;
  const float v7 = v2 * v5;
  return v * 0.99980587f - v3 * 0.16621658f + v5 * 0.008087108f - v7 * 0.000152977f;
}

float CMath::FastCosR(float radians) {
  const float v = WrapAngle(radians);
  const float v2 = v * v;
  const float v4 = v2 * v2;
  const float v6 = v2 * v4;
  const float v8 = v2 * v6;
  return 1.f - v2 * 0.49998003f + v4 * 0.041620344f - v6 * 0.0013636103f + v8 * 2.0169435e-5f;
}

float CMath::FastArcCosR(float v) {
  if (__builtin_fabsf(v) > 0.925f) {
    return float(acos(v));
  }
  const float v2 = v * v;
  const float v3 = v2 * v;
  const float v5 = v2 * v3;
  const float v7 = v2 * v5;
  return kHalfPi - v * 0.9982272f - v3 * 0.20586604f + v5 * 0.114254236f - v7 * 0.29697824f;
}

int CMath::FloorPowerOfTwo(int v) { return v == 0 ? 0 : 1 << LogBase2(v); }

uint CMath::FloorPowerOfTwo(uint v) { return v == 0 ? 0 : 1 << LogBase2(v); }

int CMath::CeilingPowerOfTwo(int v) { return int(CeilingPowerOfTwo(uint(v))); }

uint CMath::CeilingPowerOfTwo(uint v) {
  const uint floor = FloorPowerOfTwo(v);
  return floor < v ? floor << 1 : floor;
}

int CMath::LogBase2(int v) { return int(LogBase2(uint(v))); }

// Each step's difference is negative, its top bit set, if the value has bits in the upper half.
uint CMath::LogBase2(uint v) {
  if (v == 0) {
    return 0;
  }
  uint result = ((0xffff - v) >> 27) & 16;
  v = (v >> result) & 0xffff;
  uint shift = ((0xff - v) >> 28) & 8;
  v = (v >> shift) & 0xff;
  result |= shift;
  shift = ((0xf - v) >> 29) & 4;
  v = (v >> shift) & 0xf;
  result |= shift;
  shift = ((3 - v) >> 30) & 2;
  v = (v >> shift) & 3;
  result |= shift;
  return result | (1 - v) >> 31;
}

long CMath::LogBase2(long v) { return long(LogBase2(ulong(v))); }

ulong CMath::LogBase2(ulong v) {
  if (v == 0) {
    return 0;
  }
  ulong result = ((0xffffffff - v) >> 58) & 32;
  v = (v >> result) & 0xffffffff;
  ulong shift = ((0xffff - v) >> 59) & 16;
  v = (v >> shift) & 0xffff;
  result |= shift;
  shift = ((0xff - v) >> 60) & 8;
  v = (v >> shift) & 0xff;
  result |= shift;
  shift = ((0xf - v) >> 61) & 4;
  v = (v >> shift) & 0xf;
  result |= shift;
  shift = ((3 - v) >> 62) & 2;
  v = (v >> shift) & 3;
  result |= shift;
  return result | (1 - v) >> 63;
}

float CMath::LogBase2f(float v) { return log2f(v); }

bool CMath::IsTransformMirrored(const CTransform4f& xf) { return xf.GetDeterminant() < 0.f; }

bool CMath::IsTransformMirrored(const CTransform4d& xf) { return xf.GetDeterminant() < 0.0; }

float CMath::GetTransformMirroredSign(const CTransform4f& xf) {
  return xf.GetDeterminant() >= 0.f ? 1.f : -1.f;
}

double CMath::GetTransformMirroredSign(const CTransform4d& xf) {
  return xf.GetDeterminant() >= 0.0 ? 1.0 : -1.0;
}

int CMath::SolveQuadratic(float a, float b, float c, float* roots) {
  if (__builtin_fabsf(a) < __FLT_EPSILON__) {
    if (__builtin_fabsf(b) < __FLT_EPSILON__) {
      return 0;
    }
    roots[0] = -c / b;
    return 1;
  }

  const float discriminant = b * b - 4.f * a * c;
  if (discriminant >= 0.f) {
    const float root = SqrtF(discriminant);
    const float scale = 0.5f / a;
    const float minus = scale * (-b - root);
    const float plus = scale * (root - b);
    if (a < 0.f) {
      roots[0] = plus;
      roots[1] = minus;
    } else {
      roots[0] = minus;
      roots[1] = plus;
    }
    return 2;
  }
  return 0;
}

static inline void SortPair(float& a, float& b) {
  if (b < a) {
    const float old = a;
    a = b;
    b = old;
  }
}

static inline float SignedCubeRoot(float v) {
  const float root = powf(__builtin_fabsf(v), 1.f / 3.f);
  return v > 0.f ? root : -root;
}

int CMath::SolveCubic(const float* coefficients, float* roots) {
  const float c0 = coefficients[0];
  const float c1 = coefficients[1];
  const float c2 = coefficients[2];
  const float c3 = coefficients[3];
  if (c3 == 0.f) {
    return SolveQuadratic(c2, c1, c0, roots);
  }

  const float shift = c2 / (c3 * 3.f);
  const float p = c1 / (c3 * 3.f) - shift * shift;
  const float q = (shift * (shift * (2.f * shift)) - (shift * c1 - c0) / c3) * -0.5f;
  const float p3 = p * (p * p);
  const float discriminant = p3 + q * q;
  int count;
  if (discriminant < 0.f) {
    const float angle = acosf(Clamp(-1.f, q / SqrtF(-p3), 1.f));
    const float scale = 2.f * powf(-p3, 1.f / 6.f);
    for (int i = 0; i < 3; ++i) {
      roots[i] = scale * cosf((angle + float(i) * kTwoPi) / 3.f) - shift;
    }
    SortPair(roots[0], roots[1]);
    SortPair(roots[1], roots[2]);
    SortPair(roots[0], roots[1]);
    count = 3;
  } else {
    const float root = SqrtF(discriminant);
    const float plus = SignedCubeRoot(q + root);
    roots[0] = plus + SignedCubeRoot(q - root) - shift;
    count = 1;
  }

  // One step of Newton's method.
  for (int i = 0; i < count; ++i) {
    const float x = roots[i];
    const float slope = coefficients[1] + x * (2.f * coefficients[2] + 3.f * x * coefficients[3]);
    if (slope != 0.f) {
      const float value =
          x * (coefficients[1] + x * (coefficients[2] + x * coefficients[3])) + coefficients[0];
      roots[i] = x - value / slope;
    }
  }
  return count;
}

int CMath::SolveQuartic(const float* coefficients, float* roots) {
  const float c4 = coefficients[4];
  if (c4 == 0.f) {
    return SolveCubic(coefficients, roots);
  }

  if (coefficients[3] == 0.f && coefficients[1] == 0.f) {
    float squares[2];
    const int count = SolveQuadratic(c4, coefficients[2], coefficients[0], squares);
    if (count == 0) {
      return 0;
    }
    const float larger = squares[count - 1];
    if (larger > 0.f) {
      const float first = SqrtF(larger);
      roots[0] = -first;
      roots[1] = first;
      if (count == 1) {
        return 2;
      }
      if (squares[0] > 0.f) {
        const float second = SqrtF(squares[0]);
        roots[1] = -second;
        roots[2] = second;
        roots[3] = first;
        return 4;
      }
      if (squares[0] == 0.f) {
        roots[1] = 0.f;
        roots[2] = first;
        return 3;
      }
      return 2;
    }
    // With a single square it isn't looked at whether that is below 0.
    if (count == 1 || larger == 0.f) {
      roots[0] = 0.f;
      return 1;
    }
    return 0;
  }

  const float inv = 1.f / c4;
  const float c1 = coefficients[1];
  const float c2 = coefficients[2];
  const float shift = inv * (coefficients[3] * 0.25f);
  const float r = inv * coefficients[0] +
                  shift * (shift * (inv * c2 - 3.f * shift * shift) - inv * c1);
  const float q = inv * c1 + shift * (8.f * shift * shift - inv * (2.f * c2));
  const float p = inv * c2 - 6.f * shift * shift;

  const float resolvent[4] = {p * (4.f * r) - q * q, -8.f * r, -4.f * p, 8.f};
  float resolventRoots[3];
  const int resolventCount = SolveCubic(resolvent, resolventRoots);
  if (resolventCount == 0) {
    return 0;
  }

  const float y = resolventRoots[resolventCount - 1];
  const float square = 2.f * y - p;
  const float root = SqrtF(square);
  float offset;
  if (root == 0.f) {
    const float offsetSquare = y * y - r;
    if (offsetSquare < 0.f) {
      return 0;
    }
    offset = SqrtF(offsetSquare);
  } else {
    offset = q / (2.f * root);
  }

  int count = 0;
  const float discriminant1 = square - 4.f * (y + offset);
  const float discriminant2 = square - 4.f * (y - offset);
  if (discriminant1 >= 0.f) {
    const float root1 = SqrtF(discriminant1);
    roots[0] = (root - root1) * 0.5f - shift;
    roots[1] = (root + root1) * 0.5f - shift;
    count = 2;
  }
  if (discriminant2 >= 0.f) {
    const float root2 = SqrtF(discriminant2);
    roots[count] = (-root - root2) * 0.5f - shift;
    roots[count + 1] = (root2 - root) * 0.5f - shift;
    count += 2;
  }

  // One step of Newton's method.
  for (int i = 0; i < count; ++i) {
    const float x = roots[i];
    const float slope =
        coefficients[1] +
        x * (2.f * coefficients[2] + x * (3.f * coefficients[3] + 4.f * x * coefficients[4]));
    if (slope != 0.f) {
      const float value =
          x * (coefficients[1] +
               x * (coefficients[2] + x * (coefficients[3] + x * coefficients[4]))) +
          coefficients[0];
      roots[i] = x - value / slope;
    }
  }

  if (count > 2) {
    SortPair(roots[0], roots[2]);
    SortPair(roots[1], roots[3]);
    SortPair(roots[0], roots[1]);
    SortPair(roots[2], roots[3]);
    SortPair(roots[1], roots[2]);
  }
  return count;
}

static inline double CubeRoot(double v) {
  return v >= 0.0 ? pow(v, 1.0 / 3.0) : -pow(-v, 1.0 / 3.0);
}

int CMath::SolveCubicDouble(double c0, double c1, double c2, double c3, double* roots,
                            double epsilon) {
  if (__builtin_fabs(c3) <= epsilon) {
    if (__builtin_fabs(c2) <= epsilon) {
      if (__builtin_fabs(c1) >= epsilon) {
        roots[0] = -c0 / c1;
        return 1;
      }
      return -1;
    }

    double discriminant = c1 * c1 - 4.0 * c0 * c2;
    if (__builtin_fabs(discriminant) <= epsilon) {
      discriminant = 0.0;
    }
    if (discriminant < 0.0) {
      return 0;
    }
    const double scale = 0.5 / c2;
    if (discriminant > 0.0) {
      const double root = SqrtD(discriminant);
      roots[0] = scale * (-c1 - root);
      roots[1] = scale * (root - c1);
      return 2;
    }
    roots[0] = -c1 * scale;
    return 1;
  }

  const double inv = 1.0 / c3;
  const double a = inv * c2;
  const double b = inv * c1;
  const double shift = a * (1.0 / 3.0);
  const double p = b - a * shift;
  const double q = (inv * c0 + a * (a * (2.0 * a) - 9.0 * b) * (1.0 / 27.0)) * 0.5;
  double discriminant = p * (p * p) * (1.0 / 27.0) + q * q;
  if (__builtin_fabs(discriminant) <= epsilon) {
    discriminant = 0.0;
  }

  if (discriminant > 0.0) {
    const double root = SqrtD(discriminant);
    roots[0] = CubeRoot(root - q);
    roots[0] = roots[0] + CubeRoot(-q - root) - shift;
    return 1;
  }
  if (discriminant < 0.0) {
    const double scale = SqrtD(p * (-1.0 / 3.0));
    const double angle = atan2(SqrtD(-discriminant), -q) * (1.0 / 3.0);
    const double c = cos(angle);
    const double s = sin(angle) * kSqrt3;
    roots[0] = 2.0 * scale * c - shift;
    roots[1] = -scale * (c + s) - shift;
    roots[2] = -scale * (c - s) - shift;
    return 3;
  }
  const double root = -CubeRoot(q);
  roots[0] = 2.0 * root - shift;
  roots[1] = -root - shift;
  return 2;
}

int CMath::Quantize(float v, uint max) {
  int result = int(__builtin_fabsf(v) * float(max) + 0.5f);
  if (uint(__builtin_abs(result)) > max) {
    result = int(max);
  }
  return v < 0.f ? -result : result;
}

float CMath::DeQuantize(int v, float scale) { return float(v) * scale; }

float CMath::PhongBlob(float v, float exponent) {
  return powf((cosf(Clamp(0.f, v, 1.f) * skPi) + 1.f) * 0.5f, exponent);
}

float CMath::EaseInOut(float t, EEaseType type, float easeIn, float easeOut, float from, float to,
                       float speed) {
  const float min = FastMin(from, to);
  const float range = FastMax(from, to) - min;
  t = Clamp(0.f, t, 1.f);
  easeIn = Clamp(0.f, easeIn, 1.f);
  easeOut = Clamp(0.f, easeOut, 1.f);

  if (type == kET_Sine) {
    const float inLength = 2.f * easeIn / skPi;
    const float outStart = easeOut + inLength - easeIn;
    const float outLength = 2.f * (1.f - easeOut) / skPi;
    const float length = outStart + outLength;
    if (t <= easeIn) {
      t = inLength * (sinf(t / easeIn * kHalfPi - kHalfPi) + 1.f) / length;
    } else if (t >= easeOut) {
      t = (outStart + outLength * sinf((t - easeOut) / (1.f - easeOut) * kHalfPi)) / length;
    } else {
      t = (t + inLength - easeIn) / length;
    }
  } else if (type == kET_Quadratic) {
    if (t <= easeIn) {
      t = t * t / (2.f * easeIn) * speed;
    } else if (t >= easeOut) {
      const float past = t - easeOut;
      t = easeIn * speed * 0.5f + (easeOut - easeIn) * speed +
          past * (speed - past / (1.f - easeOut) * speed * 0.5f);
    } else {
      t = easeIn * 0.5f * speed + (t - easeIn) * speed;
    }
  }

  return min + range * Clamp(0.f, t, 1.f);
}

uint CMath::CountBits(uint v) {
  v = (v & 0x55555555) + ((v >> 1) & 0x55555555);
  v = (v & 0x33333333) + ((v >> 2) & 0x33333333);
  v = (v & 0x07070707) + ((v >> 4) & 0x07070707);
  v = (v & 0x000f000f) + ((v >> 8) & 0x000f000f);
  return (v & 0x1f) + (v >> 16);
}

ulong CMath::CountBits(ulong) { return 0; }
