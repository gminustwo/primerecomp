#pragma once

#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CStateManager;

// The old game's CHintOptions: which hints wait, and which one is on now.
class CRedundantHintManagerMP1 {
public:
  enum EHintState { kHS_Zero, kHS_Waiting, kHS_Displaying, kHS_Delayed };

  struct SHintState {
    SHintState();
    SHintState(EHintState state, float time);
    bool IsOnLastStringIndex() const;

    EHintState mState;
    float mTime;
    float mDismissedTime; // how long until it may be shown again
  };

  static const float kSecondsPerHintString;

  static uint ResType();
  static uint CurrentVersion();

  CRedundantHintManagerMP1();
  CRedundantHintManagerMP1(CInputStream& in);
  void PutTo(COutputStream& out) const;
  void InitializeHintStates();
  void Update(float dt, const CStateManager& mgr);

  void IncrementHint(const rstl::string& name);
  void DecrementHint(const rstl::string& name);
  void ActivateHint(const rstl::string& name);
  static int GetHintIndex(const rstl::string& name);

  const SHintState* GetHighestPriorityActiveHint() const;
  int GetHighestPriorityActiveHintIndex() const;
  void TimeOutHighestPriorityActiveHint();
  void EnsureDelayedHighestPriorityActiveHint();
  void DelayHighestPriorityActiveHint(float time);
  void TriggeredHighestPriorityActiveHint();

  inline const rstl::vector< SHintState >& GetHintStates() const { return mHintStates; }
  inline void SetOnHold(bool on) { mOnHold = on; } // the name is a guess

private:
  friend struct SRedundantHintManagerMP1Check;

  rstl::vector< SHintState > mHintStates;
  int mNextHintIdx; // the first one that is on
  bool mOnHold;     // the times stop before a hint comes on
};
CHECK_SIZEOF(CRedundantHintManagerMP1, 0x18);
