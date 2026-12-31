#define MPR_GUID_TEXT
#include "rstl/string.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CCharRenderProxyBuilder.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/Graphics/SModelThermalParams.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimatedUvDataMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SGunRenderParams.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

using NModelDataMP1::TWhichModels;

namespace {
void set_model_color(CModelRenderState& state, const CModelLightingDataMP1& lighting) {
  const CColor4f& color = lighting.GetColor();
  if (color.GetRed() != 1.f || color.GetGreen() != 1.f || color.GetBlue() != 1.f || color.GetAlpha() != 1.f) {
    state.mOverrides = (state.mOverrides & ~CModelRenderState::skOverrideMask) | CModelRenderState::kOM_Color;
    state.mColor = color;
  }
}

CModelLightingData model_lights(const CModelLightingDataMP1& lighting) {
  CModelLightingData lights = CModelLightingData::Default();
  if (lighting.GetX10()) {
    reinterpret_cast< uchar& >(lights) |= 1;
  }
  return lights;
}

NBakedLighting::SAtlasLookup atlas_lookup(const CGameObjectComponent* owner) {
  return owner != nullptr ? NBakedLighting::GetBakedLightingAtlasInfo(*owner) : NBakedLighting::SAtlasLookup();
}

// Makes the nodes for the models of Prime 1's characters. The name is a guess.
class CCharRenderProxyBuilderMP1 final : public CCharRenderProxyBuilder {
public:
  inline CCharRenderProxyBuilderMP1(const CModelLightingData& lights, const NBakedLighting::SAtlasLookup& atlas,
                                    const char* name, const CModelLightingDataMP1& lighting)
  : CCharRenderProxyBuilder(lights, atlas, NModelSceneNode::TFlags(), name), mLighting(lighting) {}

  TNodePtr BuildNode(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& data,
                     const CTransform4f& xf, bool active) const override {
    TNodePtr node(CSkinnedModelSceneNodeProxyMP1::Build(scene, data, xf, active,
                                                        CSkinnedModelSceneNodeProxy::kST_Unknown1,
                                                        NSkinnedModelSceneNode::kRBS_Unknown1));
    node->Set92(10);
    set_model_color(node->RenderState(), mLighting);
    return node;
  }

private:
  CModelLightingDataMP1 mLighting;
};

rstl::rc_ptr< ICharRenderProxyBuilder > make_builder(const CGameObjectComponent* owner, const char* name,
                                                     const CModelLightingDataMP1& lighting) {
  const CModelLightingData lights = model_lights(lighting);
  return rstl::make_ncrc_ptr< CCharRenderProxyBuilderMP1 >(lights, atlas_lookup(owner), name, lighting);
}

rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > make_node(const CGameObjectComponent* owner, const CObjectId& model,
                                                    const CObjectId& area, const CTransform4f& xf,
                                                    const rstl::ncrc_ptr< CSceneProxy >& scene, IObjectStore* store,
                                                    const CModelLightingDataMP1& lighting, const char* name) {
  if (model == CObjectId::Invalid()) {
    rstl::ncrc_ptr< CModelSceneNodeProxyMP1 >(); // a forgotten return: the game goes on
  }
  const CModelLightingData lights = model_lights(lighting);
  const NBakedLighting::SAtlasLookup atlas = atlas_lookup(owner);
  const CModelSceneNodeCreateData data(CRenderSceneNodeCreateData(name), store, model, area, lights, atlas,
                                       SRenderMaterialOverrideData(), SRenderDepthBiasOverrideData(),
                                       NModelSceneNode::TFlags(ushort(0x10)), 0.f, uint(-1));
  CTransform4f placed = xf;
  const CVector3f scale = placed.ExtractAxisScale();
  if (scale.GetX() == 0.f && scale.GetY() == 0.f && scale.GetZ() == 0.f) {
    placed = CTransform4f::Translate(xf.GetTranslation());
  }
  const rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > node(rstl::static_pointer_cast< CModelSceneNodeProxyMP1 >(
      NSceneNodeProxy::make_scene_node_proxy_ptr< CModelSceneNodeProxy >(
          CModelSceneNodeProxyMP1::Build(scene, data, placed, true))));
  set_model_color(node->RenderState(), lighting);
  return node;
}
} // namespace

namespace NModelDataMP1 {
bool is_null_model_id(const CObjectId& id) {
  static const CObjectId skNull1 = CObjectId::FromString(rstl::string_l("10000000-0000-f000-f000-00003801de98"));
  static const CObjectId skNull2 = CObjectId::FromString(rstl::string_l("10000000-0000-f000-f000-000012dbb060"));
  static const CObjectId skNull3 = CObjectId::FromString(rstl::string_l("10000000-0000-f000-f000-00001c0b0bef"));
  return id == CObjectId::Invalid() || id == skNull1 || id == skNull2 || id == skNull3;
}

SMaterialVariableInfo::SMaterialVariableInfo(NCustomMaterial::EDataType type, TWhichModels models)
: mType(uchar(type)), mModels(models) {}
} // namespace NModelDataMP1

CModelLightingDataMP1 CModelLightingDataMP1::Default() { return CModelLightingDataMP1(); }

