#include "MetroidPrime/ScriptObjects/CFishCloudMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimRenderBounds.hpp"
#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/SModelThermalParams.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CTri.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NRenderThermalVisor.hpp"
#include "MetroidPrime/NRenderXRayVisor.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"

// Black. The name is a guess.
static const CColor4f skXRayColor(0.f, 0.f, 0.f, 1.f);

CFishCloudMP1::CModifierSource::CModifierSource(const TUniqueId& source, bool repulsor, bool swirl,
                                                float radius, float priority)
: mSource(source)
, mRadius(radius)
, mPriority(priority)
, mIsRepulsor(repulsor)
, mIsSwirl(swirl) {}

bool CFishCloudMP1::CModifierSource::operator<(const CModifierSource& other) const {
  if (mSource == other.mSource) {
    return mIsRepulsor < other.mIsRepulsor;
  }
  return mSource.GetRaw() < other.mSource.GetRaw();
}

CFishCloudMP1::CBoid::CBoid(const CVector3f& pos, const CVector3f& vel, float scale, float speed)
: mPos(pos)
, mVel(vel)
, mFacing(vel.IsNormalizable() ? vel.AsNormalized() : CVector3f::skForwardVector)
, mScale(scale)
, mMaxSpeed(speed)
, mBurstSpeed(speed)
, mSpeed(speed)
, mBurstTimer(0.f)
, mAnimPhase(0.f)
, mNext(nullptr)
, mActive(true)
, mVisible(false) {}

CFishCloudMP1::CFishCloudMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CVector3f& scale,
                             const CTransform4f& xf, const CActorParametersMP1& actorParams,
                             const CModelDataMP1& modelData, const CAnimResMPT& animation,
                             int numBoids, float speed, float speedVariation,
                             float separationRadius, float cohesionMagnitude, float alignmentWeight,
                             float separationMagnitude, float weaponRepelMagnitude,
                             float playerRepelMagnitude, float containmentMagnitude,
                             float scatterVel, float maxScatterAngle, float weaponRepelDampingSpeed,
                             float playerRepelDampingSpeed, float containmentRadius,
                             int updateShift, const CColor4f& color, bool killable,
                             float weaponKillRadius, CObjectId deathParticle, CObjectId deathSfx,
                             bool repelFromThreats, bool limitTurns,
                             const SLdrMinMaxDouble& turnSpeed, bool slowTurns, float slowTurnSpeed,
                             const SLdrMinMaxDouble& turnAngle, bool bursts, float burstDamping,
                             const SLdrMinMaxDouble& burstTime, float burstAngle, bool swim,
                             float swimPivot, float swimAngle, float swimDistance)
: CActorMP1(info, xf, modelData, CMaterialListMP1(kMT_NoStepLogic), actorParams, kInvalidUniqueId)
, mParticleData(mgr)
, mThinkCounter(0)
, mUpdateMask(~(-1 << updateShift))
, mScale(scale)
, mRandomMovementTimer(0.f)
, mSpeed(speed)
, mOoSpeed(close_enough(speed, 0.f) ? 0.f : FastReciprocalF(speed))
, mSpeedVariation(speedVariation)
, mNumBoids(numBoids)
, mSeparationRadius(separationRadius)
, mCohesionMagnitude(cohesionMagnitude)
, mAlignmentWeight(alignmentWeight)
, mSeparationMagnitude(separationMagnitude)
, mWeaponRepelMagnitude(weaponRepelMagnitude)
, mPlayerRepelMagnitude(playerRepelMagnitude)
, mScatterVel(scatterVel)
, mMaxScatterAngle(maxScatterAngle)
, mContainmentMagnitude(containmentMagnitude)
, mPlayerRepelDampingSpeed(playerRepelDampingSpeed)
, mWeaponRepelDampingSpeed(weaponRepelDampingSpeed)
, mPlayerRepelDamping(playerRepelDampingSpeed)
, mWeaponRepelDamping(weaponRepelDampingSpeed)
, mColor(color)
, mWeaponKillRadius(weaponKillRadius)
, mContainmentRadius(containmentRadius)
, mDeathSfx(deathSfx)
, mPartitionPitch(0.f, 0.f, 0.f)
, mOoPartitionPitch(0.f, 0.f, 0.f)
, mRandomMovement(false)
, mWorldSpace(false)
, mEnableWeaponRepelDamping(false)
, mValidModel(false)
, mKillable(killable)
, mRepelFromThreats(repelFromThreats)
, mEnablePlayerRepelDamping(false)
, mUpdateWithoutPartitions(false)
, mParticlesMoved(false)
, mLimitTurns(limitTurns)
, mMinTurnSpeed(turnSpeed.mMin)
, mMaxTurnSpeed(turnSpeed.mMax)
, mSlowTurns(slowTurns)
, mTurnSpeed(slowTurnSpeed)
, mFullSpeedCos(CMath::FastCosR(CMath::Deg2Rad(turnAngle.mMin)))
, mSlowTurnCos(CMath::FastCosR(CMath::Deg2Rad(turnAngle.mMax)))
, mOoTurnCosRange(mFullSpeedCos > mSlowTurnCos ? FastReciprocalF(mFullSpeedCos - mSlowTurnCos)
                                               : 0.f)
