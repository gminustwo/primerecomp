#pragma once

#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/CRuleSetEvaluator.hpp"
#include "types.h"

// Which actions the rule that held has run, by name. Which of the functions its base has is a guess.
class CCreatureRulesActions {
public:
  CCreatureRulesActions();
  virtual ~CCreatureRulesActions();
  virtual void Initialize();
  virtual void Clear();
  virtual CRuleSetEvaluator::EActionResult UpdateActionIfPresent(const CRuleAction& action);
  virtual TContactTypes GetOtherContactType() const;
  virtual TContactTypes GetSelfContactType() const;
  virtual bool HasNoneResult() const;
  virtual bool HasTriggerBreakpoint() const;
  virtual bool HasPauseGame() const;
  virtual int GetScriptEventOffset() const;

private:
  void InitializeActionResultMap();

  rstl::vector< CRuleSetEvaluator::SActionResultPair > mActions;
  bool mHasNone;
  bool mHasTriggerBreakpoint;
  bool mHasPauseGame;
  int mScriptEventOffset; // -1 is none
};
CHECK_SIZEOF(CCreatureRulesActions, 0x20);
