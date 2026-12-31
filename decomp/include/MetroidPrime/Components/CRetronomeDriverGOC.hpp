#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CRetronomeDriverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRetronomeDriverGOC);

  CRetronomeDriverGOC(SGOComponentInfo& info);
  ~CRetronomeDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceSync(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Pulse(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void SendPulseConditionAndTeleportObjects(CStateManager& mgr);

  void ApplyPulseAction(CStateManager& mgr);

  void SchedulePulseAction(CStateManager& mgr);

  void DoThinkLogic(CStateManager& mgr, float dt);

  void InactiveThink(CStateManager& mgr, float dt);

  void UpdateTimeSinceLastPulseCondition(float dt);

  void UpdateScheduledPulseAction(CStateManager& mgr, float dt);

  bool UpdatePulseCondition(int pulse);

  void SendPulseCondition(CStateManager& mgr, int index);

  void TeleportLinkedObjects(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  int mPulse;
  int mCondition; // which of the pulses that matter came last
  float mTimeSinceCondition;
  float mDelayLeft;
  bool mSendOnceLayerIsActive;
  bool mSkipPulse;
};
CHECK_SIZEOF(CRetronomeDriverGOC, 0xc0);
