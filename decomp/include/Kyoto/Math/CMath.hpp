#pragma once

#include "types.h"

class CTransform4d;
class CTransform4f;
class CVector2f;
class CVector3f;
class CVector4f;

class CMath {
public:
  // The values' names are guesses; anything else is linear.
  enum EEaseType { kET_Sine, kET_Quadratic };

  // Copies of the Neon instructions.
  static float ARM_rsqrte_f32(float v);
  static float ARM_recpe_f32(float v);
  static float ARM_rsqrts_f32(float a, float b);
  static float ARM_recps_f32(float a, float b);

  // A root is 0 for anything not above 0, the inverse of a float isn't checked.
  // Prime 1's
  static inline float Deg2Rad(float degrees) { return degrees * (1.0f / 360.0f) * (2.0f * 3.1415927f); }

  static int SqrtI(int v);
  static float SqrtF(float v);
  static double SqrtD(double v);
  static float InvSqrtI(int v);
  static float InvSqrtF(float v);
  static double InvSqrtD(double v);

  static float CeilingF(float v);
  static double CeilingD(double v);
  static bool IsEpsilon(float a, float b, float epsilon);
  static int Quantize(float v, uint max);
  static float DeQuantize(int v, float scale);

  static int ReverseBits(int v);
  static uint CountBits(uint v);
  static ulong CountBits(ulong v); // always 0
  static int FloorPowerOfTwo(int v);
  static uint FloorPowerOfTwo(uint v);
  static int CeilingPowerOfTwo(int v);
  static uint CeilingPowerOfTwo(uint v);
  static int LogBase2(int v);
  static uint LogBase2(uint v);
  static long LogBase2(long v);
  static ulong LogBase2(ulong v);
  static float LogBase2f(float v);

  static float FastSinR(float radians);
  static float FastCosR(float radians);
  static float FastArcCosR(float v);

  // Enlarges a square picture of one byte per pixel.
  static void BilinearFilter(uchar* src, int srcSize, uchar* dst, int dstSize);

  static CVector3f GetHermiteCurvePoint(const CVector3f& a, const CVector3f& b,
                                        const CVector3f& tangentA, const CVector3f& tangentB,
                                        float t);
  static CVector3f GetHermiteCurveTangent(const CVector3f& a, const CVector3f& b,
                                          const CVector3f& tangentA, const CVector3f& tangentB,
                                          float t);
  static CVector3f GetHermiteCurveAcceleration(const CVector3f& a, const CVector3f& b,
                                               const CVector3f& tangentA,
                                               const CVector3f& tangentB, float t);
  static CVector3f GetCatmullRomSplinePoint(const CVector3f& a, const CVector3f& b,
                                            const CVector3f& c, const CVector3f& d, float t);
  static CVector3f GetCatmullRomSplineTangent(const CVector3f& a, const CVector3f& b,
                                              const CVector3f& c, const CVector3f& d, float t);
  static CVector3f GetCatmullRomSplineAcceleration(const CVector3f& a, const CVector3f& b,
                                                   const CVector3f& c, const CVector3f& d, float t);
  static float GetCatmullRomSplinePoint(float a, float b, float c, float d, float t);
  static CVector3f GetRoundedCatmullRomSplinePoint(const CVector3f& a, const CVector3f& b,
                                                   const CVector3f& c, const CVector3f& d, float t);
  static CVector3f GetRoundedCatmullRomSplineTangent(const CVector3f& a, const CVector3f& b,
                                                     const CVector3f& c, const CVector3f& d,
                                                     float t);
  static CVector3f GetRoundedCatmullRomSplineAcceleration(const CVector3f& a, const CVector3f& b,
                                                          const CVector3f& c, const CVector3f& d,
                                                          float t);
  static CVector3f GetBezierPoint(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                  const CVector3f& d, float t);
  static CVector3f GetBezierTangent(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                    const CVector3f& d, float t);
  static CVector3f GetBezierAcceleration(const CVector3f& a, const CVector3f& b,
                                         const CVector3f& c, const CVector3f& d, float t);
  static CVector3f GetBSplinePoint(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                   const CVector3f& d, float t);
  static CVector3f GetBSplineInitialPoint(const CVector3f& a, const CVector3f& b,
                                          const CVector3f& c);
  static CVector3f GetBSplineTangent(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                                     const CVector3f& d, float t);
  static CVector3f GetBSplineAcceleration(const CVector3f& a, const CVector3f& b,
                                          const CVector3f& c, const CVector3f& d, float t);
  static float EaseInOut(float t, EEaseType type, float easeIn, float easeOut, float from, float to,
                         float speed);
  static float PhongBlob(float v, float exponent);

