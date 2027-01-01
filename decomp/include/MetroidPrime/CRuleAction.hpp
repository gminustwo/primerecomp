#pragma once

#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/CRuleValue.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// What a rule does when it holds. The names of the fields are guesses.
class CRuleAction {
public:
  CRuleAction(CInputStream& in);

  inline uint GetName() const { return __builtin_bswap32(mName.GetValue()); }
  inline const rstl::vector< CRuleValue >& GetParameters() const { return mParameters; }

private:
  CFourCC mName;
  rstl::vector< CRuleValue > mParameters;
};
CHECK_SIZEOF(CRuleAction, 0x18);
