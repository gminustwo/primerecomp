#pragma once

#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Hurts the player for a while, wherever they go.
class CSustainedPlayerDamageMP1 : public CEntityMP1 {
public:
  CSustainedPlayerDamageMP1(const CEntityInfoMP1& info, const CDamageInfoMP1& damage, float duration);

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  void StopDamaging(CStateManager& mgr);

  CDamageInfoMP1 mDamage;
  float mDuration;
  float mTime;
  bool mDamaging : 1;

  friend struct SSustainedPlayerDamageMP1Layout;
};
struct SSustainedPlayerDamageMP1Layout {
  CHECK_OFFSETOF(CSustainedPlayerDamageMP1, mDamage, 0x1c);
  CHECK_OFFSETOF(CSustainedPlayerDamageMP1, mDuration, 0x4c);
};
CHECK_SIZEOF(CSustainedPlayerDamageMP1, 0x58);
