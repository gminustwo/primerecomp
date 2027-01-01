#include "MetroidPrime/Components/CLavaFlowSurfaceGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLavaFlowSurface.hpp"

COMPONENT_CASTS_SOURCE(CLavaFlowSurfaceGOC, 0xf75ea7ef)

COMPONENT_TYPE_SOURCE(CLavaFlowSurfaceGOC, 0xf75ea7ef)

COMPONENT_INTERFACE_SOURCE(CLavaFlowSurfaceGOC, 0xf75ea7ef)

void CLavaFlowSurfaceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CLavaFlowSurfaceGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CLavaFlowSurfaceGOC::CLavaFlowSurfaceGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CLavaFlowSurfaceGOC::UpdateRenderState)
, mThinkSlot(*this, &CLavaFlowSurfaceGOC::Think)
, mGradientMinTime(CTimePlaybackManager::kP_Yes, CTimePlaybackManager::kD_Forward, CTimePlaybackManager::kL_Yes, 0.f,
                   1.f)
, mGradientMaxTime(CTimePlaybackManager::kP_Yes, CTimePlaybackManager::kD_Forward, CTimePlaybackManager::kL_Yes, 0.f,
                   1.f) {}

CLavaFlowSurfaceGOC::~CLavaFlowSurfaceGOC() {}

void CLavaFlowSurfaceGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildSceneNode();
  UpdateGradientConfig();
}

void CLavaFlowSurfaceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
  mUpdateRenderStateSlot.SetActive(active);
  mThinkSlot.SetActive(active);
}

void CLavaFlowSurfaceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.Disconnect();
  mThinkSlot.Disconnect();
  mSceneNode.reset();
}

void CLavaFlowSurfaceGOC::RebuildSceneNode() {
  const SLdrLavaFlowSurface& properties = Properties< SLdrLavaFlowSurface >();
  mSceneNode.reset();
  if (properties.x18_ == CObjectId::Invalid() || properties.x28_ == CObjectId::Invalid() ||
      properties.x38_ == CObjectId::Invalid() || properties.xb8_ == CObjectId::Invalid() ||
      properties.x8_ == CObjectId::Invalid()) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  const CLavaFlowSceneNodeCreateData data(CRenderSceneNodeCreateData(""), gpResourceStore, entity.GetAreaAssetId(),
                                          properties.x8_, properties.x18_, properties.x28_, properties.x38_,
                                          properties.xb8_, properties.xc8_, properties.xd4_, properties.xd0_,
                                          properties.xcc_, properties.xdc_, properties.xd8_);
  mSceneNode.reset(CLavaFlowSceneNodeProxy::Build(EntityGOC()->GetArea()->GetSceneProxy(), data,
                                                  ScaledTransformOf(entity), IsReallyActive()));
}

void CLavaFlowSurfaceGOC::UpdateGradientConfig() {
  const SLdrLavaFlowSurface& properties = Properties< SLdrLavaFlowSurface >();
  mGradientMinTime.SetTime(0.f);
  mGradientMinTime.SetMaxTime(properties.x48_.GetMaxTime());
  mGradientMaxTime.SetTime(0.f);
  mGradientMaxTime.SetMaxTime(properties.x80_.GetMaxTime());
}

void CLavaFlowSurfaceGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetTransform(ScaledTransformOf(*EntityGOC()));
  }
}

void CLavaFlowSurfaceGOC::Think(CStateManager& mgr, float dt) {
  const SLdrLavaFlowSurface& properties = Properties< SLdrLavaFlowSurface >();
  if (properties.x48_.GetMaxTime() > 0.f) {
    mGradientMinTime.Update(dt);
  }
  if (properties.x80_.GetMaxTime() > 0.f) {
    mGradientMaxTime.Update(dt);
  }
  const float min = properties.x48_.EvaluateAt(mGradientMinTime.GetTime(), nullptr);
  const float max = properties.x80_.EvaluateAt(mGradientMaxTime.GetTime(), nullptr);
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetGradientMinMax(min, max);
  }
}

COMPONENT_CONSTRUCT(CLavaFlowSurfaceGOC)
COMPONENT_SIZE(CLavaFlowSurfaceGOC)
