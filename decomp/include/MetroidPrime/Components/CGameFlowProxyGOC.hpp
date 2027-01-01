#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// // Tells what the game does as a whole: a level begins, the player dies...
class CGameFlowProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGameFlowProxyGOC);

  CGameFlowProxyGOC(SGOComponentInfo& info);
  ~CGameFlowProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void GameFlowEventCallback(CStateManager& mgr, NGameFlow::EGameFlowEvents event);

private:
  rstl::single_ptr< ISlot > mGameFlowSlot;
};
CHECK_SIZEOF(CGameFlowProxyGOC, 0x80);
