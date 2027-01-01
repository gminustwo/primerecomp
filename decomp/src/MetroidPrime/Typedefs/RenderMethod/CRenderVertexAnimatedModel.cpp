#include "MetroidPrime/Typedefs/RenderMethod/CRenderVertexAnimatedModel.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameMaterialDataOverride.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodUtils.hpp"

CRenderVertexAnimatedModel::CRenderVertexAnimatedModel(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: CRenderMethodBase(properties) {
  mRestartAnimUv = GetData().mRenderVertexAnimatedModelFlags.x0_;
}

CRenderVertexAnimatedModel::~CRenderVertexAnimatedModel() {}

TYPEDEF_CLASS_SOURCE(RenderVertexAnimatedModel, 0xb93bfeb8)
TYPEDEF_CLASS_BUILDS(RenderVertexAnimatedModel, RenderMethod)

void CRenderVertexAnimatedModel::Create(CStateManager& mgr, CGameObjectComponent& component,
                                        const SLdrModelLightingData& lighting,
                                        const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CRenderMethodBase::Create(mgr, component, lighting, scene);
  if (GetData().x8_ != CObjectId::Invalid()) {
    const CEntityGOC* entity = component.EntityGOC();
    const CAABox local = NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*gpResourceStore, GetData().x8_,
                                                                                  entity->GetAreaAssetId());
    mBindPoseBounds = local.MakeScaledAABoxAroundOrigin(entity->Placement().mScale);
  }
}

void CRenderVertexAnimatedModel::EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                                              const SLdrModelLightingData& lighting) {
  CRenderMethodBase::EntityLoaded(mgr, component, lighting);
  ClearDataSourceUpdates();
  if (GetData().x8_ == CObjectId::Invalid()) {
    mgr.ObjectManager().DeleteComponentRequest(component.GetUniqueId());
    return;
  }
  const CEntityGOC* entity = component.EntityGOC();
  const CTransform4f xf = NRenderMethodUtils::get_scaled_transform(*entity);
  const CModelLightingData lights = NLightLoaders::build_model_lighting_data(lighting);
  SRenderMaterialOverrideData materials;
  NGameMaterialDataOverride::make_render_material_override_data(component, &materials, GetData().x30_);
  SRenderDepthBiasOverrideData depthBias;
  NGameDepthBiasOverrideData::make_depth_bias_override_data(component, &depthBias, GetData().mDepthBiasOverride);
  const NModelSceneNode::TFlags nodeFlags(
      ushort(GetData().mRenderVertexAnimatedModelFlags.x1_ << 4 | GetData().mRenderVertexAnimatedModelFlags.x2_ << 5));
  const CModelSceneNodeCreateData data(
      CRenderSceneNodeCreateData(""), gpResourceStore, GetData().x8_, entity->GetAreaAssetId(), lights,
      NBakedLighting::GetBakedLightingAtlasInfo(component), materials, depthBias, nodeFlags,
      __builtin_bit_cast(float, GetData().mRenderVertexAnimatedModelSort.x4_), uint(-1));
  const rstl::ncrc_ptr< CModelSceneNodeProxy > node =
      NSceneNodeProxy::make_scene_node_proxy_ptr(CModelSceneNodeProxy::Build(mScene, data, xf, false));
  node->Set90(1, lighting.x15_);
  node->Set90(2, lighting.x14_);
  mNode = node;
  SetPrimaryNode(node);
  BuildDataSourceUpdates(component);
  ApplyColorEffectForModelState(mNode->RenderState());
  if (GetData().mRenderVertexAnimatedModelSort.x8_) {
    mNode->RenderState().mOverrides = 0x100;
  }
  PlayDefaultAnim(mgr);
}

void CRenderVertexAnimatedModel::UpdateRenderState(const CStateManager& mgr) {
  CRenderMethodBase::UpdateRenderState(mgr);
  if (!mClips.IsStopped()) {
    SetVertAnimCoord(mClips.GetCoord());
  }
}

