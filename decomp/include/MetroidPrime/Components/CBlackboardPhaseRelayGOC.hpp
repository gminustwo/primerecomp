#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CBlackboardPhaseRelayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBlackboardPhaseRelayGOC);

  CBlackboardPhaseRelayGOC(SGOComponentInfo& info);
  ~CBlackboardPhaseRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);

  void SetupPhaseRelay(CStateManager& mgr);
  void TryQueryAndSetValue(CStateManager& mgr);
  void TrySetValue(CStateManager& mgr, float value);

private:
  TFrameSignal::slot mBeforeThinkSlot;
  TUniqueId mPhaseRelay;
};
CHECK_SIZEOF(CBlackboardPhaseRelayGOC, 0xc0);