CModelLightingDataMP1 CModelLightingDataMP1::FromParams(const CActorParametersMP1& params) {
  CModelLightingDataMP1 lighting;
  lighting.mColor = params.GetLighting().GetX18();
  lighting.x10_ = params.GetLighting().GetFlag0();
  return lighting;
}

CAnimatedUvDataMP1 CAnimatedUvDataMP1::FromScriptData(CRandom16& random, const SLdrMinMaxDouble& rate,
                                                      const SLdrMinMaxDouble& time, EAllowPause pause) {
  CAnimatedUvDataMP1 data;
  data.mRate = close_enough(rate.mMin, rate.mMax) ? rate.mMin : random.RangeF(rate.mMin, rate.mMax);
  data.mTime = close_enough(time.mMin, time.mMax) ? time.mMin : random.RangeF(time.mMin, time.mMax);
  data.mRatePaused = pause == kAP_Yes ? 0.f : data.mRate;
  return data;
}

CModelDataMP1::CModelDataMP1(IMP1EntityBaseGOC& owner, const CStaticResMPT& res, const CModelLightingDataMP1& lighting)
: mScale(res.GetScale())
, x20_0_(false)
, mSortThermal(false)
, x20_2_(false)
, mAmbientColor(1.f, 1.f, 1.f, 1.f)
, mAreaId(kInvalidAreaUniqueId)
, mGroupId(0)
, mUvRatePaused(1.f)
, mUvRate(1.f)
, mModelId(res.GetId())
, mLighting(lighting) {
  BuildRenderNodeProxy(owner);
}

void CModelDataMP1::BuildRenderNodeProxy(CGameObjectComponent& owner) {
  const CGameArea* area = owner.EntityGOC()->GetArea();
  BuildRenderNodeProxy(&owner, area->GetSceneProxy(), area->GetAssetId(), area->GetId(),
                       ScaledTransformOf(*owner.EntityGOC()), "");
}

CModelDataMP1::CModelDataMP1(IMP1EntityBaseGOC& owner, const CStaticResMPT& res, const CModelLightingDataMP1& lighting,
                             const CAnimatedUvDataMP1& uv)
: mScale(res.GetScale())
, x20_0_(false)
, mSortThermal(false)
, x20_2_(false)
, mAmbientColor(1.f, 1.f, 1.f, 1.f)
, mAreaId(kInvalidAreaUniqueId)
, mGroupId(0)
, mUvRatePaused(1.f)
, mUvRate(1.f)
, mModelId(res.GetId())
, mLighting(lighting) {
  BuildRenderNodeProxy(owner);
  if (mNormalModel && mNormalModel->HasAnimUv()) {
    mUvRatePaused = uv.mRatePaused;
    mUvRate = uv.mRate;
    mNormalModel->SetAnimUvRate(uv.mRate);
    mNormalModel->SetAnimUvTime(uv.mTime);
  }
}

CModelDataMP1::CModelDataMP1()
: mScale(1.f, 1.f, 1.f)
, x20_0_(false)
, mSortThermal(false)
, x20_2_(false)
, mAmbientColor(1.f, 1.f, 1.f, 1.f)
, mAreaId(kInvalidAreaUniqueId)
, mGroupId(0)
, mUvRate(1.f)
, mModelId(CObjectId::Invalid()) {}

CModelDataMP1::CModelDataMP1(const CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene,
                             const CAnimResMPT& res, CAnimDataMP1::ETransformMode mode,
                             const CModelLightingDataMP1& lighting)
: mScale(res.GetScale())
, x20_0_(false)
, mSortThermal(false)
, x20_2_(false)
, mAmbientColor(1.f, 1.f, 1.f, 1.f)
, mAreaId(kInvalidAreaUniqueId)
, mGroupId(scene->GetGroupId())
, mUvRate(1.f)
, mModelId(CObjectId::Invalid())
, mLighting(lighting) {
  if (res.GetId() != CObjectId::Invalid()) {
    const TLockedToken< CCharInfo > character(
        gpResourceStore->GetObj(CObjectTag('CHPR', res.GetId(), CObjectId::Invalid(), nullptr)));
    const rstl::intrusive_ptr< NGame::SObjectInfo > info(NEW NGame::SObjectInfo);
    info->mScale = res.GetScale().AsVector();
    mObjectInfo = info;
    BuildAnimationData(mgr, nullptr, res, character, info, scene, mode);
    BuildRenderNodeProxy(nullptr, scene, CObjectId::Invalid(), TAreaId(uint(-1)), CTransform4f::skIdentity,
                         "Model without GOC");
  }
}

