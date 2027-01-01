#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CHUDBillboardFreezeEffectTestMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHUDBillboardFreezeEffectTestMP1GOC);

  CHUDBillboardFreezeEffectTestMP1GOC(SGOComponentInfo& info);
  ~CHUDBillboardFreezeEffectTestMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CHUDBillboardFreezeEffectTestMP1GOC, 0x40);
