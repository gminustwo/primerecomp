#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CContactResult.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;

// Collects what the rules make of all contacts of a frame, and then has it done.
class CContactResultsManager {
public:
  // What two that touch do to each other. The names of the fields are guesses.
  struct SRuleResults {
    inline SRuleResults() // nothing
    : mFirst(CContactResult::None())
    , mSecond(CContactResult::None())
    , mFirstId(kInvalidUniqueId)
    , mSecondId(kInvalidUniqueId)
    , mRuleSet(CObjectId::Invalid())
    , mRuleIndex(-1) {}
    SRuleResults(const CContactResult& first, TUniqueId firstId, const CContactResult& second, TUniqueId secondId,
                 const CObjectId& ruleSet, int priority);
    SRuleResults(const SRuleResults& other);
    SRuleResults(SRuleResults&& other);
    SRuleResults& operator=(const SRuleResults& other) = default;

    CContactResult mFirst;
    CContactResult mSecond;
    TUniqueId mFirstId;
    TUniqueId mSecondId;
    CObjectId mRuleSet; // guess
    int mRuleIndex;     // the lower the more important; -1 for none
  };
  CHECK_SIZEOF(SRuleResults, 0x320);
  typedef TFunctorR< void, CStateManager&, const SRuleResults& > TResultCallback;

  CContactResultsManager(uint capacity);

  void Add(CStateManager& mgr, const SRuleResults& results);
  bool PrioritizeResults(const SRuleResults& results); // whether there was one for the same contact already
  void ExecuteResults(CStateManager& mgr, TResultCallback callback);
  void Reset();

private:
  rstl::vector< SRuleResults > mResults;
};
CHECK_SIZEOF(CContactResultsManager, 0x10);