  // Perlin noise. It repeats after size steps, a power of two up to 256.
  static float Noise1d(float x, uint size);
  static float Noise2d(float x, float y, uint size);
  static float Noise3d(float x, float y, float z, uint size);
  static float Noise4d(float x, float y, float z, float w, uint size);
  static CVector2f CurlNoise2d(float x, float y, float step, uint size);
  static CVector2f CurlNoise2dSliceXY(float x, float y, float step, uint size);
  static CVector2f CurlNoise2dSliceXZ(float x, float z, float step, uint size);
  static CVector2f CurlNoise2dSliceYZ(float y, float z, float step, uint size);
  static CVector3f CurlNoise3d(float x, float y, float z, float step, uint size);

  static CVector3f ToBaryCoords(const CVector2f& a, const CVector2f& b, const CVector2f& c,
                                const CVector2f& point);
  static CVector3f WorldToBary3d(const CVector3f& origin, const CVector3f& a, const CVector3f& b,
                                 const CVector3f& c, const CVector3f& point);
  static CVector3f BaryToWorld(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                               const CVector3f& bary);
  // How far along a to c and a to b the closest point is goes to alongC and alongB, if not null.
  static float TrianglePointSquareDistance(const CVector3f& point, const CVector3f& a,
                                           const CVector3f& b, const CVector3f& c, float* alongC,
                                           float* alongB);
  static CVector3f ClosestPointOnTriangle(const CVector3f& point, const CVector3f& a,
                                          const CVector3f& b, const CVector3f& c);

  // A recursive Gaussian blur over time: X weighs the new value, the others the last three results.
  static CVector4f GaussianFilterKernel(float sigma);
  static float GaussianFilterUpdate(const CVector4f& kernel, float v, float& last1, float& last2,
                                    float& last3);
  static CVector4f GaussianFilterUpdate(const CVector4f& kernel, CVector4f v, CVector4f& last1,
                                        CVector4f& last2, CVector4f& last3);
  static CVector3f GaussianFilterUpdate(const CVector4f& kernel, CVector3f v, CVector3f& last1,
                                        CVector3f& last2, CVector3f& last3);

  static bool IsTransformMirrored(const CTransform4f& xf);
  static bool IsTransformMirrored(const CTransform4d& xf);
  static float GetTransformMirroredSign(const CTransform4f& xf);
  static double GetTransformMirroredSign(const CTransform4d& xf);

  // They return how many roots there are. The arrays start with the constant term.
  static int SolveQuadratic(float a, float b, float c, float* roots);
  static int SolveCubic(const float* coefficients, float* roots);
  static int SolveQuartic(const float* coefficients, float* roots);
  // -1 if there is nothing to solve.
  static int SolveCubicDouble(double c0, double c1, double c2, double c3, double* roots,
                              double epsilon);

  static constexpr float skPi = 3.1415927f; // name is a guess

  // Name from the GameCube game: pick by sign, no branch.
  static inline float FastFSel(float v, float ge, float lt) { return v >= 0.f ? ge : lt; }
  static inline const float& FastFSelRef(float v, const float& ge, const float& lt) {
    return v >= 0.f ? ge : lt;
  }
  // Names are guesses: always inlined in Remastered.
  static inline float FastMin(float a, float b) { return FastFSel(a - b, b, a); }
  static inline float FastMax(float a, float b) { return FastFSel(a - b, a, b); }

  // The fmin and fmax instructions: a NaN stays a NaN.
  static inline float NeonMin(float a, float b) { return __builtin_elementwise_minimum(a, b); }
  static inline float NeonMax(float a, float b) { return __builtin_elementwise_maximum(a, b); }

  static inline bool IsFinite(float v) { return __builtin_isfinite(v); }
  static inline bool IsFinite(double v) { return __builtin_isfinite(v); }
  static inline float SignedSquare(float v) { return v >= 0.f ? v * v : -(v * v); }

  static inline float Rad2Rev(float rad) { return rad * 0.15915494f; }
  static inline float Clamp(float min, float v, float max) {
    return FastMin(FastMax(min, v), max);
  }
  template < typename T >
  static inline T Clamp(T min, T v, T max) {
    return v < min ? min : (max < v ? max : v);
  }
};