, mBursts(bursts)
, mBurstDamping(burstDamping)
, mMinBurstTime(burstTime.mMin)
, mMaxBurstTime(burstTime.mMax)
, mBurstAngle(0.017453292f * burstAngle)
, mSwim(swim)
, mSwimPivot(swimPivot)
, mSwimAngle(swimAngle)
, mOoSwimDistance(close_enough(swimDistance, 0.f) ? 0.f : FastReciprocalF(swimDistance)) {
  mModifierSources.reserve(10);
  const CVector3f forward = GetTransform().GetColumn(2);
  const CVector3f up = GetTransform().GetColumn(1);
  const CVector3f right = GetTransform().GetColumn(0);
  if (!(close_enough(right.GetX(), 0.f) && close_enough(right.GetX(), -1.f) &&
        close_enough(forward.GetX(), 0.f) && close_enough(forward.GetX(), 1.f) &&
        close_enough(up.GetX(), 0.f) && close_enough(up.GetX(), 1.f))) {
    mWorldSpace = true;
  }

  const rstl::ncrc_ptr< CSceneProxy > scene =
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy();
  const CObjectId& areaAssetId = info.GetOwner()->EntityGOC()->GetAreaAssetId();
  if (animation.GetId() != gkInvalidAssetId) {
    const CModelLightingDataMP1 lighting = CModelLightingDataMP1::FromParams(actorParams);
    const CModelDataMP1 animated(mgr, *GetOwnerGOC(), animation, CAnimDataMP1::ETransformMode(1),
                                 lighting);
    mAnimation = animated.GetAnimationData()->GetChar()->GetInfo()->GetAnimIdByNameHash(
        animation.GetDefaultAnim().GetHash());
    for (int i = 0; i < 4; ++i) {
      mModels.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), animation));
    }
    mValidModel = true;
  }
  if (deathParticle != gkInvalidAssetId) {
    mParticleDesc = NParticleUtilsMP1::build_gen_description(deathParticle, areaAssetId);
    mParticleGen = rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        scene, *mParticleDesc,
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                        mParticleData.mData)));
    mParticleGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
  const CAABox bounds = GetBoundingBox();
  mPartitionPitch = (bounds.GetMaxPoint() - bounds.GetMinPoint()) * 0.14285715f;
  mOoPartitionPitch = CVector3f(1.f / mPartitionPitch.GetX(), 1.f / mPartitionPitch.GetY(),
                                1.f / mPartitionPitch.GetZ());
}

void* CFishCloudMP1::TypesMatch(int type) const {
  if (type == kTI_CFishCloudMP1) {
    return const_cast< CFishCloudMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

rstl::ncrc_ptr< CChar > CFishCloudMP1::BuildAnimBoid(CStateManager& mgr, IMP1EntityBaseGOC& owner,
                                                     const CAnimResMPT& animation) {
  const CGameArea& area = *owner.EntityGOC()->GetArea();
  const CObjectTag tag('CHPR', animation.GetId(), owner.EntityGOC()->GetAreaAssetId(), nullptr);
  const TLockedToken< CCharInfo > info(gpResourceStore->GetObj(tag));
  const rstl::intrusive_ptr< NGame::SObjectInfo > object(NEW NGame::SObjectInfo());
  const CScale3f& scale = animation.GetScale();
  object->mScale = CVector3f(scale.GetX(), scale.GetY(), scale.GetZ());

  const CStringHashedCase& name = animation.GetCharacter();
  const CCharInfo::SSubChar* subChar = nullptr;
  if (!name.GetString().empty() && !(name == CAnimResMPT::skInvalidCharacter)) {
    subChar = info->GetSubCharByName(name);
    if (subChar == nullptr) {
      subChar = info->GetSubCharByName_CaseInsensitive(name.GetString());
    }
  } else if (name.GetString().empty()) {
    subChar = info->GetDefaultSubChar();
  }
  const int subCharIdx = subChar != nullptr ? info->GetSubCharIdxById(subChar->mId) : 0;

  CCharConstruct construct(info, GetOwnerGOC()->GetEntityUniqueId().GetRaw());
  construct.mSubChar = subCharIdx;
  construct.mScene = area.GetSceneProxy();
  construct.mStoreId = gpResourceStore->GetStoreId();
  construct.mObjectInfo = object;
  construct.mStateManagerType = 1;
  rstl::ncrc_ptr< CChar > chr = construct.NewRC(rstl::optional_object< CObjectId >());
  if (chr->HasEffects()) {
    chr->InitActorInfoProxy(NEffectUtils::build_actor_info_proxy(mgr, *GetOwnerGOC()).release());
  }
  chr->SetDebugName("FishCloud Model without GOC");
  return chr;
}

void CFishCloudMP1::CalculateRenderBounds() { SetRenderBounds(GetBoundingBox()); }

CAABox CFishCloudMP1::GetBoundingBox() const {
  return GetUntransformedBoundingBox().GetTransformedAABox(GetTransform());
}

void CFishCloudMP1::ReserveAnimatedBoidRenderProxies(int count) { mAnimatedProxies.reserve(count); }

void CFishCloudMP1::CreateBoidRenderProxyFromCChar(CStateManager& mgr, const CChar& chr,
                                                   int index) {
  if (mAnimatedProxies.size() <= index) {
    const int count = index - mAnimatedProxies.size();
    for (int i = 0; i <= count; ++i) {
      const CCharInfo& info = *chr.GetInfo();
      CSkinnedModelSceneNodeProxyMP1* const proxy =
          CreateAnimatedBoidRenderProxy(info.GetId(), info.GetModelId(0), chr.GetModelToWorld(),
                                        rstl::string_l("RenderProxySkinnedModel"));
      mAnimatedProxies.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(proxy));
    }
  }
}

CSkinnedModelSceneNodeProxyMP1*
CFishCloudMP1::CreateAnimatedBoidRenderProxy(const CObjectId& requester, const CObjectId& model,
                                             const CTransform4f& xf, const rstl::string& name) {
  const CModelSceneNodeCreateData data(
      CRenderSceneNodeCreateData(name.c_str()), gpResourceStore, model, requester,
      CModelLightingData::Default(), NBakedLighting::SAtlasLookup(), SRenderMaterialOverrideData(),
      SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(), 0.f, uint(-1));
  return CSkinnedModelSceneNodeProxyMP1::Build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), data, xf, true,
      CSkinnedModelSceneNodeProxy::kST_Unknown1, NSkinnedModelSceneNode::kRBS_Unknown1);
}

void CFishCloudMP1::ReserveStaticBoidRenderProxies(int count) { mStaticProxies.reserve(count); }

void CFishCloudMP1::CreateBoidRenderProxyFromStaticModel(CStateManager& mgr,
                                                         const CModelDataMP1& modelData,
                                                         int index) {
  if (mStaticProxies.size() <= index) {
    const CEntityGOC& entity = *GetOwnerGOC()->EntityGOC();
    const CObjectId& areaAssetId = entity.GetAreaAssetId();
    const int count = index - mStaticProxies.size();
    for (int i = 0; i <= count; ++i) {
      const CTransform4f& entityXf = entity.Placement().mTransform;
      const CVector3f& scale = entity.Placement().mScale;
      const float x = scale.GetX();
      const float y = scale.GetY();
      const float z = scale.GetZ();
      const CTransform4f xf(entityXf.Get(0, 0) * x, entityXf.Get(0, 1) * y, entityXf.Get(0, 2) * z,
                            entityXf.Get(0, 3), entityXf.Get(1, 0) * x, entityXf.Get(1, 1) * y,
                            entityXf.Get(1, 2) * z, entityXf.Get(1, 3), entityXf.Get(2, 0) * x,
                            entityXf.Get(2, 1) * y, entityXf.Get(2, 2) * z, entityXf.Get(2, 3));
      CModelSceneNodeProxyMP1* const proxy =
          CreateStaticBoidRenderProxy(areaAssetId, modelData.GetModelId(), xf,
                                      rstl::string_l("CFishCloudMP1 - RenderProxyStaticModel"));
      mStaticProxies.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(proxy));
    }
  }
}