void CModelDataMP1::BuildAnimationData(const CStateManager& mgr, const IMP1EntityBaseGOC* owner,
                                       const CAnimResMPT& res, const TLockedToken< CCharInfo >& character,
                                       const rstl::intrusive_ptr< NGame::SObjectInfo >& info,
                                       const rstl::ncrc_ptr< CSceneProxy >& scene, CAnimDataMP1::ETransformMode mode) {
  const CStringHashedCase& name = res.GetCharacter();
  int subChar = 0;
  const CCharInfo::SSubChar* found = nullptr;
  if (!name.GetString().empty() && !(name == CAnimResMPT::skInvalidCharacter)) {
    found = character->GetSubCharByName(name);
    if (found == nullptr) {
      found = character->GetSubCharByName_CaseInsensitive(name.GetString());
    }
  } else if (name.GetString().empty()) {
    found = character->GetDefaultSubChar();
  }
  if (found != nullptr) {
    subChar = character->GetSubCharIdxById(found->mId);
    if (subChar < 0) {
      subChar = 0;
    }
  }
  CCharConstruct construct(character, owner != nullptr ? owner->GetEntityUniqueId().GetRaw() : uint(-1));
  construct.mActive = true;
  construct.mSubChar = subChar;
  construct.mScene = scene;
  construct.mStoreId = gpResourceStore->GetStoreId();
  construct.mObjectInfo = info;
  construct.mStateManagerType = 1;
  rstl::optional_object< CObjectId > area;
  if (owner != nullptr) {
    area = owner->EntityGOC()->GetAreaAssetId();
  }
  construct.mDebugName = "Model without GOC";
  construct.mBuilder = make_builder(owner, construct.mDebugName, mLighting);
  const rstl::ncrc_ptr< CChar > chr = construct.NewRC(area);
  if (chr->HasEffects()) {
    chr->InitActorInfoProxy(new CActorInfoProxy(&mgr, this, &CEffectModule::GetStateManagerIdCallback));
  }
  mAnimData = rstl::auto_ptr< CAnimDataMP1 >(NEW CAnimDataMP1(chr, mode));
  mAnimData->InitAnim(res);
}

void CModelDataMP1::BuildRenderNodeProxy(const CGameObjectComponent* owner, const rstl::ncrc_ptr< CSceneProxy >& scene,
                                         const CObjectId& areaAsset, const TAreaId& area, const CTransform4f& xf,
                                         const char* name) {
  mAreaId = area;
  if (mModelId == CObjectId::Invalid()) {
    if (mAnimData.get() != nullptr && mAnimData->GetChar() != nullptr) {
      CChar* chr = mAnimData->GetChar();
      rstl::rc_ptr< ICharRenderProxyBuilder > builder;
      if (CCharRender* render = chr->RenderOrNull()) {
        if (render->Shared().mBuilder) {
          builder = render->Shared().mBuilder;
        }
      }
      if (!builder) {
        builder = make_builder(owner, name, mLighting);
      }
      chr->InitRenderProxy(*gpResourceStore, builder, true);
    }
  } else {
    mBounds = NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*gpResourceStore, mModelId, areaAsset);
    if (!NModelDataMP1::is_null_model_id(mModelId)) {
      mNormalModel = make_node(owner, mModelId, areaAsset, xf, scene, gpResourceStore, mLighting, name);
      mNormalModel->Set92(10);
    }
  }
}

CModelDataMP1::CModelDataMP1(const CStateManager& mgr, IMP1EntityBaseGOC& owner, const CAnimResMPT& res,
                             CAnimDataMP1::ETransformMode mode, const CModelLightingDataMP1& lighting)
: mScale(res.GetScale())
, x20_0_(false)
, mSortThermal(false)
, x20_2_(false)
, mAmbientColor(1.f, 1.f, 1.f, 1.f)
, mAreaId(kInvalidAreaUniqueId)
, mGroupId(0)
, mModelId(CObjectId::Invalid())
, mLighting(lighting) {
  if (res.GetId() != CObjectId::Invalid()) {
    const rstl::ncrc_ptr< CSceneProxy >& scene = owner.EntityGOC()->GetArea()->GetSceneProxy();
    mGroupId = scene->GetGroupId();
    const TLockedToken< CCharInfo > character(
        gpResourceStore->GetObj(CObjectTag('CHPR', res.GetId(), owner.EntityGOC()->GetAreaAssetId(), nullptr)));
    rstl::intrusive_ptr< NGame::SObjectInfo > info;
    if (mode == CAnimDataMP1::kTM_Unknown0) {
      info = owner.EntityGOC()->CreateGameObjectPtr();
      owner.EntityGOC()->SetScale(res.GetScale().AsVector());
    } else {
      NGame::SObjectInfo* own = NEW NGame::SObjectInfo;
      own->mScale = res.GetScale().AsVector();
      info.reset(own);
      mObjectInfo = info;
    }
    BuildAnimationData(mgr, &owner, res, character, info, scene, mode);
    BuildRenderNodeProxy(owner);
  }
}

CModelDataMP1::CModelDataMP1(const CModelDataMP1& other) = default;

CModelDataMP1::CModelDataMP1(CModelDataMP1&& other) = default;

CModelDataMP1::~CModelDataMP1() {}

CModelDataMP1& CModelDataMP1::operator=(const CModelDataMP1& other) = default;

void CModelDataMP1::PreRenderCharacter(const CTransform4f& xf) const {
  if (mAnimData.get() != nullptr) {
    if (mObjectInfo.get() != nullptr) {
      mObjectInfo->mTransform = xf;
      mObjectInfo->mScale = mObjectInfo->mTransform.ExtractAndRemoveAxisScale();
      mObjectInfo->mTranslation = mObjectInfo->mTransform.GetTranslation();
    }
    if (mAnimData.get() != nullptr && mAnimData->GetChar() != nullptr) {
      mAnimData->GetChar()->PreRender(NAnim::kSR_Yes);
    }
  }
}

CSceneNodeProxy* CModelDataMP1::SceneNodeProxy(EWhichModel which) {
  if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    return node;
  }
  return PickAnimatedModelProxy(which);
}

