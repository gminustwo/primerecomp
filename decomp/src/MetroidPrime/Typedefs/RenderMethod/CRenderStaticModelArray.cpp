#include "MetroidPrime/Typedefs/RenderMethod/CRenderStaticModelArray.hpp"

#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameMaterialDataOverride.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodUtils.hpp"

CRenderStaticModelArray::CRenderStaticModelArray(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: CRenderMethodBase(properties), mCurrentModel(0) {}

CRenderStaticModelArray::~CRenderStaticModelArray() {}

TYPEDEF_CLASS_SOURCE(RenderStaticModelArray, 0x26be03fa)
TYPEDEF_CLASS_BUILDS(RenderStaticModelArray, RenderMethod)

void CRenderStaticModelArray::Create(CStateManager& mgr, CGameObjectComponent& component,
                                     const SLdrModelLightingData& lighting,
                                     const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CRenderMethodBase::Create(mgr, component, lighting, scene);
  const uint count = uint(GetData().x8_.size());
  const uint last = int(count) > 0 ? count - 1 : 0;
  mCurrentModel = GetData().x6c_ < last ? GetData().x6c_ : last;
  ReinitializeRenderNodes(mgr, component, lighting);
}

void CRenderStaticModelArray::SetColorEffect(EColorEffect effect, const CColor4f& color) {
  CRenderMethodBase::SetColorEffect(effect, color);
  ApplyColorEffects();
}

bool CRenderStaticModelArray::SetAnimUvPhase(float phase) {
  for (int i = 0; i < mEntries.size(); ++i) {
    mEntries[i].SetAnimUvPhase(phase);
  }
  return true;
}

bool CRenderStaticModelArray::SetAnimUvRate(float rate) {
  for (int i = 0; i < mEntries.size(); ++i) {
    mEntries[i].SetAnimUvRate(rate);
  }
  return true;
}

float CRenderStaticModelArray::GetCachedAnimUvPhase() const {
  return !mEntries.empty() ? mEntries[0].GetCachedAnimUvPhase() : 0.f;
}

float CRenderStaticModelArray::GetCachedAnimUvRate() const {
  return !mEntries.empty() ? mEntries[0].GetCachedAnimUvRate() : 0.f;
}

const TSLdrVector< SLdrMaterialDataOverride >& CRenderStaticModelArray::GetMaterialDataOverride() const {
  return GetData().x30_;
}

CRenderStaticModelArray::SRenderModelEntry::SRenderModelEntry() {}

void CRenderStaticModelArray::SRenderModelEntry::ClearAnimUvCommands() {
  mAnimUvRate.reset();
  mAnimUvPhase.reset();
  mAnimUvRateFlag = CModelSceneNodeProxy::TDataSourceDirtyFlags();
  mAnimUvPhaseFlag = CModelSceneNodeProxy::TDataSourceDirtyFlags();
}

void CRenderStaticModelArray::SRenderModelEntry::BuildAnimUvCommands() {
  if (mNode) {
    mAnimUvRateFlag = mNode->BuildDataSourceUpdate(mAnimUvRate);
    mAnimUvPhaseFlag = mNode->BuildDataSourceUpdate(mAnimUvPhase);
  } else {
    ClearAnimUvCommands();
  }
}

bool CRenderStaticModelArray::SRenderModelEntry::SetAnimUvPhase(float phase) {
  return NRenderMethodUtils::set_data_source_value(mNode.get(), mAnimUvPhase, mAnimUvPhaseFlag, phase);
}

bool CRenderStaticModelArray::SRenderModelEntry::SetAnimUvRate(float rate) {
  return NRenderMethodUtils::set_data_source_value(mNode.get(), mAnimUvRate, mAnimUvRateFlag, rate);
}

float CRenderStaticModelArray::SRenderModelEntry::GetCachedAnimUvPhase() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvPhase, 0.f);
}

float CRenderStaticModelArray::SRenderModelEntry::GetCachedAnimUvRate() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvRate, 0.f);
}

inline void CRenderStaticModelArray::ApplyColorEffects() {
  for (int i = 0; i < mEntries.size(); ++i) {
    ApplyColorEffectForModelState(mEntries[i].mNode->RenderState());
  }
}

void CRenderStaticModelArray::ReinitializeRenderNodes(CStateManager& mgr, CGameObjectComponent& component,
                                                      const SLdrModelLightingData& lighting) {
  const CEntityGOC* entity = component.EntityGOC();
  const CTransform4f xf = NRenderMethodUtils::get_scaled_transform(*entity);
  const CObjectId& area = entity->GetAreaAssetId();
  CAABox bounds = CAABox::skInvertedBox;
  mEntries.clear();
  mEntries.reserve(ulong(long(GetData().x8_.size())));
  for (const CObjectId* it = GetData().x8_.data(); it != GetData().x8_.data() + GetData().x8_.size(); ++it) {
    if (*it == CObjectId::Invalid()) {
      continue;
    }
    const CModelLightingData lights = NLightLoaders::build_model_lighting_data(lighting);
    SRenderMaterialOverrideData materials;
    NGameMaterialDataOverride::make_render_material_override_data(component, &materials, GetData().x30_);
    SRenderDepthBiasOverrideData depthBias;
    NGameDepthBiasOverrideData::make_depth_bias_override_data(component, &depthBias, GetData().mDepthBiasOverride);
    const CModelSceneNodeCreateData data(CRenderSceneNodeCreateData(""), gpResourceStore, *it, area, lights,
                                         NBakedLighting::SAtlasLookup(), materials, depthBias,
                                         NModelSceneNode::TFlags(), 0.f, uint(-1));
    const rstl::ncrc_ptr< CModelSceneNodeProxy > node =
        NSceneNodeProxy::make_scene_node_proxy_ptr(CModelSceneNodeProxy::Build(mScene, data, xf, false));
    node->Set90(1, lighting.x15_);
    SRenderModelEntry entry;
    entry.mNode = node;
    if (NRenderSceneNodeProxyUtil::model_has_data_source(NRenderSceneNodeProxyUtil::kDataSourceAnimUv, *node)) {
      entry.BuildAnimUvCommands();
    }
    mEntries.push_back(entry);
    const CAABox local = NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*gpResourceStore, *it, area);
    const CAABox scaled = local.MakeScaledAABoxAroundOrigin(entity->Placement().mScale);
    bounds.AccumulateBounds(scaled.GetMinPoint());
    bounds.AccumulateBounds(scaled.GetMaxPoint());
  }
  mBindPoseBounds = bounds;
  if (!mEntries.empty()) {
    SetPrimaryNode(mEntries[mCurrentModel].mNode);
    mEntries[mCurrentModel].mNode->SetActive(false);
  } else {
    mgr.ObjectManager().DeleteComponentRequest(component.GetUniqueId());
  }
  ApplyColorEffects();
}

void CRenderStaticModelArray::SetCurrentModel(uint model) {
  if (model < uint(mEntries.size())) {
    SetNewCurrentModel(model);
  }
}

void CRenderStaticModelArray::SetNewCurrentModel(uint model) {
  if (mCurrentModel == model) {
    return;
  }
  const bool active = mEntries[mCurrentModel].mNode->IsActive();
  mEntries[mCurrentModel].mNode->SetActive(false);
  mCurrentModel = model;
  mEntries[mCurrentModel].mNode->SetActive(active);
  SetPrimaryNode(mEntries[mCurrentModel].mNode);
}

void CRenderStaticModelArray::AdjustCurrentModel(int by) {
  const uint count = uint(mEntries.size());
  if (count != 0) {
    SetNewCurrentModel((count + uint(by) + mCurrentModel) % count);
  }
}
