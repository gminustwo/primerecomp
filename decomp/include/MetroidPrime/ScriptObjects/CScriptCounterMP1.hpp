#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Counts up and down, and tells others when it is at an end.
class CScriptCounterMP1 : public CEntityMP1 {
public:
  CScriptCounterMP1(const CEntityInfoMP1& info, int initial, int max, bool autoReset);
  ~CScriptCounterMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  int mInitial;
  int mCurrent;
  int mMax;
  bool mAutoReset;
};
CHECK_SIZEOF(CScriptCounterMP1, 0x30);
