#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnalogDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnalogDriverGOC);

  CAnalogDriverGOC(SGOComponentInfo& info);
  ~CAnalogDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_LockMaxRate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnlockMinRate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_LockMinRate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PulseBackward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnlockMaxRate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PulseForward(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableControllerInput(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableControllerInput(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void RebuildScriptDataCache(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  float mTime; // on the curve
  float mRate;
  float mIdleTime;
  float mIdleStart; // the rate, or the time if it goes back there
  float mForwardPulse; // what is left of it
  float mBackwardPulse;
  bool mMinRateLocked;
  bool mMaxRateLocked;
  rstl::vector< TUniqueId > mSplineMotions;
  rstl::vector< TUniqueId > mGridTargets;
  rstl::vector< TUniqueId > mPhaseTargets;
  bool mIgnoresController;
  char xd1_[0x2f]; // never used
};
CHECK_SIZEOF(CAnalogDriverGOC, 0x100);
