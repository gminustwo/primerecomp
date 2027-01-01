#pragma once

#include "types.h"

class CAnimDataMP1;
class CEntityMP1;
class CStateManager;

// The arm cannon while the player looks around: a start, a loop and an end.
class CGSFreeLookMP1 {
public:
  CGSFreeLookMP1();
  bool Update(CAnimDataMP1& anim, float dt, CStateManager& mgr, CEntityMP1& entity);
  int SetAnim(CAnimDataMP1& anim, int gunId, int setId, int loopState, CStateManager& mgr, CEntityMP1& entity,
              float delay);

  inline int GetLoopState() const { return mLoopState; }
  inline void SetLoopState(int state) { mLoopState = state; }
  inline int GetGunId() const { return mGunId; }
  inline int GetSetId() const { return mSetId; }
  inline void SetIdle(bool idle) { mIdle = idle; }

private:
  float mDelay;
  int mCueAnimId; // played after the delay
  int mLoopState;
  int mGunId;
  int mSetId;
  bool mIdle : 1;
};
CHECK_SIZEOF(CGSFreeLookMP1, 0x18);
