#include "MetroidPrime/Components/CGradientAmbientGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGradientAmbient.hpp"

COMPONENT_CASTS_SOURCE(CGradientAmbientGOC, 0x87efbcf0)

CGradientAmbientGOC::CGradientAmbientGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CGradientAmbientGOC::UpdateRenderState)
, mExternalIntensity(1.f) {}

COMPONENT_TYPE_SOURCE(CGradientAmbientGOC, 0x87efbcf0)

COMPONENT_INTERFACE_SOURCE(CGradientAmbientGOC, 0x87efbcf0)

void CGradientAmbientGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CGradientAmbientGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

CGradientAmbientGOC::~CGradientAmbientGOC() {}

void CGradientAmbientGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildNode(mgr);
  if (IsReallyActive()) {
    mgr.DisplayManager()->ActivatedExclusiveEntity(
        mgr, CDisplayManager::kEE_1,
        NRenderGOC::ERenderTargetScene(Properties< SLdrGradientAmbient >().mRenderTargetScene), GetEntityUniqueId());
  }
}

void CGradientAmbientGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateNodeActive();
  const bool active = IsReallyActive();
  mUpdateRenderStateSlot.SetActive(active);
  const NRenderGOC::ERenderTargetScene scene =
      NRenderGOC::ERenderTargetScene(Properties< SLdrGradientAmbient >().mRenderTargetScene);
  if (active) {
    mgr.DisplayManager()->ActivatedExclusiveEntity(mgr, CDisplayManager::kEE_1, scene, GetEntityUniqueId());
  } else {
    mgr.DisplayManager()->DeactivatedExclusiveEntity(CDisplayManager::kEE_1, scene, GetEntityUniqueId());
  }
}

void CGradientAmbientGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.DisplayManager()->DeactivatedExclusiveEntity(
      CDisplayManager::kEE_1, NRenderGOC::ERenderTargetScene(Properties< SLdrGradientAmbient >().mRenderTargetScene),
      GetEntityUniqueId());
  mUpdateRenderStateSlot.Disconnect();
  mNode.reset();
}

void CGradientAmbientGOC::UpdateRenderState(const CStateManager& mgr) {
  UpdateNodeActive();
}

void CGradientAmbientGOC::RebuildNode(CStateManager& mgr) {
  const SLdrGradientAmbient& properties = Properties< SLdrGradientAmbient >();
  const bool active = IsReallyActive();
  const NAmbientLighting::SGradientAmbientData gradient(EntityGOC()->Placement().mTransform.GetColumn(2),
                                                        properties.x8_, properties.x18_,
                                                        mExternalIntensity * properties.x28_);
  const CGradientAmbientContextSceneNodeCreateData data("", gradient);
  mNode.reset(CGradientAmbientContextSceneNodeProxy::Build(
      NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(properties.mRenderTargetScene)), active, 4,
      data));
}

void CGradientAmbientGOC::SetExternalIntensity(float intensity) {
  const SLdrGradientAmbient& properties = Properties< SLdrGradientAmbient >();
  mExternalIntensity = intensity;
  mNode->SetData(NAmbientLighting::SGradientAmbientData(EntityGOC()->Placement().mTransform.GetColumn(2),
                                                        properties.x8_, properties.x18_, properties.x28_ * intensity));
}

void CGradientAmbientGOC::Interpolate(CGradientAmbientGOC& result, const CGradientAmbientGOC& from,
                                      const CGradientAmbientGOC& to, float t) {
  result.EntityGOC()->SetTransform(NGOCUtils::build_interpolated_transform_no_scale(from, to, t));
  const NAmbientLighting::SGradientAmbientData& a = from.mNode->GetData();
  const NAmbientLighting::SGradientAmbientData& b = to.mNode->GetData();
  const CVector3f up = result.EntityGOC()->Placement().mTransform.GetColumn(2);
  const CColor4f color0 = CColor4f::Lerp(a.mColor0, b.mColor0, t);
  const CColor4f color1 = CColor4f::Lerp(a.mColor1, b.mColor1, t);
  result.mNode->SetData(NAmbientLighting::SGradientAmbientData(up, color0, color1));
}

void CGradientAmbientGOC::UpdateNodeStatus() { UpdateNodeActive(); }

COMPONENT_CONSTRUCT(CGradientAmbientGOC)
COMPONENT_SIZE(CGradientAmbientGOC)
