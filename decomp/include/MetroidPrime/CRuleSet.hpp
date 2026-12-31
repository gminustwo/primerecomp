#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CRuleAction.hpp"
#include "MetroidPrime/CRuleCondition.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// When all the conditions hold, the actions run. The names of the fields are guesses.
struct CRuleSetRule {
  CRuleSetRule(CInputStream& in);
  inline CRuleSetRule(CRuleSetRule&& other) = default;

  rstl::vector< CRuleCondition > mConditions;
  rstl::vector< CRuleAction > mActions;
};
CHECK_SIZEOF(CRuleSetRule, 0x20);

// The rules of a file, in the order they are tried.
class CRuleSet {
public:
  explicit CRuleSet(CInputStream& in);

  static uint ResType();

  inline const rstl::vector< CRuleSetRule >& GetRules() const { return mRules; } // the name is a guess
  inline const CObjectId& GetId() const { return x10_; } // this one too
  inline void SetId(const CObjectId& id) { x10_ = id; }

private:
  rstl::vector< CRuleSetRule > mRules;
  CObjectId x10_;
};
CHECK_SIZEOF(CRuleSet, 0x20);
