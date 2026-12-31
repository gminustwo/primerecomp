#pragma once

#include "Kyoto/Graphics/CLavaFlowSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CLavaFlowSurfaceGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLavaFlowSurfaceGOC);

  CLavaFlowSurfaceGOC(SGOComponentInfo& info);
  ~CLavaFlowSurfaceGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);
  void RebuildSceneNode();

  void UpdateGradientConfig();

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CLavaFlowSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
  CTimePlaybackManager mGradientMinTime; // guess
  CTimePlaybackManager mGradientMaxTime; // guess
};
CHECK_SIZEOF(CLavaFlowSurfaceGOC, 0x100);
