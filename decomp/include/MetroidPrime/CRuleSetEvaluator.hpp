#pragma once

#include "MetroidPrime/CRuleValue.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRuleAction;
class CRuleCondition;
class CRuleSet;
namespace NDamageUtil {
struct SDamageParameters;
}

// Finds the first rule of a set whose conditions hold, and has its actions run.
class CRuleSetEvaluator {
public:
  // What to do after an action. The names are guesses.
  enum EActionResult : int { kAR_Done, kAR_Unknown, kAR_Message, kAR_MessageA, kAR_MessageP };
  // Sorted by their names. The names of the fields are guesses.
  struct SConditionValuePair {
    uint mName;
    CRuleValue mValue;

    inline explicit SConditionValuePair(uint name) : mName(name) {}
    inline bool operator<(const SConditionValuePair& other) const { return mName < other.mName; }
  };
  struct SActionResultPair {
    uint mName;
    bool mRun;

    inline explicit SActionResultPair(uint name) : mName(name), mRun(false) {}
    inline bool operator<(const SActionResultPair& other) const { return mName < other.mName; }
  };
  // To look for a name in either.
  struct SNameLess {
    template < typename T >
    inline bool operator()(const T& a, uint b) const { return a.mName < b; }
    template < typename T >
    inline bool operator()(uint a, const T& b) const { return a < b.mName; }
  };
  typedef TFunctorR< const EActionResult, const CRuleAction& > TRunActionCallback;

  CRuleSetEvaluator();
  ~CRuleSetEvaluator();
  void ConnectRunAction(const TRunActionCallback& callback);
  void Evaluate(const CRuleSet& rules, const rstl::vector< SConditionValuePair >& conditions,
                const NDamageUtil::SDamageParameters& parameters);

  inline int GetPassedRule() const { return mPassedRule; } // the name is a guess

private:
  void EvaluateRuleSet(const CRuleSet& rules, const rstl::vector< SConditionValuePair >& conditions,
                       const NDamageUtil::SDamageParameters& parameters);
  bool CheckCondition(const CRuleCondition& condition, const rstl::vector< SConditionValuePair >& conditions);

  TRunActionCallback mRunAction;
  int mPassedRule; // -1 is none
};
CHECK_SIZEOF(CRuleSetEvaluator, 0x28);
