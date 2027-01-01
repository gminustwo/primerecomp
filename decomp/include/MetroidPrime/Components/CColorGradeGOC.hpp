#pragma once

#include "Kyoto/Graphics/CColorGradeContextSceneNodeProxy.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColorGradeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CColorGradeGOC);

  CColorGradeGOC(SGOComponentInfo& info);
  ~CColorGradeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void RebuildColorGradeProxy(CStateManager& mgr);
  CColorGradeContextSceneNodeProxy* ColorGradeProxy();
  const CColorGradeContextSceneNodeProxy* GetColorGradeProxy() const;

private:
  rstl::single_ptr< CColorGradeContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mProxy;
};
CHECK_SIZEOF(CColorGradeGOC, 0x80);
