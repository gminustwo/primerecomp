#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CCameraProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraProxyGOC);

  CCameraProxyGOC(SGOComponentInfo& info);
  ~CCameraProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  const CEntityGOC* GetUnderlyingEntityGOC(const CStateManager& mgr) const;
};
CHECK_SIZEOF(CCameraProxyGOC, 0x40);