CModelSceneNodeProxyMP1* CFishCloudMP1::CreateStaticBoidRenderProxy(const CObjectId& requester,
                                                                    const CObjectId& model,
                                                                    const CTransform4f& xf,
                                                                    const rstl::string& name) {
  const CModelSceneNodeCreateData data(
      CRenderSceneNodeCreateData(name.c_str()), gpResourceStore, model, requester,
      CModelLightingData::Default(), NBakedLighting::SAtlasLookup(), SRenderMaterialOverrideData(),
      SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(), 0.f, uint(-1));
  return CModelSceneNodeProxyMP1::Build(GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(),
                                        data, xf, true);
}

void CFishCloudMP1::InitAnimBoids(const CStateManager& mgr) {
  if (!mAnimation.valid()) {
    return;
  }
  CRandom16& random = GetOwnerGOC()->EntityGOC()->GetArea()->Random();
  for (int i = 0; i < 4; ++i) {
    const float duration = mModels[i]->GetAnimationDuration(*mAnimation, nullptr);
    const CAnimPlaybackParms parms(uint(*mAnimation), true);
    mModels[i]->PlayAnim(parms);
    mModels[i]->AdvanceAnim(duration * (0.25f * i), &random);
  }
}

CAABox CFishCloudMP1::GetUntransformedBoundingBox() const {
  const CVector3f extent = 0.75f * mScale;
  return CAABox(-extent, extent);
}

bool CFishCloudMP1::PointInBox(const CAABox& aabb, const CVector3f& point) const {
  if (!mWorldSpace) {
    return aabb.PointInside(point);
  }
  const CVector3f localPoint = GetTransform().TransposeRotate(point - GetTranslation());
  return GetUntransformedBoundingBox().PointInside(localPoint);
}

CPlane CFishCloudMP1::FindClosestPlane(const CAABox& aabb, const CVector3f& point) const {
  if (!mWorldSpace) {
    float minDistance = 3.4028235e38f;
    int minFace = 0;
    for (int i = 0; i < 6; ++i) {
      const CTri tri = aabb.GetTri(CAABox::EBoxFaceId(i), 0);
      const CPlane plane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
      const float distance = plane.GetHeight(point);
      if (distance >= 0.f && distance < minDistance) {
        minFace = i;
        minDistance = distance;
      }
    }
    const CTri tri = aabb.GetTri(CAABox::EBoxFaceId(minFace), 0);
    return CPlane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
  }
  const CTransform4f& xf = GetTransform();
  const CVector3f localPoint = xf.TransposeRotate(point - GetTranslation());
  const CAABox localBounds = GetUntransformedBoundingBox();
  float minDistance = 3.4028235e38f;
  int minFace = 0;
  for (int i = 0; i < 6; ++i) {
    const CTri tri = localBounds.GetTri(CAABox::EBoxFaceId(i), 0);
    const CPlane plane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
    const float distance = plane.GetHeight(localPoint);
    if (distance >= 0.f && distance < minDistance) {
      minFace = i;
      minDistance = distance;
    }
  }
  const CTri tri = localBounds.GetTri(CAABox::EBoxFaceId(minFace), 0);
  return CPlane(xf * tri.GetPointA(), xf * tri.GetPointB(), xf * tri.GetPointC());
}

CPlane CFishCloudMP1::FindFurthestPlane(const CAABox& aabb, const CVector3f& point) const {
  if (!mWorldSpace) {
    float maxDistance = 0.f;
    int maxFace = 0;
    for (int i = 0; i < 6; ++i) {
      const CTri tri = aabb.GetTri(CAABox::EBoxFaceId(i), 0);
      const CPlane plane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
      const float distance = plane.GetHeight(point);
      if (distance >= 0.f && distance > maxDistance) {
        maxFace = i;
        maxDistance = distance;
      }
    }
    const CTri tri = aabb.GetTri(CAABox::EBoxFaceId(maxFace), 0);
    return CPlane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
  }
  const CTransform4f& xf = GetTransform();
  const CVector3f localPoint = xf.TransposeRotate(point - GetTranslation());
  const CAABox localBounds = GetUntransformedBoundingBox();
  float maxDistance = 0.f;
  int maxFace = 0;
  for (int i = 0; i < 6; ++i) {
    const CTri tri = localBounds.GetTri(CAABox::EBoxFaceId(i), 0);
    const CPlane plane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
    const float distance = plane.GetHeight(localPoint);
    if (distance >= 0.f && distance > maxDistance) {
      maxFace = i;
      maxDistance = distance;
    }
  }
  const CTri tri = localBounds.GetTri(CAABox::EBoxFaceId(maxFace), 0);
  return CPlane(xf * tri.GetPointA(), xf * tri.GetPointB(), xf * tri.GetPointC());
}

void CFishCloudMP1::PlaceBoid(CStateManager& mgr, CBoid& boid, const CAABox& aabb) {
  const CPlane plane = FindClosestPlane(aabb, boid.mPos);
  if (!mWorldSpace) {
    boid.mPos = aabb.ClampToBox(boid.mPos);
  } else {
    const CVector3f localPoint = GetTransform().TransposeRotate(boid.mPos - GetTranslation());
    const CVector3f clamped = GetUntransformedBoundingBox().ClampToBox(localPoint);
    boid.mPos = GetTransform() * clamped;
  }
  CRandom16& random = Area()->Random();
  boid.mPos -= plane.GetHeight(boid.mPos) * plane.GetNormal() + 0.0001f * plane.GetNormal();
  const float x = random.Float() - 0.5f;
  const float z = random.Float() - 0.5f;
  boid.mVel = CVector3f(x, 0.f, z);
}

void CFishCloudMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                    CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Deleted:
    mAnimatedProxies.clear();
    mStaticProxies.clear();
    mModels.clear();
    break;
  case kSM_Registered: {
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    mBoids.reserve(mNumBoids);
    const CAABox bounds = GetUntransformedBoundingBox();
    CRandom16& random = Area()->Random();
    const CVector3f& min = bounds.GetMinPoint();
    const CVector3f& max = bounds.GetMaxPoint();
    for (int i = 0; i < mBoids.capacity(); ++i) {
      const float x = random.Float() * (max.GetX() - min.GetX()) + min.GetX();
      const float z = random.Float() * (max.GetZ() - min.GetZ()) + min.GetZ();
      const float y = random.Float() * (max.GetY() - min.GetY()) + min.GetY();
      const float speed = mSpeed + mSpeedVariation * (random.Float() - 0.5f);
      const CVector3f pos = GetTransform() * CVector3f(x, y, z);
      const float velX = random.Float() - 0.5f;
      const float velZ = random.Float() - 0.5f;
      mBoids.push_back(
          CBoid(pos, CVector3f(velX, 0.f, velZ), 0.2f * powf(random.Float(), 7.f) + 0.9f, speed));
      if (mBursts) {
        mBoids.back().mBurstTimer =
            mMinBurstTime + (mMaxBurstTime - mMinBurstTime) * random.Float();
      }
      if (mSwim) {
        mBoids.back().mAnimPhase = random.Float();
      }
    }
    CreatePartitionList();
    if (!mValidModel) {
      ReserveStaticBoidRenderProxies(mNumBoids);
      for (int i = 0; i < mNumBoids; ++i) {
        CreateBoidRenderProxyFromStaticModel(mgr, *GetModelData(), i);
      }
    } else {
      InitAnimBoids(mgr);
      ReserveAnimatedBoidRenderProxies(mNumBoids);
      for (int i = 0; i < mNumBoids; ++i) {
        CreateBoidRenderProxyFromCChar(mgr, *mModels[0], i);
      }
    }
    break;
  }
  default:
    break;
  }
}

static inline bool CompareSources(const CFishCloudMP1::CModifierSource& a,
                                  const CFishCloudMP1::CModifierSource& b) {
  return a < b;
}

bool CFishCloudMP1::AddAttractor(TUniqueId source, bool swirl, float radius, float priority) {
  const CModifierSource modifier(source, false, swirl, radius, priority);
  TModifierSourceVector::iterator it =
      rstl::binary_find(mModifierSources.begin(), mModifierSources.end(), modifier, CompareSources);
  if (it != mModifierSources.end()) {
    it->SetAffectRadius(radius);
    it->SetAffectPriority(priority);
    return true;
  }
  if (mModifierSources.size() < mModifierSources.capacity()) {
    it = rstl::lower_bound(mModifierSources.begin(), mModifierSources.end(), modifier,
                           CompareSources);
    mModifierSources.insert_into(it, 1,
                                 rstl::const_counting_iterator< CModifierSource >(&modifier, 0));
    return true;
  }
  return false;
}

bool CFishCloudMP1::AddRepulsor(TUniqueId source, bool swirl, float radius, float priority) {
  const CModifierSource modifier(source, true, swirl, radius, priority);
  TModifierSourceVector::iterator it =
      rstl::binary_find(mModifierSources.begin(), mModifierSources.end(), modifier, CompareSources);
  if (it != mModifierSources.end()) {
    it->SetAffectRadius(radius);
    it->SetAffectPriority(priority);
    return true;
  }
  if (mModifierSources.size() < mModifierSources.capacity()) {
    it = rstl::lower_bound(mModifierSources.begin(), mModifierSources.end(), modifier,
                           CompareSources);
    mModifierSources.insert_into(it, 1,
                                 rstl::const_counting_iterator< CModifierSource >(&modifier, 0));
    return true;
  }
  return false;
}

void CFishCloudMP1::RemoveAttractor(TUniqueId source) {
  const CModifierSource modifier(source, false, false, 0.f, 0.f);
  const TModifierSourceVector::iterator it =
      rstl::binary_find(mModifierSources.begin(), mModifierSources.end(), modifier, CompareSources);
  if (it != mModifierSources.end()) {
    mModifierSources.erase(it);
  }
}

void CFishCloudMP1::RemoveRepulsor(TUniqueId source) {
  const CModifierSource modifier(source, true, false, 0.f, 0.f);
  const TModifierSourceVector::iterator it =
      rstl::binary_find(mModifierSources.begin(), mModifierSources.end(), modifier, CompareSources);
  if (it != mModifierSources.end()) {
    mModifierSources.erase(it);
  }
}

rstl::optional_object< CAABox > CFishCloudMP1::GetTouchBounds() const { return GetBoundingBox(); }

void CFishCloudMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
  if (area->GetOcclusionState() != NGameAreaMP1::kOS_Visible) {
    return;
  }
  const float weaponStep = mWeaponRepelDampingSpeed * dt;
  mWeaponRepelDamping = CMath::NeonMax(mWeaponRepelDamping + weaponStep * -0.1f, 0.f);
  if (mEnableWeaponRepelDamping) {
    mWeaponRepelDamping = rstl::min_val(weaponStep + mWeaponRepelDamping, mWeaponRepelMagnitude);
  }
  const float playerStep = mPlayerRepelDampingSpeed * dt;
  mPlayerRepelDamping = CMath::NeonMax(mPlayerRepelDamping + playerStep * -0.1f, 0.f);
  if (mEnablePlayerRepelDamping) {
    mPlayerRepelDamping = rstl::min_val(playerStep + mPlayerRepelDamping, mPlayerRepelMagnitude);
  }
  mEnableWeaponRepelDamping = false;
  mEnablePlayerRepelDamping = false;
  ++mThinkCounter;
  UpdateParticles(dt);
  rstl::reserved_vector< CBoid*, 25 > nearList;
  UpdatePartitionList();
  CRandom16& random = Area()->Random();
  const CAABox bounds = GetBoundingBox();
  uint index = 0;
  for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it, ++index) {
    if (it->mActive && ((mThinkCounter ^ index) & mUpdateMask) == 0) {
      nearList.clear();
      if (mUpdateWithoutPartitions) {
        OldBuildBoidNearList(it->mPos, mSeparationRadius, nearList);
      } else {
        BuildBoidNearList(it->mPos, mSeparationRadius, nearList);
      }
      for (int i = 0; i != 5; ++i) {
        switch (i) {
        case 1:
          ApplySeparation(*it, nearList);
          break;
        case 2:
          if (!mRandomMovement || random.Float() > mRandomMovementTimer) {
            ApplyCohesion(*it, nearList);
          }
          break;
        case 3:
          if (!mRandomMovement || random.Float() > mRandomMovementTimer) {
            ApplyAlignment(*it, nearList);
          }
          break;
        case 4:
          ApplyWander(mgr, *it);
          break;
        }
        if (it->mVel.MagSquared() > 3.2f) {
          break;
        }
      }
      if (!mRandomMovement && it->mVel.MagSquared() < 3.2f) {
        for (TModifierSourceVector::iterator mod = mModifierSources.begin();
             mod != mModifierSources.end(); ++mod) {
          if (const CActorMP1* actor =
                  TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mod->GetSource()))) {
            if (mod->IsSwirl()) {
              ApplyRotation(*it, mod->GetAffectPriority(), actor->GetTranslation(),
                            mod->GetAffectRadius(), mod->IsRepulsor());
            } else if (mod->IsRepulsor()) {
              ApplyRepulsion(*it, actor->GetTranslation(), mod->GetAffectRadius(),
                             mod->GetAffectPriority());
            } else {
              ApplyAttraction(*it, actor->GetTranslation(), mod->GetAffectRadius(),
                              mod->GetAffectPriority());
            }
          } else {
            if (mod->IsRepulsor()) {
              RemoveRepulsor(mod->GetSource());
            } else {
              RemoveAttractor(mod->GetSource());
            }
            break;
          }
        }
      }
    }
  }
  for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it) {
    if (it->mActive) {
      ApplyContainment(*it, bounds);
      const float speed = it->mVel.Magnitude();
      if (!close_enough(speed, 0.f)) {
        it->mVel *= 1.f / speed;
      }
      it->mVel.SetY(0.99f * it->mVel.GetY());
    }
  }
  if (mRandomMovementTimer > 0.f) {
    mRandomMovementTimer -= dt;
  } else {
    mRandomMovementTimer = 0.f;
    mRandomMovement = false;
  }
  for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it) {
    if (it->mActive) {
      if (mBursts) {
        it->mBurstTimer -= dt;
        if (it->mBurstTimer < 0.f) {
          it->mBurstSpeed = it->mMaxSpeed;
          const CTransform4f xf = CTransform4f::LookAt(it->mPos, it->mPos + it->mVel,
                                                       CVector3f::skUpVector, 1.9073486e-06f) *
                                  CTransform4f::Scale(it->mScale);
          const CRelAngle roll = CRelAngle::FromRadians(random.Float() * (2.f * CMath::skPi));
          const CRelAngle yaw = CRelAngle::FromRadians(0.f);
          const CRelAngle pitch = CRelAngle::FromRadians(random.Float() * mBurstAngle);
          const CQuaternion rotation = CQuaternion::Multiply(
              CQuaternion::Multiply(CQuaternion::RollRotation(roll), CQuaternion::YawRotation(yaw)),
              CQuaternion::PitchRotation(pitch));
          it->mVel += xf.GetRotation() * rotation.Transform(CVector3f::skForwardVector);
          it->mBurstTimer = mMinBurstTime + (mMaxBurstTime - mMinBurstTime) * random.Float();
        } else {
          it->mBurstSpeed -= mBurstDamping * dt;
        }
      }
      float speed = it->mBurstSpeed;
      if (mSlowTurns) {
        const float cosAngle = CVector3f::Dot(it->mVel, it->mFacing);
        if (cosAngle < mSlowTurnCos) {
          speed = mTurnSpeed;
        } else if (cosAngle < mFullSpeedCos) {
          speed = mTurnSpeed + (cosAngle - mSlowTurnCos) * mOoTurnCosRange * (speed - mTurnSpeed);
        }
      }
      it->mSpeed = speed;
      if (it->mVel.IsNormalizable()) {
        const CVector3f direction = it->mVel.AsNormalized();
        if (mLimitTurns && !close_enough(it->mFacing, direction, 0.0001f)) {
          float turnSpeed = mMaxTurnSpeed;
          if (!close_enough(mMinTurnSpeed, mMaxTurnSpeed)) {
            turnSpeed = mMinTurnSpeed + (mMaxTurnSpeed - mMinTurnSpeed) *
                                            (1.f - (speed - mTurnSpeed) *
                                                       FastReciprocalF(it->mMaxSpeed - mTurnSpeed));
          }
          const CQuaternion turn = CQuaternion::LookAt(
              CUnitVector3f(it->mFacing.GetX(), it->mFacing.GetY(), it->mFacing.GetZ()),
              CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()),
              CRelAngle::FromRadians(turnSpeed * 0.017453292f * dt));
          it->mFacing = turn.Transform(it->mFacing).AsNormalized();
        } else {
          it->mFacing = direction;
        }
      }
      const float step = speed * dt;
      it->mPos += step * it->mVel;
      if (!PointInBox(bounds, it->mPos)) {
        PlaceBoid(mgr, *it, bounds);
      }
      if (mSwim) {
        it->mAnimPhase = fmodf(it->mAnimPhase + step * mOoSwimDistance, 1.f);
      }
    }
  }
  if (mValidModel) {
    CRandom16& areaRandom = GetOwnerGOC()->EntityGOC()->GetArea()->Random();
    for (int i = 0; i < 4; ++i) {
      UpdateAnimationForAnimBoid(dt, areaRandom, mModels[i].get());
    }
  }
}

void CFishCloudMP1::UpdateAnimationForAnimBoid(float dt, CRandom16& random, CChar* chr) {
  chr->AdvanceAnim(dt, &random);
  chr->EnableAudioEvents(true);
  chr->AdvanceEffects(dt, NParticle::TUpdateFlags(1));
  chr->BuildPose();
  CCharRender& render = *chr->Render();
  CAnimRenderDataRef data = chr->GetInfo()->AllocRenderData(chr->GetPose(), render.GetRenderData());
  if (const CAABox* bounds = render.RenderBounds()->Update(chr)) {
    data->SetBounds(*bounds);
  }
  render.SetRenderData(data);
}

void CFishCloudMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  const float radius = GetModelData()->GetBounds().GetBoundingRadius();
  bool anyVisible = false;
  for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it) {
    bool visible = false;
    if (it->mActive) {
      visible = frustum.SphereInFrustumPlanes(CSphere(it->mPos, radius));
      anyVisible |= visible;
    }
    it->mVisible = visible;
  }
  if (mParticleGen.get() != nullptr) {
    if (mParticlesMoved) {
      mParticleGen->HACK_ForceUpdateRenderState(CParticleGen::kR_Yes);
      mParticlesMoved = false;
    }
    anyVisible = anyVisible || !frustum.HasPlanes() ||
                 (mParticleGen->GetRenderBounds().valid() &&
                  frustum.BoxInFrustumPlanes(*mParticleGen->GetRenderBounds()));
  }
  SetPreRenderClipped(!anyVisible);
}

void CFishCloudMP1::RenderBoid(const CStateManager& mgr, int idx, const CBoid& boid,
                               bool thermalHot, const CModelFlagsMPT& flags, bool xray) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  mAnimatedProxies[idx]->SetTransform(CTransform4f::LookAt(boid.mPos, boid.mPos + boid.mFacing,
                                                           CVector3f::skUpVector, 1.9073486e-06f));
  mAnimatedProxies[idx]->SetCharRenderData(mModels[idx & 3]->GetRender()->GetRenderData());
  if (thermalHot) {
    const SModelThermalParams params =
        SModelThermalParams::OverrideWithThermalHeat(flags.GetColor().GetAlpha(), GetThermalHeat());
    mAnimatedProxies[idx]->QueueRenderThermal(
        *gameLogic.RenderCommandState(), params,
        CModelFlagsMPT::Normal().DepthCompareUpdate(true, false));
  } else if (xray) {
    NRenderXRayVisor::queue_skinned_model_render_xray_distance_faded(
        *mAnimatedProxies[idx], *gameLogic.RenderCommandState(), skXRayColor,
        *mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCameraEvenDebug(mgr), 5.f, 10.f);
  } else {
    mAnimatedProxies[idx]->QueueRenderDefault_Unsorted(*gameLogic.RenderCommandState(), flags);
  }
}

void CFishCloudMP1::Render(const CStateManager& mgr) const {
  if (!GetActive()) {
    return;
  }
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const int thermalFlag = gameLogic.GetThermalFlag();
  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  if (mColor.GetRed() != 1.f || mColor.GetGreen() != 1.f || mColor.GetBlue() != 1.f ||
      mColor.GetAlpha() != 1.f) {
    flags = CModelFlagsMPT::ColorModulate(mColor);
  }
  const CPlayerStateMP1::EPlayerVisorMP1 visor = gameLogic.GetPlayerState()->GetActiveVisor(mgr);
  RenderParticles(mgr);
  if (!mValidModel) {
    int index = 0;
    for (TBoidVector::const_iterator it = mBoids.begin(); it != mBoids.end(); ++it, ++index) {
      if (it->mActive && it->mVisible) {
        CTransform4f xf = CTransform4f::LookAt(it->mPos, it->mPos + it->mFacing,
                                               CVector3f::skUpVector, 1.9073486e-06f) *
                          CTransform4f::Scale(it->mScale);
        if (mSwim) {
          const float angle = mSwimAngle * (it->mSpeed * mOoSpeed) *
                              CMath::FastSinR(it->mAnimPhase * (2.f * CMath::skPi)) * 0.017453292f;
          xf.SetTranslation(xf.GetColumn(3) + mSwimPivot * xf.GetColumn(2));
          xf = xf * CTransform4f::RotateY(CRelAngle::FromRadians(angle));
          xf.SetTranslation(xf.GetColumn(3) - mSwimPivot * xf.GetColumn(2));
        }
        mStaticProxies[index]->SetTransform(xf);
        if (thermalFlag != 0) {
          CModelSceneNodeProxyMP1& proxy = *mStaticProxies[index];
          CGameRenderCommandState& state = *gameLogic.RenderCommandState();
          if (visor == CPlayerStateMP1::kPV_XRay) {
            NRenderXRayVisor::queue_model_render_xray_distance_faded(
                proxy, state, skXRayColor,
                *mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCameraEvenDebug(mgr), 5.f,
                10.f);
          } else {
            proxy.QueueRenderDefault_Unsorted(state, flags);
          }
        }
      }
    }
    if (thermalFlag == 0) {
      QueueRenderStaticBoidThermalInstances(mgr, flags);
    }
  } else {
    int index = 0;
    for (TBoidVector::const_iterator it = mBoids.begin(); it != mBoids.end(); ++it, ++index) {
      if (it->mActive && it->mVisible) {
        RenderBoid(mgr, index, *it, thermalFlag == 0, flags, visor == CPlayerStateMP1::kPV_XRay);
      }
    }
  }
}

void CFishCloudMP1::RenderParticles(const CStateManager& mgr) const {
  if (mParticleGen.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mParticleGen,
                                       GetParticleThermalHeat());
  }
}

void CFishCloudMP1::QueueRenderStaticBoidThermalInstances(const CStateManager& mgr,
                                                          const CModelFlagsMPT& flags) const {
  CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
  const SModelThermalParams params =
      SModelThermalParams::OverrideWithThermalHeat(flags.GetColor().GetAlpha(), GetThermalHeat());
  const int count = mBoids.size();
  NRenderThermalVisor::TInstances instances;
  instances.reserve(count);
  for (int i = 0; i < count; ++i) {
    if (mBoids[i].mActive && mBoids[i].mVisible) {
      instances.push_back(mStaticProxies[i]->GetNode());
    }
  }
  if (!instances.empty()) {
    NRenderThermalVisor::queue_render_thermal_instances(state, rstl::move(instances), params,
                                                        flags);
  }
}

void CFishCloudMP1::KillBoid(CBoid& boid) {
  boid.mActive = false;
  AddParticles(boid.mPos);
  const TAreaId area = GetAreaId();
  NMP1AudioUtils::C3DEmitterParmData parms(250.f, 0.1f, 1, 127, 20);
  parms.mTransform.SetTranslation(boid.mPos);
  parms.mVelocity = CVector3f(0.f, 1.f, 0.f);
  parms.mSfxId = mDeathSfx;
  parms.mAreaAssetId = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
  parms.mEntityId = GetOwnerGOC()->GetEntityUniqueId();
  NMP1AudioUtils::CSfxManager::AddEmitter(parms, true, false, 0x7f, ushort(area.Value()));
}

void CFishCloudMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  CActorMP1::Touch(other, mgr);
  if (const CWeaponMP1* weapon = TCastToPtr< CWeaponMP1 >(other)) {
    if (mRepelFromThreats && !mEnableWeaponRepelDamping) {
      uint index = 0;
      for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it, ++index) {
        if (((mThinkCounter ^ index) & 3) == 0) {
          ApplyRepulsion(*it, weapon->GetTranslation(), 8.f,
                         mWeaponRepelMagnitude - mWeaponRepelDamping);
        }
      }
    }
    mEnableWeaponRepelDamping = true;
    if (mKillable) {
      const rstl::optional_object< CAABox > touchBounds = weapon->GetTouchBounds();
      if (touchBounds.valid()) {
        const CVector3f extent = mWeaponKillRadius * CVector3f::skOneVector;
        for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it) {
          if (it->mActive) {
            const CAABox boidBounds(it->mPos - extent, it->mPos + extent);
            if (touchBounds->DoBoundsOverlap(boidBounds)) {
              KillBoid(*it);
            }
          }
        }
      }
    }
  }
  if (mRepelFromThreats) {
    if (const CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(other)) {
      CRandom16& random = Area()->Random();
      const CVector3f playerPos = player->GetTranslation();
      for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it) {
        CVector3f pos = playerPos;
        const float height = it->mPos.GetY() - playerPos.GetY();
        if (height > 0.f && height < 2.3) { // a double in the game
          pos.SetY(it->mPos.GetY());
        }
        pos.SetX(pos.GetX() + (random.Float() * 0.2f - 0.1f));
        pos.SetZ(pos.GetZ() + (random.Float() * 0.2f - 0.1f));
        ApplyRepulsion(*it, pos, 8.f, mPlayerRepelMagnitude - mPlayerRepelDamping);
      }
    }
    mEnablePlayerRepelDamping = true;
  }
}

void CFishCloudMP1::CreatePartitionList() { mBoidPartitionLists.reserve(343); }

void CFishCloudMP1::UpdatePartitionList() {
  mBoidPartitionLists.clear();
  for (int i = 0; i < mBoidPartitionLists.capacity(); ++i) {
    mBoidPartitionLists.push_back(nullptr);
  }
  const CAABox bounds = GetBoundingBox();
  const CVector3f& min = bounds.GetMinPoint();
  for (TBoidVector::iterator it = mBoids.begin(); it != mBoids.end(); ++it) {
    const CVector3f indices =
        CVector3f::ByElementMultiply(mOoPartitionPitch, it->GetTranslation() - min);
    const int index = int(indices.GetX()) + int(indices.GetZ()) * 7 + int(indices.GetY()) * 49;
    if (uint(index) < 343) {
      it->mNext = mBoidPartitionLists[index];
      mBoidPartitionLists[index] = &*it;
    }
  }
}

CFishCloudMP1::CBoid* CFishCloudMP1::GetListAt(const CVector3f& pos) {
  const CAABox bounds = GetBoundingBox();
  const CVector3f indices =
      CVector3f::ByElementMultiply(mOoPartitionPitch, pos - bounds.GetMinPoint());
  const int index = int(indices.GetX()) + int(indices.GetZ()) * 7 + int(indices.GetY()) * 49;
  if (index < 0 || index >= 343) {
    return nullptr;
  }
  return mBoidPartitionLists[index];
}

void CFishCloudMP1::BuildBoidNearList(const CVector3f& pos, float radius,
                                      rstl::reserved_vector< CBoid*, 25 >& nearList) {
  const float radiusSquared = radius * radius;
  const CAABox bounds = GetBoundingBox();
  const CVector3f& min = bounds.GetMinPoint();
  const CVector3f& max = bounds.GetMaxPoint();
  const float x = rstl::max_val(radius * mOoPartitionPitch.GetX(), mPartitionPitch.GetX());
  const float y = rstl::max_val(radius * mOoPartitionPitch.GetZ(), mPartitionPitch.GetZ());
  const float z = rstl::max_val(radius * mOoPartitionPitch.GetY(), mPartitionPitch.GetY());
  int remaining = 25;
  for (float ox = 0.01f - x; ox < x; ox += mPartitionPitch.GetX()) {
    const float px = ox + pos.GetX();
    if (px < min.GetX()) {
      continue;
    }
    if (px >= max.GetX()) {
      break;
    }
    for (float oy = 0.01f - y; oy < y; oy += mPartitionPitch.GetZ()) {
      const float py = oy + pos.GetZ();
      if (py < min.GetZ()) {
        continue;
      }
      if (py >= max.GetZ()) {
        break;
      }
      for (float oz = 0.01f - z; oz < z; oz += mPartitionPitch.GetY()) {
        const float pz = oz + pos.GetY();
        if (pz < min.GetY()) {
          continue;
        }
        if (pz >= max.GetY()) {
          break;
        }
        const CVector3f indices =
            CVector3f::ByElementMultiply(mOoPartitionPitch, CVector3f(px, pz, py) - min);
        const int index = int(indices.GetX()) + int(indices.GetZ()) * 7 + int(indices.GetY()) * 49;
        if (index < 0) {
          continue;
        }
        if (index >= 343) {
          break;
        }
        for (CBoid* boid = mBoidPartitionLists[index]; boid != nullptr; boid = boid->mNext) {
          if (boid->mActive) {
            const CVector3f delta = boid->mPos - pos;
            const float distanceSquared = delta.MagSquared();
            if (distanceSquared != 0.f && distanceSquared < radiusSquared) {
              nearList.push_back(boid);
              if (--remaining == 0) {
                return;
              }
            }
          }
        }
      }
    }
  }
}

void CFishCloudMP1::OldBuildBoidNearList(const CVector3f& pos, float radius,
                                         rstl::reserved_vector< CBoid*, 25 >& nearList) {
  const float radiusSquared = radius * radius;
  int remaining = 25;
  for (CBoid* boid = GetListAt(pos); boid != nullptr && remaining != 0; boid = boid->mNext) {
    if (boid->mActive) {
      const CVector3f delta = boid->GetTranslation() - pos;
      const float distanceSquared = delta.MagSquared();
      if (distanceSquared != 0.f && distanceSquared < radiusSquared) {
        nearList.push_back(boid);
        --remaining;
      }
    }
  }
}

