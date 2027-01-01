#include "MetroidPrime/CSimpleShadowMP1.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/COBBox.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/SShadowDecalInfo.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"

#include <float.h>

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/SShadowDecalInfo.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IFactory.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"

static const CCollisionFilterList skGroundFilters(0x12);
static const CCollisionFilterList skNoGroundFilters(1);
static const CMaterialListMP1 skInvalidMaterials(kMT_Character);

namespace NSimpleShadow {
uint default_shadow_map_resolution() { return 256; }

float default_shadow_strength() { return 0.7f; }

float default_shadow_depth_bias_push_meters() { return -0.015f; }

const CMaterialListMP1& get_invalid_materials() { return skInvalidMaterials; }

void setup_for_anchor_sampled_mode(CSimpleShadowMP1& shadow, float above, float below, float fadeOffset) {
  shadow.SetMode(kM_SampledAnchor);
  shadow.SetFadeOutStartPercentFromTop((above + fadeOffset) / (above - below));
  const CVector2f offsets(above, below);
  shadow.SetExplicitHeightOffsets(&offsets);
}
} // namespace NSimpleShadow

void CSimpleShadowMP1::SetMode(NSimpleShadow::EMode mode) { mMode = mode; }

void CSimpleShadowMP1::SetFadeOutStartPercentFromTop(float percent) {
  mFadeOutStart = percent;
  if (mProxy.get() != nullptr) {
    mProxy->SetFadeOutStartPercentFromTop(percent);
  }
}

void CSimpleShadowMP1::SetExplicitHeightOffsets(const CVector2f* offsets) {
  if (offsets != nullptr) {
    mHeightOffsets = *offsets;
  } else {
    mHeightOffsets.clear();
  }
}

namespace NSimpleShadow {
NCustomRender::SShadowMapLodParams resolve_global_shadow_map_lod_params() {
  const NCustomRender::SShadowMapLodParams params = {0xff, 0, 0xff};
  return params;
}
} // namespace NSimpleShadow

CSimpleShadowMP1::CSimpleShadowMP1(NSimpleShadow::EDecalMode mode, uint resolution, float userScale, float userAlpha,
                                   float maxObjectHeight)
: mMode(NSimpleShadow::kM_Sampled)
, mDecalMode(mode)
, mResolution(resolution)
, mUserScale(userScale)
, mScale(1.f)
, mUserAlpha(userAlpha)
, mFadeOutStart(0.5f)
, mLodParams{0, 0, 0xff}
, mAlpha(1.f)
, mMaxObjectHeight(maxObjectHeight)
, mDepthBiasPush(-0.015f)
, mSamples()
, mBounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f))
, mValid(false)
, mAutoResize(true)
, mHasScale(false)
, mIgnoreHeightOpacity(false) {}

CSimpleShadowMP1::~CSimpleShadowMP1() {}

void CSimpleShadowMP1::SetDecalMode(NSimpleShadow::EDecalMode mode) { mDecalMode = mode; }

void CSimpleShadowMP1::SetIsAutoResize(bool resize) { mAutoResize = resize; }

void CSimpleShadowMP1::SetUserScale(float scale) { mUserScale = scale; }

void CSimpleShadowMP1::SetUserAlpha(float alpha) {
  mUserAlpha = alpha;
  if (mProxy.get() != nullptr) {
    mProxy->SetShadowAlpha(mAlpha * alpha);
  }
}

void CSimpleShadowMP1::SetDepthBiasPushMeters(float push) {
  mDepthBiasPush = push;
  if (mProxy.get() != nullptr) {
    mProxy->SetDepthBiasPushMeters(push);
  }
}

void CSimpleShadowMP1::SetLodParams(const NCustomRender::SShadowMapLodParams& params) {
  mLodParams = params;
  if (mProxy.get() != nullptr) {
    mProxy->SetLodParams(mLodParams);
  }
}

