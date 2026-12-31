#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGuid;

class CEnvironmentVarListenerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEnvironmentVarListenerGOC);

  CEnvironmentVarListenerGOC(SGOComponentInfo& info);
  ~CEnvironmentVarListenerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void EnvironmentVarPingedCallback(CStateManager& mgr, const CGuid& id, const NScriptMsg::SOriginator& originator);

private:
  rstl::single_ptr< ISlot > mPingedSlot;
};
CHECK_SIZEOF(CEnvironmentVarListenerGOC, 0x80);
