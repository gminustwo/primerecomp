#include "MetroidPrime/CRuleSetEvaluator.hpp"

#include "MetroidPrime/CRuleSet.hpp"
#include "rstl/algorithm.hpp"

CRuleSetEvaluator::CRuleSetEvaluator() : mRunAction(), mPassedRule(-1) {}

CRuleSetEvaluator::~CRuleSetEvaluator() {}

void CRuleSetEvaluator::ConnectRunAction(const TRunActionCallback& callback) { mRunAction = callback; }

void CRuleSetEvaluator::Evaluate(const CRuleSet& rules, const rstl::vector< SConditionValuePair >& conditions,
                                 const NDamageUtil::SDamageParameters& parameters) {
  if (mRunAction) {
    EvaluateRuleSet(rules, conditions, parameters);
  }
}

void CRuleSetEvaluator::EvaluateRuleSet(const CRuleSet& rules, const rstl::vector< SConditionValuePair >& conditions,
                                        const NDamageUtil::SDamageParameters& parameters) {
  mPassedRule = -1;
  for (int i = 0; i < rules.GetRules().size(); ++i) {
    const CRuleSetRule& rule = rules.GetRules()[i];
    int passed = 0;
    while (passed < rule.mConditions.size() && CheckCondition(rule.mConditions[passed], conditions)) {
      ++passed;
    }
    if (rule.mConditions.size() > 0 && passed == rule.mConditions.size()) {
      bool goOn = true;
      for (int j = 0; j < rule.mActions.size(); ++j) {
        goOn &= mRunAction(rule.mActions[j]) == kAR_Unknown;
      }
      if (!goOn) {
        mPassedRule = i;
        return;
      }
    }
  }
}

bool CRuleSetEvaluator::CheckCondition(const CRuleCondition& condition,
                                       const rstl::vector< SConditionValuePair >& conditions) {
  const rstl::vector< SConditionValuePair >::const_iterator found =
      rstl::binary_find(conditions.begin(), conditions.end(), condition.GetName(), SNameLess());
  if (found == conditions.end()) {
    return false;
  }
  const CRuleValue value = found->mValue;
  const CRuleValue& other = condition.GetValue();
  if (value.GetType() != other.GetType()) {
    return condition.GetComparison() == CRuleCondition::kC_NotEqual;
  }
  switch (value.GetType()) {
  case CRuleValue::kT_Bool:
    switch (condition.GetComparison()) {
    case CRuleCondition::kC_Equal:
      return value.GetBool();
    case CRuleCondition::kC_NotEqual:
      return !value.GetBool();
    default:
      return false;
    }
  case CRuleValue::kT_Float:
    switch (condition.GetComparison()) {
    case CRuleCondition::kC_Less:
      return value.GetFloat() < other.GetFloat();
    case CRuleCondition::kC_LessEqual:
      return value.GetFloat() <= other.GetFloat();
    case CRuleCondition::kC_Equal:
      return value.GetFloat() == other.GetFloat();
    case CRuleCondition::kC_GreaterEqual:
      return value.GetFloat() >= other.GetFloat();
    case CRuleCondition::kC_Greater:
      return value.GetFloat() > other.GetFloat();
    case CRuleCondition::kC_NotEqual:
      return value.GetFloat() != other.GetFloat();
    default:
      return false;
    }
  case CRuleValue::kT_Int:
    switch (condition.GetComparison()) {
    case CRuleCondition::kC_Less:
      return value.GetInt() < other.GetInt();
    case CRuleCondition::kC_LessEqual:
      return value.GetInt() <= other.GetInt();
    case CRuleCondition::kC_Equal:
      return value.GetInt() == other.GetInt();
    case CRuleCondition::kC_GreaterEqual:
      return value.GetInt() >= other.GetInt();
    case CRuleCondition::kC_Greater:
      return value.GetInt() > other.GetInt();
    case CRuleCondition::kC_NotEqual:
      return value.GetInt() != other.GetInt();
    default:
      return false;
    }
  case CRuleValue::kT_FourCC:
    switch (condition.GetComparison()) {
    case CRuleCondition::kC_Equal:
      return value.GetFourCC() == other.GetFourCC();
    case CRuleCondition::kC_NotEqual:
      return value.GetFourCC() != other.GetFourCC();
    default:
      return false;
    }
  default:
    return false;
  }
}