const CSceneNodeProxy* CModelDataMP1::GetSceneNodeProxy(EWhichModel which) const {
  if (const CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    return node;
  }
  return PickAnimatedModelProxy(which);
}

void CModelDataMP1::SetDrawFlagOnStaticModel(EDrawFlag flag, bool set, TWhichModels models) {
  for (int i = NModelDataMP1::kWM_Normal; i <= NModelDataMP1::kWM_Frozen; ++i) {
    if ((models.GetBits() >> i & 1) != 0) {
      if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(EWhichModel(i))) {
        node->Set90(flag, set);
      }
    }
  }
}

CModelSceneNodeProxyMP1* CModelDataMP1::PickStaticModelProxy(EWhichModel which) const {
  CModelSceneNodeProxyMP1* node = nullptr;
  switch (which) {
  case NModelDataMP1::kWM_Normal:
    node = mNormalModel.get();
    break;
  case NModelDataMP1::kWM_XRay:
    node = mXRayModel.get();
    break;
  case NModelDataMP1::kWM_Thermal:
  case NModelDataMP1::kWM_ThermalHot:
    node = mInfraModel.get();
    break;
  case NModelDataMP1::kWM_Frozen:
    break;
  default:
    return nullptr;
  }
  return node != nullptr ? node : mNormalModel.get();
}

void CModelDataMP1::SetupCamera(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& a,
                                const CVector3f& b) const {
  if (mNormalModel) {
    mNormalModel->QueueCamera(state, projection, a, b);
  } else if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(NModelDataMP1::kWM_Normal)) {
    proxy->QueueCamera(state, projection, a, b);
  }
}

CSkinnedModelSceneNodeProxyMP1* CModelDataMP1::PickAnimatedModelProxy(EWhichModel which) const {
  return mAnimData.get() != nullptr ? mAnimData->PickRenderProxy(CAnimDataMP1::EWhichModel(which)) : nullptr;
}

void CModelDataMP1::Render(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                           const CModelFlagsMPT& flags, const SCameraData* camera) const {
  if (mScale.GetX() == 0.f && mScale.GetY() == 0.f && mScale.GetZ() == 0.f) {
    return;
  }
  if (which == NModelDataMP1::kWM_ThermalHot) {
    SModelThermalParams params = SModelThermalParams::DefaultOverride();
    if (mSortThermal) {
      params.mHeat = flags.GetColor().GetAlpha();
    }
    RenderThermal(state, xf, params, flags);
    return;
  }
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    PreRenderCharacter(placed);
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->SetTransform(placed);
      if (flags.GetColor().GetAlpha() >= 1.f && !x20_0_) {
        if (camera != nullptr && int(flags.GetTrans()) <= CModelFlagsMPT::kT_Darken) {
          proxy->QueueRenderDefault_UnsortedWithProj(state, camera->mProjection, camera->x40_, camera->x4c_, flags);
        } else {
          proxy->QueueRenderDefault_Unsorted(state, flags);
        }
      }
      if (camera != nullptr) {
        proxy->QueueRenderDefault_SortedWithProj(state, camera->mProjection, camera->x40_, camera->x4c_, flags);
      } else {
        proxy->QueueRenderDefault_Sorted(state, flags);
      }
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    if (!x20_0_) {
      if (camera != nullptr) {
        node->QueueRenderDefault_UnsortedWithProj(state, camera->mProjection, camera->x40_, camera->x4c_, flags);
      } else if (x20_2_) {
        node->QueueRenderDecal_Unsorted(state, flags);
      } else {
        node->QueueRenderDefault_Unsorted(state, flags);
      }
    }
    if (camera != nullptr) {
      node->QueueRenderDefault_SortedWithProj(state, camera->mProjection, camera->x40_, camera->x4c_, flags);
    } else if (x20_2_) {
      node->QueueRenderDecal_Sorted(state, flags);
    } else {
      node->QueueRenderDefault_Sorted(state, flags);
    }
  }
  x20_0_ = false;
}

void CModelDataMP1::RenderThermal(CGameRenderCommandState& state, const CTransform4f& xf,
                                  const SModelThermalParams& params, const CModelFlagsMPT& flags) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(NModelDataMP1::kWM_ThermalHot)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderThermal(state, params, flags);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(NModelDataMP1::kWM_ThermalHot)) {
    node->SetTransform(placed);
    node->QueueRenderThermal(state, params, flags);
  }
  PreRenderCharacter(placed);
}

void CModelDataMP1::RenderFaceReflection(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                                         const CModelFlagsMPT& flags, const SCameraData* camera) const {
  const bool visible = mScale.GetX() != 0.f || mScale.GetY() != 0.f || mScale.GetZ() != 0.f;
  if (camera == nullptr || !visible) {
    return;
  }
  if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
    const CTransform4f placed = xf * CTransform4f::Scale(mScale);
    PreRenderCharacter(placed);
    proxy->SetTransform(placed);
    proxy->QueueRenderHUD_FaceReflection(state, camera->mProjection, camera->x40_, camera->x4c_, flags);
  }
}