void CRenderVertexAnimatedModel::SetColorEffect(EColorEffect effect, const CColor4f& color) {
  CRenderMethodBase::SetColorEffect(effect, color);
  if (mNode) {
    ApplyColorEffectForModelState(mNode->RenderState());
  }
}

bool CRenderVertexAnimatedModel::SetAnimUvPhase(float phase) {
  return NRenderMethodUtils::set_data_source_value(mNode.get(), mAnimUvPhase, mAnimUvPhaseFlag, phase);
}

bool CRenderVertexAnimatedModel::SetAnimUvRate(float rate) {
  return NRenderMethodUtils::set_data_source_value(mNode.get(), mAnimUvRate, mAnimUvRateFlag, rate);
}

float CRenderVertexAnimatedModel::GetCachedAnimUvPhase() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvPhase, 0.f);
}

float CRenderVertexAnimatedModel::GetCachedAnimUvRate() const {
  return NRenderMethodUtils::get_data_source_value(mAnimUvRate, 0.f);
}

const TSLdrVector< SLdrMaterialDataOverride >& CRenderVertexAnimatedModel::GetMaterialDataOverride() const {
  return GetData().x30_;
}

CRenderVertexAnimatedModel* CRenderVertexAnimatedModel::AsRenderVertexAnimatedModel() { return this; }

const CRenderVertexAnimatedModel* CRenderVertexAnimatedModel::GetAsRenderVertexAnimatedModel() const { return this; }

void CRenderVertexAnimatedModel::ClearDataSourceUpdates() {
  ClearAnimUvCommands();
  mClipRanges.clear();
  mClips = NVertAnimUtil::CClipSimulationQueue();
  mCoord.reset();
  mCoordFlag = CModelSceneNodeProxy::TDataSourceDirtyFlags();
}

inline void CRenderVertexAnimatedModel::ClearAnimUvCommands() {
  mAnimUvRate.reset();
  mAnimUvPhase.reset();
  mAnimUvRateFlag = CModelSceneNodeProxy::TDataSourceDirtyFlags();
  mAnimUvPhaseFlag = CModelSceneNodeProxy::TDataSourceDirtyFlags();
}

void CRenderVertexAnimatedModel::BuildDataSourceUpdates(const CGameObjectComponent& component) {
  ClearDataSourceUpdates();
  if (!mNode) {
    return;
  }
  if (NRenderSceneNodeProxyUtil::model_has_data_source(NRenderSceneNodeProxyUtil::kDataSourceAnimUv, *mNode)) {
    mAnimUvRateFlag = mNode->BuildDataSourceUpdate(mAnimUvRate);
    mAnimUvPhaseFlag = mNode->BuildDataSourceUpdate(mAnimUvPhase);
  } else {
    ClearAnimUvCommands();
  }
  if (NRenderSceneNodeProxyUtil::model_has_data_source(NRenderSceneNodeProxyUtil::kDataSourceVertAnim, *mNode)) {
    mCoordFlag = mNode->BuildDataSourceUpdate(mCoord);
    const rstl::vector< NVertAnimUtil::SClipRange >* const ranges =
        NRenderSceneNodeProxyUtil::find_vert_anim_clip_ranges(*gpResourceStore, GetData().x8_,
                                                              component.EntityGOC()->GetAreaAssetId());
    if (ranges != nullptr) {
      mClipRanges = *ranges;
    }
    mClips = NVertAnimUtil::CClipSimulationQueue(
        rstl::memory_array< NVertAnimUtil::SClipRange >(mClipRanges.data(), mClipRanges.size()));
  }
}

void CRenderVertexAnimatedModel::PlayDefaultAnim(CStateManager& mgr) {
  if (GetData().x18_.empty()) {
    return;
  }
  // At any time up to the one in the data, or right then.
  const float time =
      GetData().x7c_
          ? mComponent->EntityGOC()->GetArea()->Random().RangeF(0.f, __builtin_bit_cast(float, GetData().x78_))
          : __builtin_bit_cast(float, GetData().x78_);
  PlayVertAnimByName(GetData().x18_, false,
                     NGameVertexAnimation::EPlayDirection(GetData().mVertexAnimationPlayDirection),
                     NGameVertexAnimation::EPlayWrapMode(GetData().mVertexAnimationPlayWrapMode), GetData().x74_, time);
}

