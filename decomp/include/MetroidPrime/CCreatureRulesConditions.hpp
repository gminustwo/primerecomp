#pragma once

#include "MetroidPrime/CRuleSetEvaluator.hpp"
#include "types.h"

struct SLdrCreatureRuleSetData;

// What the rules can ask for, by name. Which of these the base has is a guess.
class IRulesConditions {
public:
  virtual ~IRulesConditions() {}
  virtual int GetType() const = 0;
  virtual void Initialize(const SLdrCreatureRuleSetData* data) = 0;
  virtual void Initialize(const SLdrCreatureRuleSetData& data) = 0;
  virtual void ClearConditions() = 0;
  virtual void SetCondition(uint name, const CRuleValue& value) = 0;
  virtual bool GetCondition(uint name, CRuleValue& out) const = 0;
  virtual const rstl::vector< CRuleSetEvaluator::SConditionValuePair >& GetConditionValueMap() const = 0;
};

class CCreatureRulesConditions : public IRulesConditions {
public:
  CCreatureRulesConditions();
  ~CCreatureRulesConditions() override;
  int GetType() const override;
  void Initialize(const SLdrCreatureRuleSetData* data) override;
  void Initialize(const SLdrCreatureRuleSetData& data) override;
  void ClearConditions() override;
  void SetCondition(uint name, const CRuleValue& value) override;
  bool GetCondition(uint name, CRuleValue& out) const override;
  const rstl::vector< CRuleSetEvaluator::SConditionValuePair >& GetConditionValueMap() const override;

private:
  void InitializeConditionValueMap(const SLdrCreatureRuleSetData& data);

  rstl::vector< CRuleSetEvaluator::SConditionValuePair > mConditions;
};
CHECK_SIZEOF(CCreatureRulesConditions, 0x18);