void CModelDataMP1::RenderUnsortedParts(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                                        const CModelFlagsMPT& flags) const {
  if (mScale.GetX() == 0.f && mScale.GetY() == 0.f && mScale.GetZ() == 0.f) {
    return;
  }
  if ((which == NModelDataMP1::kWM_ThermalHot && mSortThermal) || mAnimData.get() != nullptr || !mNormalModel ||
      int(flags.GetTrans()) > CModelFlagsMPT::kT_Darken) {
    x20_0_ = false;
    return;
  }
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    if (x20_2_) {
      node->QueueRenderDecal_Unsorted(state, flags);
    } else {
      node->QueueRenderDefault_Unsorted(state, flags);
    }
  }
  x20_0_ = true;
  PreRenderCharacter(placed);
}

void CModelDataMP1::RenderThermal(CGameRenderCommandState& state, const CTransform4f& xf, const CColor4f& a,
                                  const CColor4f& b, const CModelFlagsMPT& flags) const {
  SModelThermalParams params = SModelThermalParams::DefaultOverride();
  params.mHeat = a.GetRed();
  params.mBias = b.GetRed();
  RenderThermal(state, xf, params, flags);
}

void CModelDataMP1::RenderXRay(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                               const CColor4f& color) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  GetBounds(placed); // as in the game: nobody looks at it
  if (mAnimData.get() != nullptr) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderXRay(state, color);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    node->QueueRenderXRay(state, color);
  }
  PreRenderCharacter(placed);
}

CAABox CModelDataMP1::GetBounds(const CTransform4f& xf) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mBounds.valid()) {
    return mBounds->GetTransformedAABox(placed);
  }
  if (mAnimData.get() != nullptr) {
    return mAnimData->GetBoundingBox(placed);
  }
  return CAABox(GetScale() * -0.5f, GetScale() * 0.5f).GetTransformedAABox(xf);
}

void CModelDataMP1::RenderXRay(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
                               const CColor4f& color) const {
  RenderXRay(state, GetRenderingModel(mgr), xf, color);
}

CModelDataMP1::EWhichModel CModelDataMP1::GetRenderingModel(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (logic.GetPlayerState()->GetActiveVisor(mgr)) {
  case CPlayerStateMP1::kPV_XRay:
    return NModelDataMP1::kWM_XRay;
  case CPlayerStateMP1::kPV_Thermal:
    return logic.GetThermalFlag() == 1 ? NModelDataMP1::kWM_Thermal : NModelDataMP1::kWM_ThermalHot;
  default:
    return NModelDataMP1::kWM_Normal;
  }
}

void CModelDataMP1::RenderAshy(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                               const CColor4f& color, float a, const CVector3f& b, bool c,
                               NCustomRender::EAshType type) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  GetBounds(placed);
  if (mAnimData.get() != nullptr) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderAshy(state, color, a, b, c, type);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    node->QueueRenderAshy(state, color, a, b, c, type);
  }
  PreRenderCharacter(placed);
}

void CModelDataMP1::RenderAshy(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
                               const CColor4f& color, float a, const CVector3f& b, bool c,
                               NCustomRender::EAshType type) const {
  RenderAshy(state, GetRenderingModel(mgr), xf, color, a, b, c, type);
}

void CModelDataMP1::RenderIcy(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                              const CVector3f& a, float b, float c) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    // The model for the X-ray visor doesn't freeze.
    const EWhichModel shown = which == NModelDataMP1::kWM_XRay ? NModelDataMP1::kWM_Normal : which;
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(shown)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderIcy(state, a, b, c);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    node->QueueRenderIcy(state, a, b, c);
  }
  PreRenderCharacter(placed);
}

void CModelDataMP1::RenderIcy(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
                              const CVector3f& a, float b, float c) const {
  RenderIcy(state, GetRenderingModel(mgr), xf, a, b, c);
}

void CModelDataMP1::RenderSolid(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf, bool a,
                                const CModelFlagsMPT& flags) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderSolid(state, flags, a);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    node->QueueRenderSolid(state, flags, a);
  }
  PreRenderCharacter(placed);
}

void CModelDataMP1::RenderGun(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                              const SGunRenderParams& params, const CModelFlagsMPT& flags) const {
  if (mAnimData.get() == nullptr) {
    return;
  }
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  PreRenderCharacter(placed);
  if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
    proxy->SetTransform(placed);
    if (which == NModelDataMP1::kWM_ThermalHot && mSortThermal) {
      proxy->QueueRenderGunThermal(state, params, flags);
    } else {
      proxy->QueueRenderGun(state, params, flags);
    }
  }
}

void CModelDataMP1::RenderPauseScreenModel(CGameRenderCommandState& state, const CObjectId& model,
                                           const CTransform4f& xf, const CModelFlagsMPT& a, const CModelFlagsMPT& b,
                                           bool c) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    if (c) {
      PreRenderCharacter(placed);
    }
    if (CSkinnedModelSceneNodeProxyMP1* proxy = mAnimData->PickRenderProxy(model)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderPauseScreenModel(state, a, b);
    }
  } else if (mNormalModel) {
    mNormalModel->SetTransform(placed);
    mNormalModel->QueueRenderPauseScreenModel(state, a, b);
  }
}

void CModelDataMP1::RenderPauseScreenModel(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                                           const CModelFlagsMPT& a, const CModelFlagsMPT& b) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    PreRenderCharacter(placed);
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderPauseScreenModel(state, a, b);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    node->QueueRenderPauseScreenModel(state, a, b);
  }
}

