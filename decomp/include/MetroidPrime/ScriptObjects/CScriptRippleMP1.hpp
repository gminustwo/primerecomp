#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Makes a ripple in the water it is connected to.
class CScriptRippleMP1 : public CEntityMP1 {
public:
  CScriptRippleMP1(const CEntityInfoMP1& info, const CVector3f& position, float magnitude);
  ~CScriptRippleMP1() override = default;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  float mMagnitude;
  CVector3f mCenter;
};
CHECK_SIZEOF(CScriptRippleMP1, 0x30);
