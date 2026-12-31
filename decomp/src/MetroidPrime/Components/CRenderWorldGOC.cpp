#include "MetroidPrime/Components/CRenderWorldGOC.hpp"

#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderWorld.hpp"

COMPONENT_CASTS_SOURCE(CRenderWorldGOC, 0x41956904)

COMPONENT_TYPE_SOURCE(CRenderWorldGOC, 0x41956904)

COMPONENT_INTERFACE_SOURCE(CRenderWorldGOC, 0x41956904)

void CRenderWorldGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CRenderWorldGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

COMPONENT_SIZE(CRenderWorldGOC)

CGameObjectComponent* LoadRenderWorldGOC(CInputStream& in, SGOComponentInfo& info) {
  return NScriptLoader::ConstructComponent< CRenderWorldGOC >(in, info);
}

CRenderWorldGOC::CRenderWorldGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CRenderWorldGOC::UpdateRenderState) {}

CRenderWorldGOC::~CRenderWorldGOC() {}

void CRenderWorldGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildRenderNode(mgr);
}

void CRenderWorldGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
  mUpdateRenderStateSlot.SetActive(active);
}

void CRenderWorldGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(false);
  }
  mSceneNode = rstl::ncrc_ptr< CWorldModelSceneNodeProxy >();
  mUpdateRenderStateSlot.Disconnect();
}

void CRenderWorldGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(IsReallyActive());
    mSceneNode->SetTransform(ScaledTransformOf(*EntityGOC()));
  }
}

void CRenderWorldGOC::RebuildRenderNode(CStateManager& mgr) {
  const SLdrRenderWorld& properties = Properties< SLdrRenderWorld >();
  const bool active = IsReallyActive();
  if (properties.x8_ == CObjectId::Invalid()) {
    mSceneNode = rstl::ncrc_ptr< CWorldModelSceneNodeProxy >();
    return;
  }
  const CTransform4f xf = ScaledTransformOf(*EntityGOC());
  NModelSceneNode::TFlags flags;
  flags.Set(NModelSceneNode::EFlag(4), properties.mRenderWorldFlags.x2_);
  flags.Set(NModelSceneNode::EFlag(5), properties.mRenderWorldFlags.x3_);
  const CModelSceneNodeCreateData data(CRenderSceneNodeCreateData(""), gpResourceStore, properties.x8_,
                                       EntityGOC()->GetAreaAssetId(),
                                       NLightLoaders::build_model_lighting_data(properties.mModelLightingData),
                                       NBakedLighting::GetBakedLightingAtlasInfo(*this), SRenderMaterialOverrideData(),
                                       SRenderDepthBiasOverrideData(), flags, 0.f, uint(-1));
  CWorldModelSceneNodeProxy* const node = CWorldModelSceneNodeProxy::Build(
      NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(0)), data, xf, active);
  const rstl::ncrc_ptr< CWorldModelSceneNodeProxy > owner = NSceneNodeProxy::make_scene_node_proxy_ptr(node);
  if (mSceneNode.get() != node) {
    mSceneNode = owner;
  }
  if (properties.mRenderWorldFlags.x0_) {
    node->Set92(properties.mRenderWorldFlags.x1_ ? 4 : 3);
  }
  node->Set90(1, properties.mModelLightingData.x15_);
}

void CRenderWorldGOC::SetRenderListId(ushort id) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->Set92(id);
  }
}

bool CRenderWorldGOC::ShouldRender() const {
  return IsReallyActive();
}
