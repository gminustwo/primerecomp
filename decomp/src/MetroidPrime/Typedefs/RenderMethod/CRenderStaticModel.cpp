#include "MetroidPrime/Typedefs/RenderMethod/CRenderStaticModel.hpp"

#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameMaterialDataOverride.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodUtils.hpp"

CRenderStaticModel::CRenderStaticModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: CRenderMethodBase(properties), mOcclusionId(uint(-1)) {
  mRestartAnimUv = GetData().mRenderStaticModelFlags.x3_;
}

CRenderStaticModel::~CRenderStaticModel() {}

TYPEDEF_CLASS_SOURCE(RenderStaticModel, 0x13f5701a)
TYPEDEF_CLASS_BUILDS(RenderStaticModel, RenderMethod)

void CRenderStaticModel::Create(CStateManager& mgr, CGameObjectComponent& component,
                                const SLdrModelLightingData& lighting, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CRenderMethodBase::Create(mgr, component, lighting, scene);
  if (GetData().x8_ != CObjectId::Invalid()) {
    const CEntityGOC* entity = component.EntityGOC();
    const CAABox local = NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*gpResourceStore, GetData().x8_,
                                                                                  entity->GetAreaAssetId());
    mBindPoseBounds = local.MakeScaledAABoxAroundOrigin(entity->Placement().mScale);
  }
}

void CRenderStaticModel::EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                                      const SLdrModelLightingData& lighting) {
  CRenderMethodBase::EntityLoaded(mgr, component, lighting);
  ClearAnimUvCommands();
  if (GetData().x8_ == CObjectId::Invalid()) {
    mgr.ObjectManager().DeleteComponentRequest(component.GetUniqueId());
    return;
  }
  const CEntityGOC* entity = component.EntityGOC();
  const CTransform4f xf = NRenderMethodUtils::get_scaled_transform(*entity);
  const CModelLightingData lights = NLightLoaders::build_model_lighting_data(lighting);
  SRenderMaterialOverrideData materials;
  NGameMaterialDataOverride::make_render_material_override_data(component, &materials, GetData().x18_);
  SRenderDepthBiasOverrideData depthBias;
  NGameDepthBiasOverrideData::make_depth_bias_override_data(component, &depthBias, GetData().mDepthBiasOverride);
  const SLdrRenderStaticModelFlags& flags = GetData().mRenderStaticModelFlags;
  const uint sort = uint(GetData().mRenderStaticModelSort.mWaterSortType);
  const NModelSceneNode::TFlags nodeFlags(ushort((sort == 1) | (sort == 2) << 1 | flags.x2_ << 2 | flags.x8_ << 4 |
                                                 flags.x9_ << 5 | flags.xa_ << 6 | flags.xb_ << 7 | flags.xc_ << 8 |
                                                 flags.xd_ << 9));
  if (flags.x5_ || flags.x6_) {
    mOcclusionId = mgr.OcclusionManager()->GetOcclusionId(component, entity->GetAreaId(), NOcclusion::kNT_Unknown0);
  }
  const CModelSceneNodeCreateData data(
      CRenderSceneNodeCreateData(""), gpResourceStore, GetData().x8_, component.EntityGOC()->GetAreaAssetId(), lights,
      NBakedLighting::GetBakedLightingAtlasInfo(component), materials, depthBias, nodeFlags,
      __builtin_bit_cast(float, GetData().mRenderStaticModelSort.x4_), mOcclusionId);
  const rstl::ncrc_ptr< CModelSceneNodeProxy > node =
      NSceneNodeProxy::make_scene_node_proxy_ptr(CModelSceneNodeProxy::Build(mScene, data, xf, false));
  if (flags.x0_) {
    node->Set92(flags.x1_ ? 4 : 3);
  } else if (flags.x6_ && NOcclusion::is_valid(mOcclusionId)) {
    mgr.OcclusionManager()->RegisterOcclusionGate(mOcclusionId, flags.x7_);
  }
  node->Set90(1, lighting.x15_);
  node->Set90(2, lighting.x14_);
  mNode = node;
  SetPrimaryNode(node);
  if (NRenderSceneNodeProxyUtil::model_has_data_source(NRenderSceneNodeProxyUtil::kDataSourceAnimUv, *mNode)) {
    BuildAnimUvCommands();
  }
  if (mNode) {
    ApplyColorEffectForModelState(mNode->RenderState());
  }
}

bool CRenderStaticModel::ResetForGeneration(CStateManager& mgr) { return false; }

void CRenderStaticModel::SetColorEffect(EColorEffect effect, const CColor4f& color) {
  CRenderMethodBase::SetColorEffect(effect, color);
  if (mNode) {
    ApplyColorEffectForModelState(mNode->RenderState());
  }
}

bool CRenderStaticModel::SetAnimUvPhase(float phase) {
  return NRenderMethodUtils::set_data_source_value(mNode.get(), mAnimUvPhase, mAnimUvPhaseFlag, phase);
}

bool CRenderStaticModel::SetAnimUvRate(float rate) {
  return NRenderMethodUtils::set_data_source_value(mNode.get(), mAnimUvRate, mAnimUvRateFlag, rate);
}

float CRenderStaticModel::GetCachedAnimUvPhase() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvPhase, 0.f);
}

float CRenderStaticModel::GetCachedAnimUvRate() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvRate, 0.f);
}

const TSLdrVector< SLdrMaterialDataOverride >& CRenderStaticModel::GetMaterialDataOverride() const {
  return GetData().x18_;
}

void CRenderStaticModel::ClearAnimUvCommands() {
  mAnimUvRate.reset();
  mAnimUvPhase.reset();
  mAnimUvRateFlag = CModelSceneNodeProxy::TDataSourceDirtyFlags();
  mAnimUvPhaseFlag = CModelSceneNodeProxy::TDataSourceDirtyFlags();
}

void CRenderStaticModel::BuildAnimUvCommands() {
  if (mNode) {
    mAnimUvRateFlag = mNode->BuildDataSourceUpdate(mAnimUvRate);
    mAnimUvPhaseFlag = mNode->BuildDataSourceUpdate(mAnimUvPhase);
  } else {
    ClearAnimUvCommands();
  }
}

CObjectId CRenderStaticModel::GetModelId() const { return GetData().x8_; }

bool CRenderStaticModel::IsOcclusionGate() const { return GetData().mRenderStaticModelFlags.x6_; }

uint CRenderStaticModel::GetOcclusionId() const { return mOcclusionId; }