static inline CVector3f FishCloudCross(const CVector3f& lhs, const CVector3f& rhs) {
  const float lX = lhs.GetX();
  const float lY = lhs.GetZ();
  const float lZ = lhs.GetY();
  const float rX = rhs.GetX();
  const float rY = rhs.GetZ();
  const float rZ = rhs.GetY();
  const float z = lX * rY - rX * lY;
  const float y = lZ * rX - rZ * lX;
  const float x = lY * rZ - rY * lZ;
  return CVector3f(-x, z, y);
}

void CFishCloudMP1::ApplyRotation(CBoid& boid, float magnitude, const CVector3f& point,
                                  float radius, bool clockwise) {
  const CVector3f delta(boid.mPos.GetX() - point.GetX(), 0.f, boid.mPos.GetZ() - point.GetZ());
  const float distance = delta.Magnitude();
  const CVector3f align = clockwise ? CVector3f::Cross(delta.AsNormalized(), CVector3f::skUpVector)
                                    : CVector3f::Cross(CVector3f::skUpVector, delta / distance);
  const CVector3f velocity = boid.mVel;
  const float weight = distance > radius ? 0.f : 1.f - distance / radius;
  const float angle = CVector3f::GetAngleDiff(velocity, align) / CMath::skPi;
  boid.mVel += weight * angle * (magnitude * align);
}

void CFishCloudMP1::ApplyAlignment(CBoid& boid,
                                   const rstl::reserved_vector< CBoid*, 25 >& nearList) {
  if (nearList.size() > 0) {
    CVector3f average(0.f, 0.f, 0.f);
    for (int i = 0; i < nearList.size(); ++i) {
      average += nearList[i]->mVel;
    }
    average = average / float(nearList.size());
    const CVector3f velocity = boid.mVel;
    const float angle = CVector3f::GetAngleDiff(velocity, average) / CMath::skPi;
    boid.mVel += angle * (mAlignmentWeight * average);
  }
}

void CFishCloudMP1::ApplyWander(CStateManager& mgr, CBoid& boid) {
  const float x = boid.mVel.GetX();
  const float z = boid.mVel.GetZ();
  const float angle = mMaxScatterAngle * (CMath::skPi * (Area()->Random().Float() - 0.5f));
  const float scatterX = x * CMath::FastCosR(angle) - z * CMath::FastSinR(angle);
  const float scatterZ = x * CMath::FastSinR(angle) + z * CMath::FastCosR(angle);
  boid.mVel += mScatterVel * CVector3f(scatterX, 0.f, scatterZ);
}

void CFishCloudMP1::ApplyCohesion(CBoid& boid,
                                  const rstl::reserved_vector< CBoid*, 25 >& nearList) {
  if (nearList.size() > 0) {
    CVector3f average(0.f, 0.f, 0.f);
    for (int i = 0; i < nearList.size(); ++i) {
      average += nearList[i]->GetTranslation();
    }
    average = average / float(nearList.size());
    ApplyCohesion(boid, average, mSeparationRadius, mCohesionMagnitude);
  }
}

void CFishCloudMP1::ApplyCohesion(CBoid& boid, const CVector3f& point, float radius,
                                  float magnitude) {
  const CVector3f delta = point - boid.GetTranslation();
  if (delta.IsNormalizable()) {
    const float distanceSquared = delta.MagSquared();
    const float weight = distanceSquared > radius ? 1.f : distanceSquared / radius;
    boid.mVel += weight * delta.AsNormalized() * magnitude;
  }
}

void CFishCloudMP1::ApplySeparation(CBoid& boid,
                                    const rstl::reserved_vector< CBoid*, 25 >& nearList) {
  if (nearList.size() > 0) {
    CVector3f nearest(0.f, 0.f, 0.f);
    float minDistanceSquared = 3.4028235e38f;
    for (int i = 0; i < nearList.size(); ++i) {
      const CVector3f delta = boid.GetTranslation() - nearList[i]->GetTranslation();
      const float distanceSquared = delta.MagSquared();
      if (distanceSquared < minDistanceSquared) {
        minDistanceSquared = distanceSquared;
        nearest = nearList[i]->GetTranslation();
      }
    }
    ApplySeparation(boid, nearest, mSeparationRadius, mSeparationMagnitude);
  }
}

void CFishCloudMP1::ApplySeparation(CBoid& boid, const CVector3f& point, float radius,
                                    float magnitude) {
  const CVector3f delta = boid.GetTranslation() - point;
  if (delta.IsNormalizable()) {
    const float distanceSquared = delta.MagSquared();
    const float radiusSquared = radius * radius;
    if (distanceSquared < radiusSquared) {
      const float weight = 1.f - distanceSquared / radiusSquared;
      boid.mVel += weight * delta.AsNormalized() * magnitude;
    }
  }
}

void CFishCloudMP1::ApplyAttraction(CBoid& boid, const CVector3f& point, float radius,
                                    float magnitude) {
  const CVector3f delta = point - boid.GetTranslation();
  if (delta.IsNormalizable()) {
    const float distanceSquared = delta.MagSquared();
    const float radiusSquared = radius * radius;
    if (distanceSquared < radiusSquared) {
      const float weight = 1.f - distanceSquared / radiusSquared;
      boid.mVel += weight * delta.AsNormalized() * magnitude;
    }
  }
}

void CFishCloudMP1::ApplyRepulsion(CBoid& boid, const CVector3f& point, float radius,
                                   float magnitude) {
  ApplySeparation(boid, point, radius, magnitude);
}

void CFishCloudMP1::ApplyContainment(CBoid& boid, const CAABox& aabb) {
  const float radius = mContainmentRadius;
  if (boid.mVel.IsNormalizable()) {
    const CVector3f futurePos = boid.mPos + radius * (mSpeed * boid.mVel.AsNormalized());
    if (!PointInBox(aabb, futurePos)) {
      ApplyAttraction(boid, aabb.GetCenterPoint(), 100000.f, mContainmentMagnitude);
    }
  }
}

void CFishCloudMP1::AddParticles(const CVector3f& pos) {
  if (mParticleGen.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_translation(*mParticleGen, pos);
    NParticleUtilsMP1::
        elementgen_force_recursive_particle_creation_after_external_transform_data_was_set(
            *mParticleGen);
    mParticlesMoved = true;
  }
}

void CFishCloudMP1::UpdateParticles(float dt) {
  if (mParticleGen.get() != nullptr) {
    mParticleGen->Update(dt, NParticle::TUpdateFlags(1));
  }
}

CFishCloudMP1::~CFishCloudMP1() {}