void CModelDataMP1::RenderSilhouette(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                                     NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags) const {
  if (mAnimData.get() != nullptr) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->QueueRenderSilhouette(state, type, flags);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->QueueRenderSilhouette(state, type, flags);
  }
}

void CModelDataMP1::RenderSilhouette(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                                     NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags,
                                     float a) const {
  if (mAnimData.get() != nullptr) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->QueueRenderSilhouette(state, type, flags, a);
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->QueueRenderSilhouette(state, type, flags, a);
  }
}

void CModelDataMP1::RenderSilhouette(CGameRenderCommandState& state, const CObjectId& model, const CTransform4f& xf,
                                     NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    PreRenderCharacter(placed);
    if (CSkinnedModelSceneNodeProxyMP1* proxy = mAnimData->PickRenderProxy(model)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderSilhouette(state, type, flags);
    }
  } else if (mNormalModel) {
    mNormalModel->SetTransform(placed);
    mNormalModel->QueueRenderSilhouette(state, type, flags);
  }
}

void CModelDataMP1::RenderSilhouette(CGameRenderCommandState& state, const CObjectId& model, const CTransform4f& xf,
                                     NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags,
                                     float a) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    PreRenderCharacter(placed);
    if (CSkinnedModelSceneNodeProxyMP1* proxy = mAnimData->PickRenderProxy(model)) {
      proxy->SetTransform(placed);
      proxy->QueueRenderSilhouette(state, type, flags, a);
    }
  } else if (mNormalModel) {
    mNormalModel->SetTransform(placed);
    mNormalModel->QueueRenderSilhouette(state, type, flags, a);
  }
}

void CModelDataMP1::RenderMultipleModelFlags(CGameRenderCommandState& state, EWhichModel which, const CTransform4f& xf,
                                             const CModelFlagsMPT* flags, int count) const {
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mAnimData.get() != nullptr) {
    if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
      proxy->SetTransform(placed);
      for (int i = 0; i < count; ++i) {
        proxy->QueueRenderDefault_Unsorted(state, flags[i]);
        proxy->QueueRenderDefault_Sorted(state, flags[i]);
      }
    }
  } else if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    node->SetTransform(placed);
    for (int i = 0; i < count; ++i) {
      if (x20_2_) {
        node->QueueRenderDecal_Unsorted(state, flags[i]);
        node->QueueRenderDecal_Sorted(state, flags[i]);
      } else {
        node->QueueRenderDefault_Unsorted(state, flags[i]);
        node->QueueRenderDefault_Sorted(state, flags[i]);
      }
    }
  }
  PreRenderCharacter(placed);
}

bool CModelDataMP1::IsInFrustum(const CTransform4f& xf, const CFrustumPlanes& planes) const {
  return !HasModel() || planes.BoxInFrustumPlanes(GetBounds(xf));
}

bool CModelDataMP1::IsAnimating() const { return mAnimData.get() != nullptr && mAnimData->IsAnimating(); }

CAdvancementDeltas CModelDataMP1::AdvanceAnimation(float dt, const CStateManager& mgr, CGameArea& area) {
  if (mAnimData.get() != nullptr) {
    return mAnimData->Advance(dt, mgr, &area.Random());
  }
  return CAdvancementDeltas(CVector3f(0.f, 0.f, 0.f), CQuaternion(1.f, 0.f, 0.f, 0.f));
}

CAdvancementDeltas CModelDataMP1::AdvanceAnimation(float dt, const CStateManager& mgr, CRandom16& random) {
  if (mAnimData.get() != nullptr) {
    return mAnimData->Advance(dt, mgr, &random);
  }
  return CAdvancementDeltas(CVector3f(0.f, 0.f, 0.f), CQuaternion(1.f, 0.f, 0.f, 0.f));
}

void CModelDataMP1::SetEntityScale(const CScale3f& scale, CEntityGOC& entity) {
  if (!close_enough(scale, mScale, 0.0001f)) {
    mScale = scale;
    entity.SetScale(scale.AsVector());
  }
}

CTransform4f CModelDataMP1::GetLocatorTransform(int node) const {
  if (mAnimData.get() != nullptr) {
    return mAnimData->GetLocatorTransform(node);
  }
  return CTransform4f::skIdentity;
}

CTransform4f CModelDataMP1::GetLocatorTransform(const rstl::string& name) const {
  if (mAnimData.get() != nullptr) {
    return mAnimData->GetLocatorTransform(name);
  }
  return CTransform4f::skIdentity;
}

CTransform4f CModelDataMP1::GetScaledLocatorTransform(int node) const {
  CTransform4f xf = GetLocatorTransform(node);
  xf.SetTranslation(CVector3f::ByElementMultiply(xf.GetTranslation(), GetScale()));
  return xf;
}

CTransform4f CModelDataMP1::GetScaledLocatorTransform(const rstl::string& name) const {
  CTransform4f xf = GetLocatorTransform(name);
  xf.SetTranslation(CVector3f::ByElementMultiply(xf.GetTranslation(), GetScale()));
  return xf;
}

CAABox CModelDataMP1::GetBounds() const {
  if (mBounds.valid()) {
    return mBounds->GetTransformedAABox(CTransform4f::Scale(mScale));
  }
  if (mAnimData.get() != nullptr) {
    return mAnimData->GetBoundingBox(CTransform4f::Scale(mScale));
  }
  return CAABox(GetScale() * -0.5f, GetScale() * 0.5f);
}

