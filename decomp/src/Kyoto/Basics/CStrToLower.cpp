#include "Kyoto/Basics/CStrToLower.hpp"

const char* CStrToLower::Convert(char* buffer) {
  if (!HasCapitals()) {
    return mText;
  }
  uint i = 0;
  for (; i < mLength; ++i) {
    const char c = mText[i];
    // The flag for capitals is also what lies between a capital and its small letter.
    buffer[i] = c + (CCharExtras::skAppCharFlags[uchar(c)] & CCharExtras::kCF_UpperCase);
  }
  buffer[i] = 0;
  return buffer;
}