void CSimpleShadowMP1::SetMaxObjectHeight(float height) { mMaxObjectHeight = height; }

void CSimpleShadowMP1::SetIgnoreHeightOpacity(bool ignore) { mIgnoreHeightOpacity = ignore; }

void CSimpleShadowMP1::SetOverrideCasterBounds(const CAABox* bounds) {
  if (bounds != nullptr) {
    mOverrideBounds = *bounds;
  } else {
    mOverrideBounds.clear();
  }
}

void CSimpleShadowMP1::SetOverrideLocalAnchorSamplePoint(const CVector3f* point) {
  if (point != nullptr) {
    mOverrideSamplePoint = *point;
  } else {
    mOverrideSamplePoint.clear();
  }
}

void CSimpleShadowMP1::Calculate(const CGameObjectComponent& component, const CModelDataMP1& model,
                                 const CTransform4f& xf, const CStateManager& mgr, bool a, bool b) {
  const NSimpleShadow::SModelInfo info(&model, xf);
  Calculate(component, rstl::memory_array< const NSimpleShadow::SModelInfo >(&info, 1), mgr, a, b);
}

void CSimpleShadowMP1::Calculate(const CGameObjectComponent& component,
                                 const rstl::memory_array< const NSimpleShadow::SModelInfo >& models,
                                 const CStateManager& mgr, bool a, bool b) {
  if (models.size() == 0) {
    return;
  }
  TCasters casters;
  for (const NSimpleShadow::SModelInfo& info : models) {
    const CSceneNodeProxy* const proxy = info.mModel->GetSceneNodeProxy(NModelDataMP1::kWM_Normal);
    if (proxy == nullptr) {
      return;
    }
    casters.push_back(proxy->GetNode());
  }
  CAABox localBounds = CAABox::skInvertedBox;
  CAABox worldBounds = CAABox::skInvertedBox;
  if (mOverrideBounds.valid()) {
    localBounds = *mOverrideBounds;
    worldBounds = localBounds.GetTranslatedAABox(models[0].mTransform.GetTranslation());
  } else {
    for (const NSimpleShadow::SModelInfo& info : models) {
      const CAABox local = info.mModel->GetBounds();
      localBounds.AccumulateBounds(local.GetMinPoint());
      localBounds.AccumulateBounds(local.GetMaxPoint());
      const CAABox world = info.mModel->GetBoundsWS(info.mTransform);
      worldBounds.AccumulateBounds(world.GetMinPoint());
      worldBounds.AccumulateBounds(world.GetMaxPoint());
    }
  }
  const CVector3f worldSize = worldBounds.GetMaxPoint() - worldBounds.GetMinPoint();
  if (__builtin_fabsf(worldSize.GetX()) < 1e-05f || __builtin_fabsf(worldSize.GetZ()) < 1e-05f) {
    mValid = false;
    return;
  }
  if (mAutoResize || !mHasScale) {
    mScale = CMath::SqrtF(worldSize.GetX() * worldSize.GetX() + worldSize.GetZ() * worldSize.GetZ()) * 0.5f;
    mHasScale = true;
  }
  CTransform4f xf = CTransform4f::skIdentity;
  CVector3f center(0.f, 0.f, 0.f);
  const CTransform4f* const modelXf =
      models.size() <= 1 && !models[0].mModel->HasAnimation() ? &models[0].mTransform : nullptr;
  CVector3f extents;
  if (modelXf != nullptr && __builtin_fabsf(modelXf->GetColumn(1).AsNormalizedOrZero().GetY() - 1.f) < 0.05f) {
    center = *modelXf * localBounds.GetCenterPoint();
    const CVector3f size = localBounds.GetMaxPoint() - localBounds.GetMinPoint();
    extents = CVector3f(size.GetX() * 0.5f, size.GetZ() * 0.5f, size.GetY() * 0.5f);
    xf = CTransform4f::LookAt(center, center + CVector3f::skDownVector, modelXf->GetColumn(2), 1.9073486e-06f);
  } else {
    center = worldBounds.GetCenterPoint();
    const CVector3f size = worldBounds.GetMaxPoint() - worldBounds.GetMinPoint();
    extents = CVector3f(size.GetX() * 0.5f, size.GetZ() * 0.5f, size.GetY() * 0.5f);
    xf = CTransform4f::LookAt(center, center + CVector3f::skDownVector, CVector3f::skForwardVector, 1.9073486e-06f);
  }
  const COBBox box(xf, extents);
  const CAABox bounds = worldBounds;
  switch (mMode) {
  case NSimpleShadow::kM_Sampled:
    UpdateShadowSampled(rstl::move(casters), component, worldBounds, box, bounds, mgr, a, b);
    break;
  case NSimpleShadow::kM_ExplicitHeight:
    if (mHeightOffsets->GetX() <= mHeightOffsets->GetY()) {
      break;
    }
    UpdateShadowExplicitHeight(rstl::move(casters), component, worldBounds, box, bounds, a, b);
    break;
  case NSimpleShadow::kM_SampledAnchor:
    if (mHeightOffsets->GetX() <= mHeightOffsets->GetY()) {
      break;
    }
    UpdateShadowSampledAnchorForExplicitHeight(rstl::move(casters), component, worldBounds, box, bounds, mgr, a, b);
    break;
  }
}