CAABox CModelDataMP1::GetBoundsWS(const CTransform4f& xf) const {
  if (mAnimData.get() != nullptr) {
    return mAnimData->GetBoundsWS();
  }
  const CTransform4f placed = xf * CTransform4f::Scale(mScale);
  if (mBounds.valid()) {
    return mBounds->GetTransformedAABox(placed);
  }
  return CAABox(GetScale() * -0.5f, GetScale() * 0.5f).GetTransformedAABox(placed);
}

void CModelDataMP1::DisableLooping() {
  if (mAnimData.get() != nullptr) {
    mAnimData->DisableLooping();
  }
}

float CModelDataMP1::GetAnimationDuration(int anim) const {
  return mAnimData.get() != nullptr ? mAnimData->GetAnimationDuration(anim) : 0.f;
}

bool CModelDataMP1::GetIsLoop() const { return mAnimData.get() != nullptr ? mAnimData->GetIsLoop() : false; }

void CModelDataMP1::SetActive(bool active) {
  if (mAnimData.get() != nullptr && mAnimData->GetChar() != nullptr) {
    mAnimData->GetChar()->SetActive(active, CChar::kCE_Yes);
  }
  for (int i = NModelDataMP1::kWM_Normal; i <= NModelDataMP1::kWM_Frozen; ++i) {
    if (CModelSceneNodeProxyMP1* node = PickStaticModelProxy(EWhichModel(i))) {
      node->SetActive(active);
    }
  }
}

void CModelDataMP1::StopLoopedSounds() {
  if (mAnimData.get() != nullptr && mAnimData->GetChar() != nullptr) {
    mAnimData->GetChar()->StopAllLoopedSounds();
  }
}

bool CModelDataMP1::IsDefinitelyOpaque(EWhichModel which) const {
  if (mLighting.GetColor().GetAlpha() < 1.f) {
    return false;
  }
  if (const CModelSceneNodeProxyMP1* node = PickStaticModelProxy(which)) {
    return !node->HasTransparentParts();
  }
  if (const CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
    return !proxy->HasTransparentParts();
  }
  return false;
}

void CModelDataMP1::SetInfraModel(CGameObjectComponent& owner, const TModelIds& ids) {
  if (ids.first != CObjectId::Invalid()) {
    if (mAnimData.get() != nullptr && ids.second != CObjectId::Invalid()) {
      mAnimData->SetInfraModel(ids.second);
    } else {
      const CEntityGOC* entity = owner.EntityGOC();
      IObjectStore* store = gpResourceStore;
      const CGameArea* area = entity->GetArea();
      if (!mBounds.valid()) {
        mBounds = NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*store, ids.first, entity->GetAreaAssetId());
      } else {
        const CAABox& bounds =
            NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*store, ids.first, entity->GetAreaAssetId());
        mBounds->AccumulateBounds(bounds.GetMinPoint());
        mBounds->AccumulateBounds(bounds.GetMaxPoint());
      }
      mInfraModel = make_node(&owner, ids.first, entity->GetAreaAssetId(), ScaledTransformOf(*entity),
                              area->GetSceneProxy(), gpResourceStore, mLighting, "");
      mInfraModel->Set92(10);
    }
  }
}

void CModelDataMP1::SetXRayModel(CGameObjectComponent& owner, const TModelIds& ids) {
  if (mAnimData.get() != nullptr) {
    if (ids.second != CObjectId::Invalid()) {
      mAnimData->SetXRayModel(ids.second);
    }
  } else if (ids.first != CObjectId::Invalid() && gpResourceFactory->GetTypeById(ids.first) != '----') {
    const CEntityGOC* entity = owner.EntityGOC();
    IObjectStore* store = gpResourceStore;
    const CGameArea* area = entity->GetArea();
    if (!mBounds.valid()) {
      mBounds = NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*store, ids.first, entity->GetAreaAssetId());
    } else {
      const CAABox& bounds =
          NRenderSceneNodeProxyUtil::get_local_model_render_bounds(*store, ids.first, entity->GetAreaAssetId());
      mBounds->AccumulateBounds(bounds.GetMinPoint());
      mBounds->AccumulateBounds(bounds.GetMaxPoint());
    }
    mXRayModel = make_node(&owner, ids.first, entity->GetAreaAssetId(), ScaledTransformOf(*entity),
                           area->GetSceneProxy(), gpResourceStore, mLighting, "");
    mXRayModel->Set92(10);
  }
}

void CModelDataMP1::SetFrozenModel(CGameObjectComponent& owner, const CObjectId& id) {
  if (mAnimData.get() != nullptr && id != CObjectId::Invalid()) {
    mAnimData->SetFrozenModel(id);
  }
}

bool CModelDataMP1::HasCustomModel(EWhichModel which) const {
  if (mAnimData.get() != nullptr) {
    return mAnimData->HasModelType(CAnimDataMP1::EWhichModel(which));
  }
  return PickStaticModelProxy(which) != nullptr;
}

void CModelDataMP1::SetReceiveDecals(bool receive) {
  SetDrawFlagOnStaticModel(EDrawFlag(3), receive, TWhichModels(uchar(0xff)));
}

