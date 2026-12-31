#pragma once

#include "Kyoto/Graphics/CSSAOContextSceneNodeProxy.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CScreenSpaceAOGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScreenSpaceAOGOC);

  CScreenSpaceAOGOC(SGOComponentInfo& info);
  ~CScreenSpaceAOGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void RebuildContextNode(CStateManager& mgr);

private:
  rstl::single_ptr< CSSAOContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mContextNode;
};
CHECK_SIZEOF(CScreenSpaceAOGOC, 0x80);
