#pragma once

#include "types.h"

class CInputStream;

// A condition's value, or what a rule compares it with. The names of the enum's values are guesses.
class CRuleValue {
public:
  enum EType : int { kT_Bool, kT_Float, kT_Int, kT_FourCC, kT_None };

  inline CRuleValue() : mType(kT_None) { mValue.mBool = false; }
  inline explicit CRuleValue(bool value) : mType(kT_Bool) { mValue.mInt = value; }
  inline explicit CRuleValue(int value) : mType(kT_Int) { mValue.mInt = value; }
  inline CRuleValue(EType type, uint value) : mType(type) { mValue.mFourCC = value; } // guess
  CRuleValue(EType type, CInputStream& in);

  inline EType GetType() const { return mType; } // the name is a guess
  bool GetBool() const;
  int GetInt() const;
  float GetFloat() const;
  uint GetFourCC() const;

private:
  EType mType;
  union UValue {
    bool mBool;
    int mInt;
    float mFloat;
    uint mFourCC;
  } mValue;
};
CHECK_SIZEOF(CRuleValue, 0x8);