// Only the models that are seen without a visor.
static const TWhichModels skShadowModels(uchar(1 << NModelDataMP1::kWM_Normal | 1 << NModelDataMP1::kWM_Frozen));

void CModelDataMP1::SetReceiveShadowDecals(bool receive) {
  SetDrawFlagOnStaticModel(EDrawFlag(4), receive, skShadowModels);
}

void CModelDataMP1::SetReceiveShadowDynamicDecals(bool receive) {
  SetDrawFlagOnStaticModel(EDrawFlag(6), receive, skShadowModels);
}

void CModelDataMP1::SetReceiveWeaponDecals(bool receive) {
  SetDrawFlagOnStaticModel(EDrawFlag(5), receive, TWhichModels(uchar(0xff)));
}

void CModelDataMP1::SetGroundConformingParams(const SModelGroundConformingParams& params) {
  if (mNormalModel) {
    mNormalModel->UpdateGroundConformingParams(params);
  }
}

void CModelDataMP1::RequestSkinnedModelSurfaceData(EWhichModel which, NModelSurfaceDataMPT::EGenerationState state) {
  if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
    proxy->RequestSurfaceData(state);
  }
}

bool CModelDataMP1::HasSkinnedModelSurfaceData(EWhichModel which) {
  if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
    return proxy->SurfaceData().get() != nullptr;
  }
  return false;
}

rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > CModelDataMP1::SkinnedModelSurfaceData(EWhichModel which) {
  if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
    if (proxy->SurfaceData().get() != nullptr) {
      return proxy->SurfaceData();
    }
  }
  return rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT >();
}

void CModelDataMP1::Render(CGameRenderCommandState& state, const CStateManager& mgr, const CTransform4f& xf,
                           const CModelFlagsMPT& flags, const SCameraData* camera) const {
  Render(state, GetRenderingModel(mgr), xf, flags, camera);
}

void CModelDataMP1::RenderUnsortedParts(CGameRenderCommandState& state, const CStateManager& mgr,
                                        const CTransform4f& xf, const CModelFlagsMPT& flags) const {
  RenderUnsortedParts(state, GetRenderingModel(mgr), xf, flags);
}

void CModelDataMP1::SetCurrentAreaId(const CStateManager& mgr, TAreaId id) {
  if (mAreaId == id) {
    return;
  }
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(id);
  if (area) {
    if (area->GetSceneProxy()) {
      mAreaId = id;
      mGroupId = area->GetSceneProxy()->GetGroupId();
      CModelSceneNodeProxyMP1* const models[] = {mNormalModel.get(), mXRayModel.get(), mInfraModel.get()};
      for (CModelSceneNodeProxyMP1* model : models) {
        if (model != nullptr) {
          model->SetGroupId(mGroupId);
        }
      }
      if (mAnimData.get() != nullptr) {
        mAnimData->SetSceneGroupId(mGroupId);
      }
    }
    if (mAnimData.get() != nullptr && mAnimData->GetChar() != nullptr) {
      mAnimData->GetChar()->SetOwnerEntityAreaAssetId(area->GetAssetId());
    }
  }
}

uchar CModelDataMP1::GetGroupId() const { return mGroupId; }

rstl::optional_object< NModelDataMP1::SMaterialVariableInfo >
CModelDataMP1::QueryModelMaterialVariableInfo(const NMaterialInstance::CVariableBindingKey& key,
                                              const CGameObjectComponent* component) const {
  NCustomMaterial::EDataType type = NCustomMaterial::EDataType(0);
  uint models = 0;
  for (int i = NModelDataMP1::kWM_Normal; i <= NModelDataMP1::kWM_Frozen; ++i) {
    const NMaterialInstance::CVariableDesc* desc = nullptr;
    if (mAnimData.get() != nullptr) {
      if (const CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(EWhichModel(i))) {
        desc = proxy->GetMaterialVariableDesc(key);
      }
    } else if (const CModelSceneNodeProxyMP1* node = PickStaticModelProxy(EWhichModel(i))) {
      desc = node->GetMaterialVariableDesc(key);
    }
    if (desc != nullptr) {
      if (models != 0 && desc->GetType() != type) {
        return rstl::optional_object< NModelDataMP1::SMaterialVariableInfo >();
      }
      type = desc->GetType();
      models |= 1u << i;
    }
  }
  if (models == 0) {
    return rstl::optional_object< NModelDataMP1::SMaterialVariableInfo >();
  }
  return NModelDataMP1::SMaterialVariableInfo(type, TWhichModels(uchar(models)));
}

void CModelDataMP1::OverrideLightProbeWorldPositionEvaluation(const rstl::optional_object< CVector3f >& pos,
                                                              EWhichModel which) {
  if (CSkinnedModelSceneNodeProxyMP1* proxy = PickAnimatedModelProxy(which)) {
    proxy->SetLightProbeEvaluationWorldPosition(pos);
  }
}

void CModelDataMP1::PauseAnimatedUV() {
  if (mNormalModel && mNormalModel->HasAnimUv()) {
    mNormalModel->SetAnimUvRate(mUvRatePaused);
  }
}

void CModelDataMP1::UnpauseAnimatedUV() {
  if (mNormalModel && mNormalModel->HasAnimUv()) {
    mNormalModel->SetAnimUvRate(mUvRate);
  }
}
