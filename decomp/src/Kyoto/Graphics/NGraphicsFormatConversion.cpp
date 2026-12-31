#include "Kyoto/Graphics/NGraphicsFormatConversion.hpp"

#include "Kyoto/Math/CVector3f.hpp"

extern "C" float ldexpf(float, int);

namespace NGraphicsFormatConversion {

namespace {

const uint kInfinity32 = 0x7f800000;
const uint kInfinity16 = 0x7c00;
const uint kLargest16 = 0x477fe000; // as 32 bits: 65504
const uint kLargest11 = 0x477e0000; // 65024
const uint kLargest10 = 0x477c0000; // 64512

inline uint Bits(float v) { return __builtin_bit_cast(uint, v); }
inline float FromBits(uint v) { return __builtin_bit_cast(float, v); }

// Bits of a positive number with 5 of the exponent and what is left of the mantissa.
inline uint PackSmall(float value, uint dropped) {
  const uint bits = Bits(value) & 0x7fffffff;
  const uint exponent = bits >> 23;
  uint packed;
  if (exponent < 113) {
    const uint shift = 113 - exponent;
    packed = shift < 24 ? ((bits & 0x7fffff) | 0x800000) >> shift : 0;
  } else {
    packed = bits + 0xc8000000;
  }
  return packed >> dropped;
}

inline uint ToFloat11(float value) {
  if (Bits(value) >> 31) {
    return 0;
  }
  return (Bits(value) & 0x7fffffff) > kLargest11 ? 0x7bf : PackSmall(value, 17);
}

inline uint ToFloat10(float value) {
  if (Bits(value) >> 31) {
    return 0;
  }
  return (Bits(value) & 0x7fffffff) > kLargest10 ? 0x3df : PackSmall(value, 18);
}

// Numbers too small for the format become 0.
inline uint ToFloat16(float value) {
  const uint bits = Bits(value);
  const uint exponent = (bits >> 23) & 0xff;
  if (exponent == 0xff) {
    return kInfinity16;
  }
  if (exponent < 113) {
    return 0;
  }
  return (bits >> 31) << 15 | (((exponent - 112) << 10) & kInfinity16) | ((bits >> 13) & 0x3ff);
}

inline float FromFloat16(uint value) {
  const uint exponent = (value >> 10) & 0x1f;
  if (exponent == 0x1f) {
    return kInfinity32; // the number itself, not infinity: a mistake of the game's
  }
  return FromBits((value & 0x8000) << 16 | (value & 0x3ff) << 13 |
                  (exponent == 0 ? 0 : (exponent + 112) << 23));
}

inline bool FromSmall(uint value, uint mantissaBits, float& out) {
  const uint exponent = (value >> mantissaBits) & 0x1f;
  const uint mantissa = value & ((1 << mantissaBits) - 1);
  const float step = 1.0f / float(1 << mantissaBits);
  if (exponent == 0x1f) {
    return false;
  }
  if (exponent == 0) {
    out = float(mantissa) * 6.1035156e-5f * step;
  } else {
    const float scale = ldexpf(1.0f, int(exponent) - 15);
    out = (float(mantissa) * step + 1.0f) * scale;
  }
  return true;
}

} // namespace

uchar convert_float32_to_r8_unorm(float value) { return uint(value * 255.0f + 0.5f); }

ushort convert_float32_to_r16_unorm(float value) { return uint(value * 65535.0f + 0.5f); }

float convert_r8_unorm_to_float32(uchar value) { return value / 255.0f; }

float get_float16_max_range() { return FromBits(kLargest16); }
float get_float11_max_range() { return FromBits(kLargest11); }
float get_float10_max_range() { return FromBits(kLargest10); }

uint convert_float32_to_float16(float value) { return ToFloat16(value); }
uint convert_float32_to_float11(float value) { return ToFloat11(value); }
uint convert_float32_to_float10(float value) { return ToFloat10(value); }

rstl::optional_object< ushort > try_convert_float32_to_float16(float value) {
  if ((Bits(value) & 0x7fffffff) > kLargest16) {
    return rstl::optional_object< ushort >();
  }
  return ushort(ToFloat16(value));
}

rstl::optional_object< ushort > try_convert_float32_to_float11(float value) {
  if ((Bits(value) & 0x7fffffff) > kLargest11) {
    return rstl::optional_object< ushort >();
  }
  return ushort(ToFloat11(value));
}

rstl::optional_object< ushort > try_convert_float32_to_float10(float value) {
  if ((Bits(value) & 0x7fffffff) > kLargest10) {
    return rstl::optional_object< ushort >();
  }
  return ushort(ToFloat10(value));
}

rstl::optional_object< float > try_convert_float10_to_float32(uint value) {
  float out;
  if (!FromSmall(value, 5, out)) {
    return rstl::optional_object< float >();
  }
  return out;
}

rstl::optional_object< float > try_convert_float11_to_float32(uint value) {
  float out;
  if (!FromSmall(value, 6, out)) {
    return rstl::optional_object< float >();
  }
  return out;
}

rstl::optional_object< float > try_convert_float16_to_float32(uint value) {
  if ((~value & kInfinity16) == 0) {
    return rstl::optional_object< float >();
  }
  return FromFloat16(value);
}

float convert_float16_to_float32(uint value) { return FromFloat16(value); }

// Those with nothing to return give what happens to be there.
float convert_float10_to_float32(uint value) {
  float out;
  FromSmall(value, 5, out);
  return out;
}

float convert_float11_to_float32(uint value) {
  float out;
  FromSmall(value, 6, out);
  return out;
}

rstl::optional_object< CVector3f, false > try_convert_float11_11_10_to_vector3f(uint value) {
  float x;
  float y;
  float z;
  const bool validX = FromSmall(value, 6, x);
  const bool validY = FromSmall(value >> 11, 6, y);
  const bool validZ = FromSmall(value >> 22, 5, z);
  if (validX && validY && validZ) {
    return CVector3f(x, y, z);
  }
  return rstl::optional_object< CVector3f, false >();
}

CVector3f convert_float11_11_10_to_vector3f(uint value) {
  float x;
  float y;
  float z;
  FromSmall(value, 6, x);
  FromSmall(value >> 11, 6, y);
  FromSmall(value >> 22, 5, z);
  return CVector3f(x, y, z);
}

uint convert_vector3f_to_float11_11_10(const CVector3f& value) {
  return ToFloat11(value.GetX()) | ToFloat11(value.GetY()) << 11 | ToFloat10(value.GetZ()) << 22;
}

float get_maximum_float16_quantization_error_from_float32(float value) {
  const uint packed = ToFloat16(value);
  return __builtin_fabsf(FromFloat16(packed) - FromFloat16(packed + 1));
}

} // namespace NGraphicsFormatConversion
