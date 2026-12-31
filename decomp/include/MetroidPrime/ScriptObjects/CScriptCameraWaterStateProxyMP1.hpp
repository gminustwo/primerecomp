#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// Tells its connections when the camera goes into water and comes out of it.
class CScriptCameraWaterStateProxyMP1 : public CEntityMP1 {
public:
  CScriptCameraWaterStateProxyMP1(const CEntityInfoMP1& info);
  ~CScriptCameraWaterStateProxyMP1() override;

  void EnteredWater(CStateManager& mgr);
  void ExitedWater(CStateManager& mgr);
};
CHECK_SIZEOF(CScriptCameraWaterStateProxyMP1, 0x20);
