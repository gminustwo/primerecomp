#pragma once

#include "Kyoto/Graphics/CShadowDecalSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// A round shadow on the ground below the object.
class CProjectedShadowBlobGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CProjectedShadowBlobGOC);

  CProjectedShadowBlobGOC(SGOComponentInfo& info);
  ~CProjectedShadowBlobGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);
  void RebuildSceneNode(CStateManager& mgr);
  void UpdateHandleActivation();
  void UpdateShadowCollision(const CStateManager& mgr);

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CShadowDecalSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode; // the name is a guess
};
CHECK_SIZEOF(CProjectedShadowBlobGOC, 0x100);
