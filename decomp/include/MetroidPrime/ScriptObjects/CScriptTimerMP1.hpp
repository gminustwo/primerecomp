#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Tells others when its time is up.
class CScriptTimerMP1 : public CEntityMP1 {
public:
  CScriptTimerMP1(const CEntityInfoMP1& info, float startTime, float maxRandomDelay, bool loop,
                  bool autoStart, bool keepRunning);
  ~CScriptTimerMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void Reset(CStateManager& mgr);
  void ApplyTime(float dt, CStateManager& mgr);

  inline bool IsTiming() const { return mIsTiming; }

private:
  inline void StartTiming(const CStateManager& mgr); // the name is a guess

  int mStartFrame; // no time passes in the frame it was started in
  float mTime;
  float mStartTime;
  float mMaxRandomDelay;
  bool mLoop;
  bool mAutoStart;
  bool mKeepRunning; // new; the name is a guess: starts over whatever the two above say
  bool mIsTiming;

  friend struct SScriptTimerMP1Layout;
};
CHECK_SIZEOF(CScriptTimerMP1, 0x30);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptTimerMP1Layout {
  CHECK_OFFSETOF(CScriptTimerMP1, mStartFrame, 0x1c);
  CHECK_OFFSETOF(CScriptTimerMP1, mLoop, 0x2c);
};
#pragma clang diagnostic pop
