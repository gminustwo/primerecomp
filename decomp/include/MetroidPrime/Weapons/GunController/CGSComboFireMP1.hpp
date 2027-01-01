#pragma once

#include "types.h"

class CAnimDataMP1;
class CEntityMP1;
class CStateManager;

// The arm cannon during a charge combo: a start, a loop and an end.
class CGSComboFireMP1 {
public:
  CGSComboFireMP1();
  bool Update(CAnimDataMP1& anim, float dt, CStateManager& mgr, CEntityMP1& entity);
  int SetAnim(CAnimDataMP1& anim, int gunId, int loopState, CStateManager& mgr, CEntityMP1& entity, float delay);

  inline int GetLoopState() const { return mLoopState; }
  inline void SetLoopState(int state) { mLoopState = state; }
  inline int GetGunId() const { return mGunId; }
  inline bool IsComboOver() const { return mOver; }
  inline void SetIdle(bool idle) { mIdle = idle; }

private:
  float mDelay;
  int mLoopState;
  int mCueAnimId; // played after the delay
  int mGunId;
  bool mOver : 1;
  bool mIdle : 1;
};
CHECK_SIZEOF(CGSComboFireMP1, 0x14);
