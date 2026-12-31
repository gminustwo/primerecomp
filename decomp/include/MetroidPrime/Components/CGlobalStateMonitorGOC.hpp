#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CGameArea;

class CGlobalStateMonitorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGlobalStateMonitorGOC);

  CGlobalStateMonitorGOC(SGOComponentInfo& info);
  ~CGlobalStateMonitorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void AreaStateChangedCallback(CStateManager& mgr, CGameArea& area, NGameArea::EAreaStateChange change);

  void CheckOneShotState(CStateManager& mgr);

  void CheckCanPauseState(CStateManager& mgr);

  void EnteredState(CStateManager& mgr);

  void ExitedState(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  bool mInState;
};
CHECK_SIZEOF(CGlobalStateMonitorGOC, 0xc0);
