#pragma once

#include "types.h"

// Small floating point numbers, as the Wii U's tools made them.
namespace NCafeSdkUtil {

// The names of the fields are guesses.
struct NBitFloatDesc {
  uint x0_;
  uint mMantissaBits;
  uint mExponentBits;
  uint xc_;
  uint mHasSign;
  uint mAlwaysSet; // bits of every number that is too large
  uint x18_;
  uint x1c_;
  uint x20_;
  uint mMinExponent; // of 32 bit numbers: below it there are no normal ones
  uint mMax;         // as the bits of a 32 bit number, like the next two
  uint mMinNormal;
  uint mExponentOffset;
  uint mDroppedBits;
};

bool float_within_max_range(float value, const NBitFloatDesc* desc);
uint float32_to_floatN(float value, const NBitFloatDesc* desc);

} // namespace NCafeSdkUtil
