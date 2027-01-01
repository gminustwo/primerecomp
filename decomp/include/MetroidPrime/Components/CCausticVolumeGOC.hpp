#pragma once

#include "Kyoto/Graphics/CCausticContextSceneNodeProxy.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrCausticVolume;

class CCausticVolumeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCausticVolumeGOC);

  CCausticVolumeGOC(SGOComponentInfo& info);
  ~CCausticVolumeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void RebuildContextNode(CStateManager& mgr, const SLdrCausticVolume& from);

private:
  rstl::single_ptr< CCausticContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mContextNode;
};
CHECK_SIZEOF(CCausticVolumeGOC, 0x80);
