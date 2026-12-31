#include "Kyoto/Graphics/NLightProbe.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Graphics/NGraphicsFormatConversion.hpp"
#include "Kyoto/Materials/CShaderDefines.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "libm.h"

namespace {

const float kEpsilon = 1.1920929e-7f;

// Four numbers of 16 bits, a pixel of a probe texture.
struct SHalfPixel {
  ushort mRed;
  ushort mGreen;
  ushort mBlue;
  ushort mAlpha;
};

inline float LargestFinite() { return 3.4028235e38f; }

inline bool MakeFinite(float& v) {
  if (__builtin_isfinite(v)) {
    return true;
  }
  v = __builtin_isnan(v) ? 0.0f : v < 0.0f ? -LargestFinite() : LargestFinite();
  return false;
}

inline bool MakeFinite(CVector3f& v) {
  bool valid = MakeFinite(v[0]);
  valid &= MakeFinite(v[1]);
  valid &= MakeFinite(v[2]);
  return valid;
}

inline bool IsWithin(const CVector3f& v, float range) {
  return __builtin_fabsf(v.GetX()) <= range && __builtin_fabsf(v.GetY()) <= range &&
         __builtin_fabsf(v.GetZ()) <= range;
}

inline bool IsBetween(const CVector3f& v, float low, float high) {
  return v.GetX() >= low && v.GetX() <= high && v.GetY() >= low && v.GetY() <= high &&
         v.GetZ() >= low && v.GetZ() <= high;
}

inline CVector3f Clamp(const CVector3f& v, float low, float high) {
  return CVector3f(CMath::Clamp(low, v.GetX(), high), CMath::Clamp(low, v.GetY(), high),
                   CMath::Clamp(low, v.GetZ(), high));
}

inline CVector3f Blend(const CVector3f& a, const CVector3f& b, float t) {
  return (1.0f - t) * a + t * b;
}

inline CVector3f NotNegative(const CVector3f& v) {
  return CVector3f(CMath::NeonMax(v.GetX(), 0.0f), CMath::NeonMax(v.GetY(), 0.0f),
                   CMath::NeonMax(v.GetZ(), 0.0f));
}

inline float InverseOrZero(float v) { return v > kEpsilon ? FastReciprocalF(v) : 0.0f; }

inline void WriteHalf(void* out, float red, float green, float blue, float alpha) {
  using NGraphicsFormatConversion::convert_float32_to_float16;
  const ushort r = convert_float32_to_float16(red);
  const ushort g = convert_float32_to_float16(green);
  const ushort b = convert_float32_to_float16(blue);
  const ushort a = convert_float32_to_float16(alpha);
  *static_cast< SHalfPixel* >(out) = SHalfPixel{r, g, b, a};
}

inline void WriteHalf(void* out, const CVector3f& color) {
  using NGraphicsFormatConversion::convert_float32_to_float16;
  const ushort r = convert_float32_to_float16(color.GetX());
  const ushort g = convert_float32_to_float16(color.GetY());
  const ushort b = convert_float32_to_float16(color.GetZ());
  *static_cast< SHalfPixel* >(out) = SHalfPixel{r, g, b, 0};
}

inline CVector4f WithW(const CVector3f& v, float w) {
  return CVector4f(v.GetX(), v.GetY(), v.GetZ(), w);
}

// Directions and exponents as textures keep them, from 0 to 1.
inline CVector3f PackDirection(const CVector3f& v) { return (v + CVector3f::skOneVector) * 0.5f; }
inline CVector3f UnpackDirection(const CVector3f& v) { return v * 2.0f - CVector3f::skOneVector; }
inline CVector3f PackExponent(const CVector3f& v) { return (v - CVector3f::skOneVector) * 0.5f; }
inline CVector3f UnpackExponent(const CVector3f& v) { return v * 2.0f + CVector3f::skOneVector; }

} // namespace

// Each of a light's samples stands for a third of all directions.
template <>
void CSHProbe< CVector3f, 4 >::Project(const CVector3f& direction, const CVector3f& color) {
  static constexpr float kWeight = 4.1887903f;
  static constexpr float kBand0 = 0.28209478f;
  static constexpr float kBand1 = 0.4886025f;
  (*this)[0] += color * kWeight * kBand0;
  (*this)[1] += color * kWeight * kBand1 * direction.GetY();
  (*this)[2] += color * kWeight * kBand1 * direction.GetZ();
  (*this)[3] += color * kWeight * kBand1 * direction.GetX();
}