static void create_proxy(rstl::single_ptr< CShadowDecalSceneNodeProxy, NSceneNodeProxy::graveyard_traits >& proxy,
                         const CGameObjectComponent& component, uint resolution) {
  if (proxy.get() != nullptr) {
    return;
  }
  rstl::optional_object< CObjectTag > blobMaterial;
  {
    SLdrRenderLooseDataMP1 data;
    if (NRenderLooseDataMP1::load_render_data(data, *gpResourceFactory, *gpResourceStore)) {
      const CObjectTag tag =
          NTextureFormat::build_texture_tag(data.mShadowDecalLooseData.x0_, component.EntityGOC()->GetAreaAssetId());
      if (gpResourceFactory->CanBuild(tag)) {
        blobMaterial = tag;
      }
    }
  }
  proxy.reset(
      CShadowDecalSceneNodeProxy::Build(component.EntityGOC()->GetArea()->GetSceneProxy(), true, 0,
                                        CShadowDecalSceneNodeCreateData(CContextSceneNodeCreateData(""), blobMaterial,
                                                                        gpResourceStore->GetStoreId(), resolution)));
}

static inline EShadowDecalMode get_mode(NSimpleShadow::EDecalMode mode) {
  return mode != NSimpleShadow::kDM_Unknown0 ? kSDM_Unknown1 : kSDM_Unknown0;
}

inline bool CSimpleShadowMP1::HasSamples() const {
  for (const rstl::optional_object< float >& height : mSamples.mHeights) {
    if (height.valid()) {
      return true;
    }
  }
  return false;
}

static const signed char skSampleOrder[8] = {0, 1, 0, 2, 0, 3, 0, 4};

