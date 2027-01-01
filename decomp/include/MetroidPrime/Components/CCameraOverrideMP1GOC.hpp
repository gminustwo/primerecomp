#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CCameraOverrideMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraOverrideMP1GOC);

  CCameraOverrideMP1GOC(SGOComponentInfo& info);
  ~CCameraOverrideMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  void Setup(CStateManager& mgr); // the game inlines it; the name is a guess
  void Cleanup(CStateManager& mgr);
};
CHECK_SIZEOF(CCameraOverrideMP1GOC, 0x40);
