#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CProjectedSimpleShadowReceiverSceneNodeProxy;

// A model that shows the plain shadows of other objects.
class CProjectedSimpleShadowReceiverGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CProjectedSimpleShadowReceiverGOC);

  CProjectedSimpleShadowReceiverGOC(SGOComponentInfo& info);
  ~CProjectedSimpleShadowReceiverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddSimpleShadowCaster(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveSimpleShadowCaster(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateRenderState(const CStateManager& mgr);
  void OnCreate(CStateManager& mgr);
  void OnLoad(CStateManager& mgr);
  bool SubmitShadowCaster(const CStateManager& mgr, const TUniqueId& id, const CAABox& bounds);

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::single_ptr< CProjectedSimpleShadowReceiverSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
  CAABox mBounds; // around the entity, in its size
  rstl::vector< TUniqueId > mLinkedCasters;
  rstl::vector< TUniqueId > mAddedCasters; // by script
};
CHECK_SIZEOF(CProjectedSimpleShadowReceiverGOC, 0xc0);