void CSimpleShadowMP1::UpdateShadowSampled(TCasters&& casters, const CGameObjectComponent& component, const CAABox& a,
                                           const COBBox& b, const CAABox& c, const CStateManager& mgr, bool d, bool e) {
  const CVector3f top = a.GetCenterTop();
  if (mValid && !GetMaxShadowBox(c).DoBoundsOverlap(mBounds)) {
    for (rstl::optional_object< float >& height : mSamples.mHeights) {
      height.clear();
    }
    mSamples.mFilterBits = 0;
    mValid = false;
  }
  const int sample = skSampleOrder[mSamples.mNext];
  CVector3f start = top;
  switch (sample) {
  case 1:
    start.SetX(a.GetMinPoint().GetX());
    start.SetZ(a.GetMinPoint().GetZ());
    break;
  case 2:
    start.SetX(a.GetMinPoint().GetX());
    start.SetZ(a.GetMaxPoint().GetZ());
    break;
  case 3:
    start.SetX(a.GetMaxPoint().GetX());
    start.SetZ(a.GetMinPoint().GetZ());
    break;
  case 4:
    start.SetX(a.GetMaxPoint().GetX());
    start.SetZ(a.GetMaxPoint().GetZ());
    break;
  }
  const CFixedLengthRay ray(start, AsUnitVector(CVector3f::skDownVector), mMaxObjectHeight);
  NPhysicsCollision::SRayResult result;
  NPhysicsTypes::CPhysicsNearList nearList;
  const CIncludeExcludeCollisionFilter groundFilter((CIncludeCollisionFilter(skGroundFilters)),
                                                    CExcludeCollisionFilter(skNoGroundFilters));
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), ray, kInvalidPhysicsObjectId, groundFilter, nearList);
  const CExcludeCollisionFilter filter(CCollisionFilterList(0x1000));
  if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), nearList, ray, filter, result) !=
      NCollisionRayCast::kRR_Miss) {
    mSamples.mHeights[sample] = result.mDistance * ray.GetDirection().GetY() + ray.GetStart().GetY();
    mSamples.mFilterBits =
        (mSamples.mFilterBits & ~(1 << sample)) | (((result.mMaterial.GetFilters() >> 1) & 1) << sample);
    create_proxy(mProxy, component, mResolution);
    if (mIgnoreHeightOpacity) {
      mAlpha = 1.f;
    } else {
      for (const rstl::optional_object< float >& height : mSamples.mHeights) {
        if (height.valid()) {
          mAlpha = CMath::FastMin(CMath::FastMax(1.f - (start.GetY() - *height) / mMaxObjectHeight, 0.f), 1.f);
          break;
        }
      }
    }
    COBBox box(CTransform4f::skIdentity, CVector3f::skOneVector);
    float lowest = FLT_MAX;
    float highest = -FLT_MAX;
    for (const rstl::optional_object< float >& height : mSamples.mHeights) {
      if (height.valid()) {
        lowest = rstl::min_val(*height, lowest);
        highest = rstl::max_val(*height, highest);
      }
    }
    lowest -= 0.25f;
    highest += 0.25f;
    const CVector3f center(top.GetX(), (highest + lowest) * 0.5f, top.GetZ());
    const float halfHeight = CMath::NeonMax((highest - lowest) * 0.5f, 0.5f);
    const CTransform4f xf =
        CTransform4f::LookAt(CVector3f::skZeroVector, CVector3f::skUpVector, CVector3f::skUpVector, 1.9073486e-06f)
            .WithTranslation(center);
    const float radius = mScale * mUserScale;
    box = COBBox(xf, CVector3f(radius, radius, halfHeight));
    mProxy->SetShadowInfo(SShadowDecalInfo(get_mode(mDecalMode), box, mAlpha * mUserAlpha, 0.f, mDepthBiasPush,
                                           mLodParams, rstl::move(casters), c, b, 1.f, d, e,
                                           mSamples.mFilterBits != 0));
    mBounds = box.CalculateAABox();
  } else {
    mSamples.mHeights[sample].clear();
    mSamples.mFilterBits &= ~(1 << sample);
  }
  mValid = HasSamples();
  mSamples.mNext = (mSamples.mNext + 1) & 7;
}