void CRenderVertexAnimatedModel::SetVertAnimCoord(float coord) {
  NRenderMethodUtils::set_data_source_value(mNode.get(), mCoord, mCoordFlag, coord);
}

float CRenderVertexAnimatedModel::GetCachedVertAnimCoord() const {
  return NRenderMethodUtils::get_data_source_value(mCoord, 0.f);
}

void CRenderVertexAnimatedModel::AnimationThink(CStateManager& mgr, float dt) {
  if (mClips.IsStopped()) {
    return;
  }
  const NVertAnimUtil::TSimulateResult result = mClips.Simulate(dt);
  if (result.Has(NVertAnimUtil::kSR_End)) {
    EmitVertAnimUserEvent(mgr, BuildNotify(NVertAnimUtil::kVUN_End));
  }
  if (result.Has(NVertAnimUtil::kSR_NextClip)) {
    EmitVertAnimUserEvent(mgr, BuildNotify(NVertAnimUtil::kVUN_NextClip));
  }
  if (mClips.IsStopped()) {
    EmitVertAnimUserEvent(mgr, BuildNotify(NVertAnimUtil::kVUN_Stopped));
    SetVertAnimCoord(mClips.GetCoord());
  }
}

inline NVertAnimUtil::CVertAnimUserNotify
CRenderVertexAnimatedModel::BuildNotify(NVertAnimUtil::EVertAnimUserNotifyType type) const {
  const uint clip = mClips.GetActiveClipIndex();
  return NVertAnimUtil::CVertAnimUserNotify(type, clip, mClips.GetActivePlaylistIndex());
}

void CRenderVertexAnimatedModel::EmitVertAnimUserEvent(CStateManager& mgr,
                                                       const NVertAnimUtil::CVertAnimUserNotify& notify) {
  mVertAnimSignal.Send(mgr, notify, mComponent->GetUniqueId());
}

void CRenderVertexAnimatedModel::PlayVertAnim(uint clip, uint playlistIndex,
                                              NGameVertexAnimation::EPlayDirection direction,
                                              NGameVertexAnimation::EPlayWrapMode wrap, float playRate, float time) {
  mClips.PlayAnim(clip, playlistIndex, NVertAnimUtil::EPlayDirection(direction), NVertAnimUtil::EPlayWrapMode(wrap),
                  playRate, NVertAnimUtil::SPhaseValue(time, NVertAnimUtil::kPU_Seconds));
  if (mClips.IsStopped()) {
    SetVertAnimCoord(mClips.GetCoord());
  }
}

void CRenderVertexAnimatedModel::PlayVertAnimByName(const rstl::string& name, bool onlyStart,
                                                    NGameVertexAnimation::EPlayDirection direction,
                                                    NGameVertexAnimation::EPlayWrapMode wrap, float playRate,
                                                    float time) {
  const rstl::optional_object< uint > clip = FindVertAnimClipIndexByName(name, onlyStart);
  if (clip.valid()) {
    PlayVertAnim(*clip, 0, direction, wrap, playRate, time);
  }
}

rstl::optional_object< uint > CRenderVertexAnimatedModel::FindVertAnimClipIndexByName(const rstl::string& name,
                                                                                      bool onlyStart) const {
  const NVertAnimUtil::SClipRange* const end = mClipRanges.data() + mClipRanges.size();
  const NVertAnimUtil::SClipRange* it = mClipRanges.data();
  if (onlyStart) {
    while (it != end && !CStringExtras::BeginsWithCaseInsensitive(it->mName, name)) {
      ++it;
    }
  } else {
    while (it != end && !(it->mName == name)) {
      ++it;
    }
  }
  if (it == end) {
    return rstl::optional_object< uint >();
  }
  return rstl::optional_object< uint >(uint(it - mClipRanges.data()));
}

