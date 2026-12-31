#pragma once

#include "types.h"

class CInputStream;

// A value of one of the character's animation parameters. The members' names are guesses.
class CFSMParameterEnum {
public:
  inline CFSMParameterEnum() : mParameter(uint(-1)), mValue(-1) {}
  CFSMParameterEnum(uint parameter, int value);
  explicit CFSMParameterEnum(CInputStream& in);

  inline uint GetParameter() const { return mParameter; }
  inline int GetValue() const { return mValue; }

private:
  uint mParameter;
  int mValue;
};
CHECK_SIZEOF(CFSMParameterEnum, 0x8);
