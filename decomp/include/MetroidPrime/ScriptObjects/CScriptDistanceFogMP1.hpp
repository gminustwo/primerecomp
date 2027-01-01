#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Changes how an area looks through the thermal and the X-ray visor. The GameCube game's fog is gone.
class CScriptDistanceFogMP1 : public CEntityMP1 {
public:
  CScriptDistanceFogMP1(const CEntityInfoMP1& info, float thermalTarget, float thermalSpeed, float xrayTarget,
                        float xraySpeed, bool isExplicit);
  ~CScriptDistanceFogMP1() override = default;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  float mThermalTarget;
  float mThermalSpeed;
  float mXrayTarget;
  float mXraySpeed;
  bool mExplicit; // not used
};
CHECK_SIZEOF(CScriptDistanceFogMP1, 0x30);
