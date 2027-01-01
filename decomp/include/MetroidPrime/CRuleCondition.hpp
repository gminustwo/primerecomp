#pragma once

#include "MetroidPrime/CRuleValue.hpp"
#include "types.h"

class CInputStream;

// A question a rule asks: how a named value compares with one of its own.
class CRuleCondition {
public:
  // The names of the values are guesses.
  enum EComparison : int { kC_Less, kC_LessEqual, kC_Equal, kC_GreaterEqual, kC_Greater, kC_NotEqual };

  CRuleCondition(CInputStream& in);

  // The game inlines these; the names are guesses.
  inline uint GetName() const { return mName; }
  inline EComparison GetComparison() const { return mComparison; }
  inline const CRuleValue& GetValue() const { return mValue; }

private:
  uint mName;
  EComparison mComparison;
  CRuleValue mValue;
};
CHECK_SIZEOF(CRuleCondition, 0x10);
