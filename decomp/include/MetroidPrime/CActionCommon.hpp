#pragma once

#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityGOC;
class CStateManager;
class CUseConditionTarget;
class IConditionEvaluator;
class ICreatureAction;
class ICreatureCondition;
struct SLdrCommonActionData;

// What nearly every action has: when it may be selected, used and canceled, and how long ago it was.
class CActionCommon {
public:
  explicit CActionCommon(const SLdrCommonActionData& data);
  virtual ~CActionCommon();

  bool CanSelectAction(const CStateManager& mgr, const ICreatureAction& action, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const;
  bool CanUseAction(const CStateManager& mgr, const ICreatureAction& action, const IConditionEvaluator& evaluator,
                    const CUseConditionTarget& target) const;
  bool CanCancelAction(const CStateManager& mgr, const ICreatureAction& action, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const;
  void Initialize(CStateManager& mgr, CEntityGOC& entity);
  void Reset();
  void Update(float dt);
  void OnAttemptedAction(const CStateManager& mgr);
  void OnStartedAction(const CStateManager& mgr);
  void OnEndedUsedAction(const CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline const SLdrCommonActionData& GetData() const { return *mData; }
  inline float GetTimeSinceAttempted() const { return mTimeSinceAttempted; }
  inline float GetTimeSinceStarted() const { return mTimeSinceStarted; }
  inline float GetTimeSinceEndedUsed() const { return mTimeSinceEndedUsed; }
  inline bool IsEnabled() const { return mEnabled; }
  inline void SetEnabled(bool enabled) { mEnabled = enabled; }

private:
  typedef rstl::vector< rstl::auto_ptr< ICreatureCondition > > TConditions;

  bool IsAvailable() const;

  const SLdrCommonActionData* mData;
  TConditions mSelectConditions;
  TConditions mUseConditions;
  TConditions mCancelConditions;
  float mTimeSinceAttempted;
  float mTimeSinceStarted;
  float mTimeSinceEndedUsed;
  int mUses;
  bool mEnabled;
};
CHECK_SIZEOF(CActionCommon, 0x58);
