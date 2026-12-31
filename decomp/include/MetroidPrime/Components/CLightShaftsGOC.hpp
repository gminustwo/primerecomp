#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrLightShafts;

// // Rays of light, in one place or wherever the camera goes.
class CLightShaftsGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLightShaftsGOC);

  CLightShaftsGOC(SGOComponentInfo& info);
  ~CLightShaftsGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void RebuildSceneNode(CStateManager& mgr, const SLdrLightShafts& from);

private:
  rstl::single_ptr< CSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
};
CHECK_SIZEOF(CLightShaftsGOC, 0x80);
