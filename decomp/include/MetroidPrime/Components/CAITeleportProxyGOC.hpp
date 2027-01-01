#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAITeleportProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAITeleportProxyGOC);

  CAITeleportProxyGOC(SGOComponentInfo& info);
  ~CAITeleportProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyTransformChanged(const CTransform4f& xf);

private:
  TUniqueId mLinkedId; // the name is a guess
};
CHECK_SIZEOF(CAITeleportProxyGOC, 0x80);