void CRenderVertexAnimatedModel::QueueVertAnim(uint clip, uint playlistIndex,
                                               NGameVertexAnimation::EPlayDirection direction,
                                               NGameVertexAnimation::EPlayWrapMode wrap, float playRate, float time) {
  if (mClips.IsStopped()) {
    PlayVertAnim(clip, playlistIndex, direction, wrap, playRate, time);
  } else {
    mClips.QueueAnim(clip, playlistIndex, NVertAnimUtil::EPlayDirection(direction), NVertAnimUtil::EPlayWrapMode(wrap),
                     playRate, NVertAnimUtil::SPhaseValue(time, NVertAnimUtil::kPU_Seconds));
  }
}

void CRenderVertexAnimatedModel::QueueVertAnimByName(const rstl::string& name, uint playlistIndex, bool onlyStart,
                                                     NGameVertexAnimation::EPlayDirection direction,
                                                     NGameVertexAnimation::EPlayWrapMode wrap, float playRate,
                                                     float time) {
  const rstl::optional_object< uint > clip = FindVertAnimClipIndexByName(name, onlyStart);
  if (clip.valid()) {
    QueueVertAnim(*clip, playlistIndex, direction, wrap, playRate, time);
  }
}

void CRenderVertexAnimatedModel::SetDynamicPlayRate(float playRate) { mClips.SetDynamicPlayRate(playRate); }

void CRenderVertexAnimatedModel::SetVertAnimPhase(uint clip, NGameVertexAnimation::EPlayDirection direction,
                                                  NGameVertexAnimation::EPlayWrapMode wrap, float phase) {
  mClips.SetPhase(clip, NVertAnimUtil::EPlayDirection(direction), NVertAnimUtil::EPlayWrapMode(wrap),
                  NVertAnimUtil::SPhaseValue(phase, NVertAnimUtil::kPU_Phase));
  SetVertAnimCoord(mClips.GetCoord());
}

void CRenderVertexAnimatedModel::SetVertAnimPhaseByName(const rstl::string& name, bool onlyStart,
                                                        NGameVertexAnimation::EPlayDirection direction,
                                                        NGameVertexAnimation::EPlayWrapMode wrap, float phase) {
  const rstl::optional_object< uint > clip = FindVertAnimClipIndexByName(name, onlyStart);
  if (clip.valid()) {
    SetVertAnimPhase(*clip, direction, wrap, phase);
  }
}

void CRenderVertexAnimatedModel::SetVertAnimTime(uint clip, NGameVertexAnimation::EPlayDirection direction,
                                                 NGameVertexAnimation::EPlayWrapMode wrap, float time) {
  mClips.SetPhase(clip, NVertAnimUtil::EPlayDirection(direction), NVertAnimUtil::EPlayWrapMode(wrap),
                  NVertAnimUtil::SPhaseValue(time, NVertAnimUtil::kPU_Seconds));
  SetVertAnimCoord(mClips.GetCoord());
}

void CRenderVertexAnimatedModel::SetVertAnimTimeByName(const rstl::string& name, bool onlyStart,
                                                       NGameVertexAnimation::EPlayDirection direction,
                                                       NGameVertexAnimation::EPlayWrapMode wrap, float time) {
  const rstl::optional_object< uint > clip = FindVertAnimClipIndexByName(name, onlyStart);
  if (clip.valid()) {
    SetVertAnimTime(*clip, direction, wrap, time);
  }
}

rstl::single_ptr< ISlot > CRenderVertexAnimatedModel::ConnectVertAnimUserEvent(
    const TFunctorR< void, CStateManager&, const NVertAnimUtil::CVertAnimUserNotify&, const TUniqueId >& callback) {
  return mVertAnimSignal.Connect(callback);
}

void CRenderVertexAnimatedModel::StopVertAnim() { mClips.Stop(); }

bool CRenderVertexAnimatedModel::IsVertAnimStopped() const { return mClips.IsStopped(); }
