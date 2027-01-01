#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "types.h"

// Blurs the picture while it is incremented. The names are the GameCube game's.
class CScriptCameraBlurKeyframeMP1 : public CEntityMP1 {
public:
  CScriptCameraBlurKeyframeMP1(const CEntityInfoMP1& info, uint type, float amount, uint unknown, float timeIn,
                               float timeOut);
  ~CScriptCameraBlurKeyframeMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  NCameraFilterMP1::CCameraBlurPass::EBlurType mType;
  float mAmount;
  uint x24_;
  float mTimeIn;
  float mTimeOut;
  float mTimeToIn; // new: until the component's events; below zero for none
  float mTimeToOut;
};
CHECK_SIZEOF(CScriptCameraBlurKeyframeMP1, 0x38);