namespace NLightProbe {

// The files have x before y and z, and the terms of the second order in another order too.
void write_probe_sh4_to_stream(COutputStream& out, const CProbeSH4& probe) {
  probe[0].PutTo(out);
  probe[3].PutTo(out);
  probe[1].PutTo(out);
  probe[2].PutTo(out);
}

CProbeSH4 build_probe_sh4_from_stream(CInputStream& in) {
  const CVector3f ambient(in);
  const CVector3f x(in);
  const CVector3f y(in);
  const CVector3f z(in);
  CProbeSH4 probe;
  probe[0] = ambient;
  probe[3] = x;
  probe[1] = y;
  probe[2] = z;
  return probe;
}

CVector3f get_ambient_from_probe_sh4(const CProbeSH4& probe) { return probe[0]; }

CVector3f evaluate_probe_sh4(const CProbeSH4& probe, const CVector3f& direction) {
  return NotNegative(probe.Evaluate(direction));
}

CProbeSH4 lerp_probe_sh4(const CProbeSH4& a, const CProbeSH4& b, float t) {
  CProbeSH4 out;
  NSphericalHarmonics::lerp(a, b, t, out);
  return out;
}

bool ensure_numerically_valid(CProbeSH4& probe) {
  bool valid = true;
  for (int i = 0; i < 4; ++i) {
    valid &= MakeFinite(probe[i]);
  }
  return valid;
}

bool ensure_valid_for_probe_sh4_gpu(CProbeSH4& probe) { return true; }

SProbeSH4GPU build_probe_sh4_gpu(const CProbeSH4& probe) {
  const CVector3f& c = probe[0];
  const CVector3f& x = probe[3];
  const CVector3f& y = probe[1];
  const CVector3f& z = probe[2];
  SProbeSH4GPU out;
  out.mRed = CVector4f(x.GetX(), y.GetX(), z.GetX(), c.GetX());
  out.mGreen = CVector4f(x.GetY(), y.GetY(), z.GetY(), c.GetY());
  out.mBlue = CVector4f(x.GetZ(), y.GetZ(), z.GetZ(), c.GetZ());
  return out;
}

bool ensure_valid_for_probe_sh4_gpu_texture(CProbeSH4& probe) {
  const float range = NGraphicsFormatConversion::get_float16_max_range();
  if (IsWithin(probe[0], range) && IsWithin(probe[3], range) && IsWithin(probe[1], range) &&
      IsWithin(probe[2], range)) {
    return true;
  }
  CProbeSH4 clamped;
  for (int i = 0; i < 4; ++i) {
    clamped[i] = Clamp(probe[i], -range, range);
  }
  probe = clamped;
  return false;
}

void write_probe_sh4_gpu_raw_texture_layer(void* out, const CProbeSH4& probe,
                                           EProbeSH4GPUTextureLayer layer) {
  switch (layer) {
  case kPSH4_Ambient:
    WriteHalf(out, probe[0]);
    break;
  case kPSH4_X:
    WriteHalf(out, probe[3]);
    break;
  case kPSH4_Y:
    WriteHalf(out, probe[1]);
    break;
  case kPSH4_Z:
    WriteHalf(out, probe[2]);
    break;
  }
}

CVector3f get_ambient_from_probe_sh4(const SProbeSH4GPU& probe) {
  return CVector3f(probe.mRed.GetW(), probe.mGreen.GetW(), probe.mBlue.GetW());
}

void write_probe_nonlinear_to_stream(COutputStream& out, const SProbeNonlinear& probe) {
  probe.mAmbient.PutTo(out);
  probe.mRange.PutTo(out);
  probe.mExponent.PutTo(out);
  probe.mRedDirection.PutTo(out);
  probe.mGreenDirection.PutTo(out);
  probe.mBlueDirection.PutTo(out);
}

SProbeNonlinear build_probe_nonlinear_from_stream(CInputStream& in) {
  const CVector3f ambient(in);
  const CVector3f range(in);
  const CVector3f exponent(in);
  const CVector3f red(in);
  const CVector3f green(in);
  const CVector3f blue(in);
  return SProbeNonlinear{ambient, range, exponent, red, green, blue};
}

SProbeNonlinear& operator+=(SProbeNonlinear& a, const SProbeNonlinear& b) {
  a.mAmbient += b.mAmbient;
  a.mRange += b.mRange;
  a.mExponent += b.mExponent;
  a.mRedDirection += b.mRedDirection;
  a.mGreenDirection += b.mGreenDirection;
  a.mBlueDirection += b.mBlueDirection;
  return a;
}

SProbeNonlinear& operator*=(SProbeNonlinear& probe, float scale) {
  probe.mAmbient *= scale;
  probe.mRange *= scale;
  probe.mExponent *= scale;
  probe.mRedDirection *= scale;
  probe.mGreenDirection *= scale;
  probe.mBlueDirection *= scale;
  return probe;
}

SProbeNonlinear build_probe_nonlinear_from_probe_sh4(const CProbeSH4& probe) {
  const CVector3f ambient = probe[0];
  const CVector3f x = probe[3];
  const CVector3f y = probe[1];
  const CVector3f z = probe[2];
  // Longer ones can't be normalized.
  const float kLongest = 1.0e18f;
  CVector3f red = Clamp(CVector3f(x.GetX(), y.GetX(), z.GetX()), -kLongest, kLongest);
  CVector3f green = Clamp(CVector3f(x.GetY(), y.GetY(), z.GetY()), -kLongest, kLongest);
  CVector3f blue = Clamp(CVector3f(x.GetZ(), y.GetZ(), z.GetZ()), -kLongest, kLongest);
  const float redLength = red.NormalizeOrZeroWithMagnitude();
  const float greenLength = green.NormalizeOrZeroWithMagnitude();
  const float blueLength = blue.NormalizeOrZeroWithMagnitude();
  const CVector3f length(redLength, greenLength, blueLength);

  const CVector3f inverse(InverseOrZero(ambient.GetX()), InverseOrZero(ambient.GetY()),
                          InverseOrZero(ambient.GetZ()));
  const CVector3f ratio =
      Clamp(CVector3f::ByElementMultiply(length * 0.5f, inverse), 0.0f, 1.0f);
  const CVector3f twice = ratio * 2.0f;
  const CVector3f brightest = ambient + length;
  const CVector3f middle =
      (brightest +
       (CVector3f::ByElementMultiply(ambient, CVector3f::skOneVector - ratio) +
        CVector3f::ByElementMultiply(length, Clamp(twice, 0.0f, 1.0f) - CVector3f::skOneVector))) *
      0.5f;
  return SProbeNonlinear{middle, brightest - middle, twice + CVector3f::skOneVector, red, green,
                         blue};
}

CVector3f get_ambient_from_probe_nonlinear(const SProbeNonlinear& probe) { return probe.mAmbient; }

bool close_enough_nonlinear(const SProbeNonlinear& a, const SProbeNonlinear& b, float epsilon) {
  return close_enough(a.mAmbient, b.mAmbient, epsilon) &&
         close_enough(a.mRange, b.mRange, epsilon) &&
         close_enough(a.mExponent, b.mExponent, epsilon) &&
         close_enough(a.mRedDirection, b.mRedDirection, epsilon) &&
         close_enough(a.mGreenDirection, b.mGreenDirection, epsilon) &&
         close_enough(a.mBlueDirection, b.mBlueDirection, epsilon);
}

CVector3f evaluate_probe_nonlinear(const SProbeNonlinear& probe, const CVector3f& direction) {
  const CVector3f dots(CVector3f::Dot(probe.mRedDirection, direction),
                       CVector3f::Dot(probe.mGreenDirection, direction),
                       CVector3f::Dot(probe.mBlueDirection, direction));
  const CVector3f towards = Clamp(PackDirection(dots), 0.0f, 1.0f);
  const float red = powf(towards.GetX(), probe.mExponent.GetX());
  const float green = powf(towards.GetY(), probe.mExponent.GetY());
  const float blue = powf(towards.GetZ(), probe.mExponent.GetZ());
  const CVector3f scale = (probe.mExponent + CVector3f::skOneVector) * 0.5f;
  const CVector3f darkest = probe.mAmbient - probe.mRange;
  const CVector3f brightest = probe.mAmbient + probe.mRange;
  return darkest + CVector3f::ByElementMultiply(
                       CVector3f::ByElementMultiply(CVector3f(red, green, blue), scale),
                       brightest - darkest);
}

SProbeNonlinear lerp_probe_nonlinear(const SProbeNonlinear& a, const SProbeNonlinear& b, float t) {
  SProbeNonlinear out;
  out.mAmbient = Blend(a.mAmbient, b.mAmbient, t);
  out.mRange = Blend(a.mRange, b.mRange, t);
  out.mExponent = Blend(a.mExponent, b.mExponent, t);
  out.mRedDirection = Blend(a.mRedDirection, b.mRedDirection, t).AsNormalizedOrZero();
  out.mGreenDirection = Blend(a.mGreenDirection, b.mGreenDirection, t).AsNormalizedOrZero();
  out.mBlueDirection = Blend(a.mBlueDirection, b.mBlueDirection, t).AsNormalizedOrZero();
  return out;
}

bool ensure_numerically_valid(SProbeNonlinear& probe) {
  bool valid = MakeFinite(probe.mAmbient);
  valid &= MakeFinite(probe.mRange);
  valid &= MakeFinite(probe.mExponent);
  valid &= MakeFinite(probe.mRedDirection);
  valid &= MakeFinite(probe.mGreenDirection);
  valid &= MakeFinite(probe.mBlueDirection);
  return valid;
}

bool ensure_valid_for_probe_nonlinear_gpu(SProbeNonlinear& probe) { return true; }

SProbeNonlinearGPU build_probe_nonlinear_gpu(const SProbeNonlinear& probe) {
  SProbeNonlinearGPU out;
  out.mAmbient = WithW(probe.mAmbient, 0.0f);
  out.mRange = WithW(probe.mRange, 0.0f);
  out.mRed = WithW(probe.mRedDirection, probe.mExponent.GetX());
  out.mGreen = WithW(probe.mGreenDirection, probe.mExponent.GetY());
  out.mBlue = WithW(probe.mBlueDirection, probe.mExponent.GetZ());
  return out;
}

bool ensure_valid_for_probe_nonlinear_gpu_texture(SProbeNonlinear& probe) {
  const float range = NGraphicsFormatConversion::get_float16_max_range();
  if (IsBetween(probe.mAmbient, 0.0f, range) && IsBetween(probe.mRange, 0.0f, range) &&
      IsBetween(PackExponent(probe.mExponent), 0.0f, 1.0f) &&
      IsBetween(PackDirection(probe.mRedDirection), 0.0f, 1.0f) &&
      IsBetween(PackDirection(probe.mGreenDirection), 0.0f, 1.0f) &&
      IsBetween(PackDirection(probe.mBlueDirection), 0.0f, 1.0f)) {
    return true;
  }
  SProbeNonlinear clamped;
  clamped.mAmbient = Clamp(probe.mAmbient, 0.0f, range);
  clamped.mRange = Clamp(probe.mRange, 0.0f, range);
  clamped.mExponent = UnpackExponent(Clamp(PackExponent(probe.mExponent), 0.0f, 1.0f));
  clamped.mRedDirection = UnpackDirection(Clamp(PackDirection(probe.mRedDirection), 0.0f, 1.0f));
  clamped.mGreenDirection =
      UnpackDirection(Clamp(PackDirection(probe.mGreenDirection), 0.0f, 1.0f));
  clamped.mBlueDirection = UnpackDirection(Clamp(PackDirection(probe.mBlueDirection), 0.0f, 1.0f));
  probe = clamped;
  return false;
}

void write_probe_nonlinear_gpu_raw_texture_layer(void* out, const SProbeNonlinear& probe,
                                                 EProbeNonlinearGPUTextureLayer layer) {
  CVector4f& pixel = *static_cast< CVector4f* >(out);
  const CVector3f half(0.5f, 0.5f, 0.5f);
  switch (layer) {
  case kPNL_Ambient:
    pixel = WithW(probe.mAmbient, 0.0f);
    break;
  case kPNL_Range:
    pixel = WithW(probe.mRange, 0.0f);
    break;
  case kPNL_Exponent:
    pixel = WithW(probe.mExponent * 0.5f - half, 0.0f);
    break;
  case kPNL_RedDirection:
    pixel = WithW(probe.mRedDirection * 0.5f + half, 0.0f);
    break;
  case kPNL_GreenDirection:
    pixel = WithW(probe.mGreenDirection * 0.5f + half, 0.0f);
    break;
  case kPNL_BlueDirection:
    pixel = WithW(probe.mBlueDirection * 0.5f + half, 0.0f);
    break;
  }
}

CVector3f get_ambient_from_probe_nonlinear(const SProbeNonlinearGPU& probe) {
  return CVector3f(probe.mAmbient.GetX(), probe.mAmbient.GetY(), probe.mAmbient.GetZ());
}

void write_probe_sh9_to_stream(COutputStream& out, const CProbeSH9& probe) {
  probe[0].PutTo(out);
  probe[3].PutTo(out);
  probe[1].PutTo(out);
  probe[2].PutTo(out);
  probe[4].PutTo(out);
  probe[7].PutTo(out);
  probe[5].PutTo(out);
  probe[8].PutTo(out);
  probe[6].PutTo(out);
}

CProbeSH9 build_probe_sh9_from_stream(CInputStream& in) {
  const CVector3f ambient(in);
  const CVector3f x(in);
  const CVector3f y(in);
  const CVector3f z(in);
  const CVector3f xy(in);
  const CVector3f xz(in);
  const CVector3f yz(in);
  const CVector3f xxyy(in);
  const CVector3f zz(in);
  CProbeSH9 probe;
  probe[0] = ambient;
  probe[3] = x;
  probe[1] = y;
  probe[2] = z;
  probe[4] = xy;
  probe[7] = xz;
  probe[5] = yz;
  probe[8] = xxyy;
  probe[6] = zz;
  return probe;
}

CVector3f get_ambient_from_probe_sh9(const CProbeSH9& probe) { return probe[0]; }

CVector3f evaluate_probe_sh9(const CProbeSH9& probe, const CVector3f& direction) {
  return NotNegative(probe.Evaluate(direction));
}

CProbeSH9 lerp_probe_sh9(const CProbeSH9& a, const CProbeSH9& b, float t) {
  CProbeSH9 out;
  NSphericalHarmonics::lerp(a, b, t, out);
  return out;
}

bool ensure_numerically_valid(CProbeSH9& probe) {
  bool valid = true;
  for (int i = 0; i < 9; ++i) {
    valid &= MakeFinite(probe[i]);
  }
  return valid;
}

bool ensure_valid_for_probe_sh9_gpu(CProbeSH9& probe) { return true; }

SProbeSH9GPU build_probe_sh9_gpu(const CProbeSH9& probe) {
  const CVector3f& c = probe[0];
  const CVector3f& x = probe[3];
  const CVector3f& y = probe[1];
  const CVector3f& z = probe[2];
  const CVector3f& xy = probe[4];
  const CVector3f& xz = probe[7];
  const CVector3f& yz = probe[5];
  const CVector3f& zz = probe[6];
  SProbeSH9GPU out;
  out.mRed = CVector4f(x.GetX(), y.GetX(), z.GetX(), c.GetX());
  out.mGreen = CVector4f(x.GetY(), y.GetY(), z.GetY(), c.GetY());
  out.mBlue = CVector4f(x.GetZ(), y.GetZ(), z.GetZ(), c.GetZ());
  out.mQuadraticRed = CVector4f(xy.GetX(), xz.GetX(), yz.GetX(), zz.GetX());
  out.mQuadraticGreen = CVector4f(xy.GetY(), xz.GetY(), yz.GetY(), zz.GetY());
  out.mQuadraticBlue = CVector4f(xy.GetZ(), xz.GetZ(), yz.GetZ(), zz.GetZ());
  out.mLast = WithW(probe[8], 0.0f);
  return out;
}

bool ensure_valid_for_probe_sh9_gpu_texture(CProbeSH9& probe) {
  const float range = NGraphicsFormatConversion::get_float16_max_range();
  if (IsWithin(probe[0], range) && IsWithin(probe[3], range) && IsWithin(probe[1], range) &&
      IsWithin(probe[2], range) && IsWithin(probe[4], range) && IsWithin(probe[7], range) &&
      IsWithin(probe[5], range) && IsWithin(probe[8], range) && IsWithin(probe[6], range)) {
    return true;
  }
  CProbeSH9 clamped;
  for (int i = 0; i < 6; ++i) {
    clamped[i] = Clamp(probe[i], -range, range);
  }
  clamped[7] = Clamp(probe[7], -range, range);
  // A mistake of the game's: these two change places.
  clamped[8] = Clamp(probe[6], -range, range);
  clamped[6] = Clamp(probe[8], -range, range);
  probe = clamped;
  return false;
}

void write_probe_sh9_gpu_raw_texture_layer(void* out, const CProbeSH9& probe,
                                           EProbeSH9GPUTextureLayer layer) {
  switch (layer) {
  case kPSH9_Ambient:
    WriteHalf(out, probe[0]);
    break;
  case kPSH9_LinearRed:
    WriteHalf(out, probe[3].GetX(), probe[1].GetX(), probe[2].GetX(), probe[8].GetX());
    break;
  case kPSH9_LinearGreen:
    WriteHalf(out, probe[3].GetY(), probe[1].GetY(), probe[2].GetY(), probe[8].GetY());
    break;
  case kPSH9_LinearBlue:
    WriteHalf(out, probe[3].GetZ(), probe[1].GetZ(), probe[2].GetZ(), probe[8].GetZ());
    break;
  case kPSH9_QuadraticRed:
    WriteHalf(out, probe[4].GetX(), probe[7].GetX(), probe[5].GetX(), probe[6].GetX());
    break;
  case kPSH9_QuadraticGreen:
    WriteHalf(out, probe[4].GetY(), probe[7].GetY(), probe[5].GetY(), probe[6].GetY());
    break;
  case kPSH9_QuadraticBlue:
    WriteHalf(out, probe[4].GetZ(), probe[7].GetZ(), probe[5].GetZ(), probe[6].GetZ());
    break;
  }
}

CVector3f get_ambient_from_probe_sh9(const SProbeSH9GPU& probe) {
  return CVector3f(probe.mRed.GetW(), probe.mGreen.GetW(), probe.mBlue.GetW());
}

void add_probe_mode_shader_defines(CShaderDefines& defines) {
  defines.AddDefine(CStringExtras::SPrintf("LIGHT_PROBE_MODE_SH4 %i", kPM_SH4));
  defines.AddDefine(CStringExtras::SPrintf("LIGHT_PROBE_MODE_NONLINEAR %i", kPM_Nonlinear));
  defines.AddDefine(CStringExtras::SPrintf("LIGHT_PROBE_MODE_SH9 %i", kPM_SH9));
  defines.AddDefine(CStringExtras::SPrintf("LIGHT_PROBE_MODE %i", kPM_Nonlinear));
}

SProbeNonlinear build_probe_from_accumulator(const CProbeSH4& accumulator) {
  return build_probe_nonlinear_from_probe_sh4(accumulator);
}

CVector3f get_ambient_from_probe(const SProbeNonlinear& probe) {
  return get_ambient_from_probe_nonlinear(probe);
}

CVector3f get_ambient_from_probe(const SProbeNonlinearGPU& probe) {
  return get_ambient_from_probe_nonlinear(probe);
}

void scale_probe_intensity(SProbeNonlinear& probe, float scale) {
  probe.mAmbient *= scale;
  probe.mRange *= scale;
}

void probe_accumulate_radiance(CProbeSH4& accumulator, const CVector3f& direction,
                               const CVector3f& radiance) {
  accumulator.Project(direction, radiance);
}

CVector3f evaluate_probe(const SProbeNonlinear& probe, const CVector3f& direction) {
  return evaluate_probe_nonlinear(probe, direction);
}

CMatrix3f build_world_to_view_probe_rotation(const CTransform4f& view) {
  return view.AsOrthonormalized().BuildMatrix3f();
}

void rotate_probe(SProbeNonlinear& probe, const CMatrix3f& rotation) {
  probe.mRedDirection = rotation * probe.mRedDirection;
  probe.mGreenDirection = rotation * probe.mGreenDirection;
  probe.mBlueDirection = rotation * probe.mBlueDirection;
}

SProbeNonlinear lerp_probe(const SProbeNonlinear& a, const SProbeNonlinear& b, float t) {
  return lerp_probe_nonlinear(a, b, t);
}

SProbeNonlinearGPU build_probe_gpu(const SProbeNonlinear& probe) {
  return build_probe_nonlinear_gpu(probe);
}

void write_probe_gpu_raw_texture_layer(void* out, const SProbeNonlinear& probe,
                                       EProbeNonlinearGPUTextureLayer layer) {
  write_probe_nonlinear_gpu_raw_texture_layer(out, probe, layer);
}

} // namespace NLightProbe

bool close_enough(const NLightProbe::SProbeNonlinear& a, const NLightProbe::SProbeNonlinear& b,
                  float epsilon) {
  return NLightProbe::close_enough_nonlinear(a, b, epsilon);
}