// Between the two offsets from pos.
inline void CSimpleShadowMP1::SetShadowBelow(TCasters&& casters, const CGameObjectComponent& component,
                                             const CVector3f& pos, const CAABox& a, const COBBox& b, const CAABox& c,
                                             bool d, bool e) {
  const float high = pos.GetY() + mHeightOffsets->GetX();
  const float middle = (high + (pos.GetY() + mHeightOffsets->GetY())) * 0.5f;
  const CTransform4f xf = CTransform4f::FromColumns(CVector3f::skLeftVector, -CVector3f::skForwardVector,
                                                    CVector3f::skUpVector, CVector3f(pos.GetX(), middle, pos.GetZ()));
  const float scale = mUserScale * 0.5f;
  const COBBox box(xf, CVector3f(scale * (a.GetMaxPoint().GetX() - a.GetMinPoint().GetX()),
                                 scale * (a.GetMaxPoint().GetZ() - a.GetMinPoint().GetZ()), high - middle));
  mBounds = box.CalculateAABox();
  create_proxy(mProxy, component, mResolution);
  mProxy->SetShadowInfo(SShadowDecalInfo(get_mode(mDecalMode), box, mUserAlpha, mFadeOutStart, mDepthBiasPush,
                                         mLodParams, rstl::move(casters), c, b, 1.f, d, e, true));
}

void CSimpleShadowMP1::UpdateShadowExplicitHeight(TCasters&& casters, const CGameObjectComponent& component,
                                                  const CAABox& a, const COBBox& b, const CAABox& c, bool d, bool e) {
  SetShadowBelow(rstl::move(casters), component, a.GetCenterPoint(), a, b, c, d, e);
  mValid = true;
}

void CSimpleShadowMP1::UpdateShadowSampledAnchorForExplicitHeight(TCasters&& casters,
                                                                  const CGameObjectComponent& component,
                                                                  const CAABox& a, const COBBox& b, const CAABox& c,
                                                                  const CStateManager& mgr, bool d, bool e) {
  const CSphere sphere(mOverrideSamplePoint.valid()
                           ? component.EntityGOC()->Placement().mTransform * *mOverrideSamplePoint
                           : a.GetCenterPoint(),
                       0.25f);
  const CVector3f down = CVector3f::skDownVector;
  const CExcludeCollisionFilter materialFilter(CCollisionFilterList(0x4d));
  const CExcludeCollisionFilter filter(CCollisionFilterList(0x1000));
  TPhysicsObjectId ignored(0xffffffff);
  if (const IMP1EntityBaseGOC* const entity = TSmallListCast< IMP1EntityBaseGOC >::ToConstPtr(component)) {
    if (const CPhysicsActorMP1* const actor = TCastToConstPtr< CPhysicsActorMP1 >(entity->GetEntityMP1())) {
      ignored = actor->GetPhysicsObjectId();
    }
  }
  float distance = mMaxObjectHeight;
  CCollisionInfoList list;
  if (NPhysicsCollision::GetSweptCollision(*mgr.PhysicsWorld(), sphere, filter, materialFilter, ignored,
                                           CUnitVector3f(0.f, -1.f, 0.f), distance,
                                           list) != NCollisionRayCast::kRR_Miss) {
    SetShadowBelow(rstl::move(casters), component, sphere.GetCenter() + down * (distance + sphere.GetRadius()), a, b, c,
                   d, e);
    mValid = true;
  } else {
    mValid = false;
  }
}

void CSimpleShadowMP1::AddToRenderer(CGameRenderCommandState& state) const {
  if (mProxy.get() != nullptr) {
    state.AddShadowCommand(*mProxy);
  }
}

const CAABox& CSimpleShadowMP1::GetBounds() const { return mBounds; }

CAABox CSimpleShadowMP1::GetMaxShadowBox(const CAABox& bounds) const {
  const float radius = mScale * mUserScale;
  const CVector3f center = bounds.GetCenterPoint();
  CAABox box = bounds;
  box.AccumulateBounds(CVector3f(center.GetX() + radius, center.GetY() - mMaxObjectHeight, center.GetZ() + radius));
  box.AccumulateBounds(CVector3f(center.GetX() - radius, center.GetY() - mMaxObjectHeight, center.GetZ() - radius));
  return box;
}

bool CSimpleShadowMP1::Valid() const { return mValid; }
