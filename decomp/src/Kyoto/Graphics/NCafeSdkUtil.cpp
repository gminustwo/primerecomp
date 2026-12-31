#include "Kyoto/Graphics/NCafeSdkUtil.hpp"

namespace NCafeSdkUtil {

static inline uint Bits(float value) { return __builtin_bit_cast(uint, value); }

bool float_within_max_range(float value, const NBitFloatDesc* desc) {
  return (Bits(value) & 0x7fffffff) <= desc->mMax;
}

uint float32_to_floatN(float value, const NBitFloatDesc* desc) {
  const uint bits = Bits(value);
  uint sign = bits & 0x80000000;
  if (desc->mHasSign != 0) {
    sign >>= (desc->mMantissaBits + desc->mExponentBits + 1) & 31;
  } else if (sign != 0) {
    return 0;
  }
  const uint magnitude = bits & 0x7fffffff;
  if (magnitude > desc->mMax) {
    return desc->mAlwaysSet | sign | (((1u << (desc->mExponentBits & 31)) - 2) << (desc->mMantissaBits & 31));
  }
  uint packed;
  if (magnitude < desc->mMinNormal) {
    const int shift = int(desc->mMinExponent - (magnitude >> 23) + 127);
    packed = shift < 24 ? ((bits & 0x7fffff) | 0x800000) >> (shift & 31) : 0;
    packed >>= desc->mDroppedBits & 31;
  } else {
    packed = (desc->mExponentOffset + magnitude) >> (desc->mDroppedBits & 31);
  }
  return packed | sign;
}

} // namespace NCafeSdkUtil
