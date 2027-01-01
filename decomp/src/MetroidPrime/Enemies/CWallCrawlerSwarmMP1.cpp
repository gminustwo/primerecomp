#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "Reprimed.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimRenderBounds.hpp"
#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Audio/CAudioEmitterData.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/SModelThermalParams.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTri.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CMarkerGridMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/CWallCrawlerSurfaceIteratorMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

// How fast an exploding creature starts to turn. The names are guesses.
static const float skTurnSpeed = 6.f * CMath::skPi;
static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));
static const CColor4f skXRayColor(0.f, 0.f, 0.f, 1.f);

static CTransform4f LookAt(const CVector3f& a, const CVector3f& b, const CRelAngle& angle) {
  const float dot = CVector3f::Dot(a, b);
  if (close_enough(dot, 1.f)) {
    return CTransform4f::skIdentity;
  }
  if (dot > -0.99981f) {
    return CQuaternion::ShortestRotationArcClamped(a, b, angle).BuildTransform4f();
  }
  if (!(a == CVector3f::skRightVector) && !(b == CVector3f::skRightVector)) {
    return CQuaternion::AxisAngle(CUnitVector3f(CVector3f::Cross(a, CVector3f::skRightVector)), angle)
        .BuildTransform4f();
  }
  return CQuaternion::AxisAngle(CUnitVector3f(CVector3f::Cross(a, CVector3f::skUpVector)), angle)
      .BuildTransform4f();
}

CWallCrawlerSwarmMP1::CBoid::CBoid(const CTransform4f& xf, uint index)
: mTransform(xf)
, mVelocity(0.f, 0.f, 0.f)
, mTargetWaypoint(kInvalidUniqueId)
, mAmbientLighting(0.3f, 0.3f, 0.3f, 1.f)
, mNext(nullptr)
, mTimeToDie(0.f)
, mTimeToExplode(0.f)
, mHealth(0.f)
, mFramesNotOnSurface(0)
, mIndex(index)
, mRemainingLaunchNotOnSurfaceFrames(0)
, mTurnSpeed(skTurnSpeed)
, mActive(false)
, mInFrustum(false)
, mLaunched(false)
, mScarabExplodeTimerEnabled(false)
, mNearPlayer(false) {}

CWallCrawlerSwarmMP1::CWallCrawlerSwarmMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const CVector3f& boundingBoxExtent,
    const CTransform4f& xf, EWallCrawlerType type, const CAnimResMPT& animRes,
    const rstl::string& launchAnim, const rstl::string& attractAnim, const CObjectId& particle,
    const CDamageInfoMP1& crabDamage, float crabDamageCooldown,
    const CDamageInfoMP1& scarabExplodeDamage, float boidRadius, float touchRadius,
    float playerTouchRadius, float animPlaybackSpeed, int numBoids, int maxCreatedBoids,
    float separationRadius, float cohesionMagnitude, float alignmentWeight,
    float separationMagnitude, float moveToWaypointWeight, float attractionMagnitude,
    float attractionRadius, float boidGenRate, int maxLaunches, float scarabBoxMargin,
    float scarabScatterXYVelocity, float scarabTimeToExplode, const CHealthInfoMP1& healthInfo,
    const CDamageVulnerabilityMP1& damageVulnerability, const CObjectId& launchSfx,
    const CObjectId& scatterSfx, const CActorParametersMP1& actorParams,
    const CObjectId& locomotionSfx1, const CDataEnumValue& locomotionEvent1,
    const CObjectId& locomotionSfx2, const CDataEnumValue& locomotionEvent2,
    const CObjectId& locomotionSfx3, const CDataEnumValue& locomotionEvent3)
: CActorMP1(info, xf, CModelDataMP1(),
            CMaterialListMP1(kMT_Scannable, kMT_Trigger, kMT_NonSolidDamageable, kMT_RadarObject),
            actorParams, kInvalidUniqueId)
, mParticleData(mgr)
, mAabox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mPartition(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mThinkCounter(0)
, mOccludedTimer(5.f)
, mBoundingBoxExtent(boundingBoxExtent)
, mLastOrbitPosition(0.f, 0.f, 0.f)
, mLastKilledOffset(CVector3f::skZeroVector)
, mSeparationRadius(separationRadius)
, mCohesionMagnitude(cohesionMagnitude)
, mAlignmentWeight(alignmentWeight)
, mSeparationMagnitude(separationMagnitude)
, mMoveToWaypointWeight(moveToWaypointWeight)
, mAttractionMagnitude(attractionMagnitude)
, mAttractionRadius(attractionRadius)
, mScarabScatterXYVelocity(scarabScatterXYVelocity)
, mScarabTimeToExplode(scarabTimeToExplode)
, mAnimPlaybackSpeed(animPlaybackSpeed)
, mWaypointGoalRadius(3.f)
, mPartitionedBoidLists(1000, nullptr)
, mOutlierBoidList(nullptr)
, mBoidGenRate(boidGenRate)
, mBoidGenCooldownTimer(0.f)
, mCrabDamageCooldownTimer(0.f)
, mCrabDamageCooldown(crabDamageCooldown)
, mBoidRadius(boidRadius)
, mTouchRadius(touchRadius)
, mScarabBoxMargin(scarabBoxMargin)
, mPlayerTouchRadius(playerTouchRadius)
, mCrabDamage(crabDamage)
, mScarabExplodeDamage(scarabExplodeDamage)
, mHealthInfo(healthInfo)
, mDamageVulnerability(damageVulnerability)
, mLockOnIdx(-1)
, mNumBoids(numBoids)
, mMaxCreatedBoids(maxCreatedBoids)
, mCreatedBoids(0)
, mMaxLaunches(maxLaunches)
, mFlavor(type)
, mLaunchSfx(launchSfx)
, mScatterSfx(scatterSfx)
, mDefaultAnim(-1)
, mLaunchAnim(-1)
, mAttractAnim(-1)
, mInfra(actorParams.GetInfra())
, mXRay(actorParams.GetXRay())
, mAnimRes(animRes)
, mOwnerGOC(info.GetOwner())
, mEnableLighting(true)
, mUseSoftwareLight(true)
, mModelAssetDirty(false)
, mCrawlingBoids(0)
, mUpdateRenderState(false)
, mPartitionEmitters(1000, kInvalidUniqueId)
, mPlaySounds(false)
, mLocomotionSfx1(locomotionSfx1)
, mLocomotionEvent1(locomotionEvent1)
, mLocomotionSfx2(locomotionSfx2)
, mLocomotionEvent2(locomotionEvent2)
, mLocomotionSfx3(locomotionSfx3)
, mLocomotionEvent3(locomotionEvent3) {
  const CEntityGOC& entity = *mOwnerGOC->EntityGOC();
  const CObjectId& areaAssetId = entity.GetAreaAssetId();
  const rstl::ncrc_ptr< CSceneProxy >& scene = entity.GetArea()->GetSceneProxy();
  const CModelDataMP1 modelData(mgr, *GetOwnerGOC(), mAnimRes, CAnimDataMP1::ETransformMode(1),
                                CModelLightingDataMP1::FromParams(actorParams));
  mDefaultAnim = modelData.GetAnimationData()->GetChar()->GetInfo()->GetAnimIdByNameHash(
      mAnimRes.GetDefaultAnim().GetHash());
  mLaunchAnim = modelData.GetAnimationData()->GetChar()->GetInfo()->GetAnimIdByNameHash(
      CStringHashedCase(launchAnim).GetHash());
  mAttractAnim = modelData.GetAnimationData()->GetChar()->GetInfo()->GetAnimIdByNameHash(
      CStringHashedCase(attractAnim).GetHash());
  mAnimBoids.reserve(32);
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), mAnimRes));
  if (particle != gkInvalidAssetId) {
    mParticleDesc = NParticleUtilsMP1::build_gen_description(particle, areaAssetId);
    mParticleGen = rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        scene, *mParticleDesc,
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                        mParticleData.mData)));
    mParticleGen->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
  Set_x1a8_29(true);
}

CWallCrawlerSwarmMP1::~CWallCrawlerSwarmMP1() {}

void* CWallCrawlerSwarmMP1::TypesMatch(int type) const {
  if (type == kTI_CWallCrawlerSwarmMP1) {
    return const_cast< CWallCrawlerSwarmMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

rstl::ncrc_ptr< CChar > CWallCrawlerSwarmMP1::BuildAnimBoid(CStateManager& mgr,
                                                            IMP1EntityBaseGOC& owner,
                                                            const CAnimResMPT& animRes) {
  const CGameArea& area = *owner.EntityGOC()->GetArea();
  const CObjectTag tag('CHPR', animRes.GetId(), owner.EntityGOC()->GetAreaAssetId(), nullptr);
  const TLockedToken< CCharInfo > info(gpResourceStore->GetObj(tag));
  const rstl::intrusive_ptr< NGame::SObjectInfo > object(NEW NGame::SObjectInfo());
  const CScale3f& scale = animRes.GetScale();
  object->mScale = CVector3f(scale.GetX(), scale.GetY(), scale.GetZ());

  const CStringHashedCase& name = animRes.GetCharacter();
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
  chr->EnableAudioEvents(false);
  chr->SetDebugName("Swarm Model without GOC");
  return chr;
}

void CWallCrawlerSwarmMP1::InitAnimBoids(const CStateManager& mgr) {
  CRandom16& random = GetOwnerGOC()->EntityGOC()->GetArea()->Random();
  for (int i = 0; i < 9; ++i) {
    rstl::optional_object< int > anim = mDefaultAnim;
    if (i == 8) {
      if (mLaunchAnim.valid()) {
        anim = mLaunchAnim;
      }
    } else if (i > 3) {
      if (mAttractAnim.valid()) {
        anim = mAttractAnim;
      }
    }
    const float duration = mAnimBoids[i]->GetAnimationDuration(*anim, nullptr);
    const CAnimPlaybackParms parms(uint(*anim), true);
    mAnimBoids[i]->PlayAnim(parms);
    mAnimBoids[i]->AdvanceAnim(duration * (float(i) / 16.f), &random);
  }
}

void CWallCrawlerSwarmMP1::ReserveBoidRenderProxies(int count) {
  mProxies.reserve(count);
  mXRayProxies.reserve(count);
  mInfraProxies.reserve(count);
}

void CWallCrawlerSwarmMP1::ConnectScriptEventSignals(CStateManager& mgr) {
  for (int i = 0; i < mAnimBoids.size(); ++i) {
    const rstl::ncrc_ptr< CChar > chr = mAnimBoids[i];
    if (chr->HasScriptEvents()) {
      chr->ConnectScriptSignal(&CWallCrawlerSwarmMP1::OnScriptEvent, this);
      if (SSharedNotifyData* shared = chr->UseSharedNotifyData()) {
        shared->mStateManager = &mgr;
      }
    }
  }
}

void CWallCrawlerSwarmMP1::AddDoorRepulsors(CStateManager& mgr) {
  {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = Area()->GameLogicMP1();
    const TPlatformAndDoorMP1List& doors = static_cast< const TPlatformAndDoorMP1List& >(
        *logic->GetGameObjectSmallList(kGOL_PlatformAndDoor));
    int count = 0;
    for (const IMP1EntityBaseGOC* it = doors.GetObjects().first(); it != nullptr;
         it = TPlatformAndDoorMP1List::TObjects::next(*it)) {
      if (const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(*it->GetEntityMP1())) {
        if (door->GetAreaId() == GetAreaId()) {
          ++count;
        }
      }
    }
    mDoorRepulsors.reserve(count);
  }
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = Area()->GameLogicMP1();
  const TPlatformAndDoorMP1List& doors = static_cast< const TPlatformAndDoorMP1List& >(
      *logic->GetGameObjectSmallList(kGOL_PlatformAndDoor));
  for (const IMP1EntityBaseGOC* it = doors.GetObjects().first(); it != nullptr;
       it = TPlatformAndDoorMP1List::TObjects::next(*it)) {
    if (const CScriptDoorMP1* door = TCastToConstPtr< CScriptDoorMP1 >(*it->GetEntityMP1())) {
      if (door->GetAreaId() == GetAreaId()) {
        const rstl::optional_object< CAABox > bounds = door->GetTouchBounds();
        if (bounds.valid()) {
          const float diagonal = (bounds->GetMinPoint() - bounds->GetMaxPoint()).Magnitude();
          mDoorRepulsors.push_back(CRepulsorMP1(bounds->GetCenterPoint(), 0.75f * diagonal));
        }
      }
    }
  }
}

void CWallCrawlerSwarmMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                           CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    mBoids.reserve(mNumBoids);
    for (int i = 0; i < mBoids.capacity(); ++i) {
      mBoids.push_back(CBoid(CTransform4f::skIdentity, i));
    }
    InitAnimBoids(mgr);
    ReserveBoidRenderProxies(mNumBoids);
    ConnectScriptEventSignals(mgr);
    SetDrawShadow(false);
    break;
  case kSM_InitializedInArea:
    AddDoorRepulsors(mgr);
    break;
  case kSM_Deleted:
    mProxies.clear();
    mXRayProxies.clear();
    mInfraProxies.clear();
    mAnimBoids.clear();
    for (auto it = mPartitionEmitters.begin(); it != mPartitionEmitters.end(); ++it) {
      if (*it != kInvalidUniqueId) {
        const TUniqueId id = *it;
        CAudioManager::UnregisterLeafEmitter(id.GetRaw(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
        mgr.ObjectManager().DeallocateUniqueId(id);
      }
    }
    break;
  default:
    break;
  }
}

bool CWallCrawlerSwarmMP1::FindBestSurface(const CStateManager& mgr,
                                           CWallCrawlerSurfaceIteratorMP1& iterator,
                                           const CVector3f& pos, float radius,
                                           CCollisionTriangle& triangle, CPlane& plane) {
  bool found = false;
  float minDistance = radius * radius;
  iterator.Reset();
  while (iterator.NextSurface(mgr)) {
    if (iterator.GetTriangle().valid()) {
      const float distance = __builtin_fabsf(iterator.GetPlane().GetHeight(pos));
      if (distance < minDistance && PointOnSurface(*iterator.GetTriangle(), pos, iterator.GetPlane())) {
        minDistance = distance;
        triangle = *iterator.GetTriangle();
        plane = iterator.GetPlane();
        found = true;
      }
    }
  }
  return found;
}

bool CWallCrawlerSwarmMP1::FindBestSurface(const rstl::reserved_vector< SSurfaceInfo, 100 >& surfaces,
                                           const CVector3f& pos, float radius,
                                           CCollisionTriangle& triangle, CPlane& plane) {
  bool found = false;
  float minDistance = radius;
  for (auto it = surfaces.begin(); it != surfaces.end(); ++it) {
    const float distance = __builtin_fabsf(it->mPlane.GetHeight(pos));
    if (distance < minDistance && PointOnSurface(it->mTriangle, pos, it->mPlane)) {
      minDistance = distance;
      triangle = it->mTriangle;
      plane = it->mPlane;
      found = true;
    }
  }
  return found;
}

CCollisionTriangle CWallCrawlerSwarmMP1::FindBestCollisionInBox(CStateManager& mgr,
                                                                const CVector3f& pos) {
  CCollisionTriangle result(CVector3f(0.f, 0.f, 0.f), CVector3f(-1.f, 0.f, 0.f),
                            CVector3f(0.f, 0.f, 1.f), CCollisionMaterial::DefaultCollisionMaterial());
  CPlane plane(CUnitVector3f(0.f, 1.f, 0.f), 0.f);
  const CAABox bounds = GetBoundingBox();
  const CVector3f extent(0.5f * (bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX()),
                         0.5f * (bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ()),
                         0.5f * (bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY()));
  for (float scale = 0.1f; scale < 1.f; scale += 0.1f) {
    const CAABox searchBounds(pos - extent * scale, pos + extent * scale);
    NPhysicsTypes::CPhysicsNearList nearList;
    NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), searchBounds, kInvalidPhysicsObjectId, nearList);
    CWallCrawlerSurfaceIteratorMP1 iterator(nearList, searchBounds, pos);
    if (FindBestSurface(mgr, iterator, pos, 2.f * (extent * scale).Magnitude(), result, plane)) {
      return result;
    }
  }
  return result;
}

void CWallCrawlerSwarmMP1::CreateBoid(CStateManager& mgr, int index) {
  const TUniqueId waypointId = GetWaypointForState(kSS_Patrol, mgr);
  if (const CScriptWaypointMP1* waypoint =
          TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(waypointId))) {
    const CVector3f pos = waypoint->GetTranslation();
    const CCollisionTriangle surface = FindBestCollisionInBox(mgr, pos);
    const CUnitVector3f normal = surface.GetNormal();
    const CVector3f projected = ProjectPointToPlane(pos, surface.GetPointA(), normal);
    const CVector3f translation = projected + normal * mBoidRadius;
    mBoids[index].mTransform = CTransform4f::Translate(translation);
    if (close_enough(CVector3f::Dot(CVector3f(0.f, 1.f, 0.f), normal), -1.f)) {
      mBoids[index].mTransform.SetRotation(
          CTransform4f::FromColumns(CVector3f::skLeftVector, CVector3f::skDownVector,
                                    CVector3f::skBackVector, CVector3f::skZeroVector));
    } else {
      mBoids[index].mTransform.SetRotation(
          LookAt(CVector3f::skUpVector, normal, CRelAngle::FromRadians(CMath::skPi)));
    }
    mBoids[index].mActive = true;
    mBoids[index].mVelocity = CVector3f(0.f, 0.f, 0.f);
    mBoids[index].mTargetWaypoint = waypointId;
    mBoids[index].mFramesNotOnSurface = 0;
    mBoids[index].mTimeToDie = 0.f;
    mBoids[index].mScarabExplodeTimerEnabled = false;
    mBoids[index].mHealth = mHealthInfo.GetHP();
    mBoids[index].mSurface = surface;
    mBoids[index].mTurnSpeed = skTurnSpeed;
    CreateBoidRenderProxies(mgr, *mAnimBoids[index % mAnimBoids.size()], index);
  }
}

void CWallCrawlerSwarmMP1::CreateBoidRenderProxies(CStateManager& mgr, const CChar& chr, int index) {
  if (mProxies.size() <= index) {
    const int count = index - mProxies.size();
    for (int i = 0; i <= count; ++i) {
      CSkinnedModelSceneNodeProxyMP1* const proxy = CreateBoidRenderProxy(
          chr.GetInfo()->GetId(), chr.GetInfo()->GetModelId(*chr.GetSelectedModelIdx()),
          chr.GetModelToWorld(), rstl::string_l("RenderProxyDefaultName"));
      proxy->Set92(10);
      mProxies.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(proxy));
      if (mXRay.second != CObjectId::Invalid()) {
        CSkinnedModelSceneNodeProxyMP1* const xray =
            CreateBoidRenderProxy(chr.GetInfo()->GetId(), mXRay.second, chr.GetModelToWorld(),
                                  rstl::string_l("CWallCrawlerSwarmMP1Proxy--XRay"));
        proxy->Set92(10); // sic
        mXRayProxies.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(xray));
      }
      if (mInfra.second != CObjectId::Invalid()) {
        CSkinnedModelSceneNodeProxyMP1* const infra =
            CreateBoidRenderProxy(chr.GetInfo()->GetId(), mInfra.second, chr.GetModelToWorld(),
                                  rstl::string_l("CWallCrawlerSwarmMP1Proxy--Infra"));
        infra->Set92(10);
        mInfraProxies.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(infra));
      }
    }
  }
}

CSkinnedModelSceneNodeProxyMP1*
CWallCrawlerSwarmMP1::CreateBoidRenderProxy(const CObjectId& requester, const CObjectId& model,
                                            const CTransform4f& xf, const rstl::string& name) {
  const CModelSceneNodeCreateData data(
      CRenderSceneNodeCreateData(name.c_str()), gpResourceStore, model, requester,
      CModelLightingData::Default(), NBakedLighting::SAtlasLookup(), SRenderMaterialOverrideData(),
      SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(), 0.f, uint(-1));
  return CSkinnedModelSceneNodeProxyMP1::Build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), data, xf, true,
      CSkinnedModelSceneNodeProxy::kST_Unknown1, NSkinnedModelSceneNode::ERenderBoundsSpace(0));
}

void CWallCrawlerSwarmMP1::CalculateRenderBounds() {
  const CAABox bounds = GetBoundingBox();
  SetRenderBounds(bounds);
}

CAABox CWallCrawlerSwarmMP1::GetBoundingBox() const {
  const CVector3f extent(0.75f * mBoundingBoxExtent.GetX(), 0.75f * mBoundingBoxExtent.GetY(),
                         0.75f * mBoundingBoxExtent.GetZ());
  return CAABox(-extent, extent).GetTransformedAABox(GetTransform());
}

rstl::optional_object< CAABox > CWallCrawlerSwarmMP1::GetTouchBounds() const { return mAabox; }

CVector3f CWallCrawlerSwarmMP1::ProjectPointToPlane(const CVector3f& point,
                                                    const CVector3f& planePoint,
                                                    const CVector3f& normal) {
  return point - CVector3f::Dot(point - planePoint, normal) * normal;
}

CVector3f CWallCrawlerSwarmMP1::ProjectVectorToPlane(const CVector3f& point,
                                                     const CVector3f& normal) {
  return point - CVector3f::Dot(point, normal) * normal;
}

bool CWallCrawlerSwarmMP1::PointOnSurface(const CCollisionTriangle& surface, const CVector3f& pos,
                                          const CPlane& plane) {
  const CVector3f projected = ProjectPointToPlane(pos, surface.GetPointA(), plane.GetNormal());
  for (int i = 0; i < 3; ++i) {
    const int next = i + 2;
    const int previous = next == 2 ? next : next - 3;
    const CVector3f edge2 = surface.GetPoint(previous) - surface.GetPoint(i);
    const CVector3f edge1 = projected - surface.GetPoint(i);
    const CVector3f cross = CVector3f::Cross(edge1, edge2);
    if (CVector3f::Dot(plane.GetNormal(), cross) < 0.f) {
      return false;
    }
  }
  return true;
}

bool CWallCrawlerSwarmMP1::CanRenderUnsorted(const CStateManager& mgr) const { return true; }

TUniqueId CWallCrawlerSwarmMP1::GetWaypointForState(EScriptObjectState state, CStateManager& mgr) {
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, state, kSM_Follow, true)) {
      return GameLogicMP1(mgr).GetIdForScript(it->mTarget);
    }
  }
  return kInvalidUniqueId;
}

CAABox CWallCrawlerSwarmMP1::BoxForPosition(int x, int y, int z, float margin) const {
  const CVector3f& min = mPartition.GetMinPoint();
  const CVector3f& max = mPartition.GetMaxPoint();
  const float sizeX = (max.GetX() - min.GetX()) / 10.f;
  const float sizeY = (max.GetY() - min.GetY()) / 10.f;
  const float sizeZ = (max.GetZ() - min.GetZ()) / 10.f;
  return CAABox(CVector3f(x * sizeX + min.GetX() - margin, z * sizeY + min.GetY() - margin,
                          y * sizeZ + min.GetZ() - margin),
                CVector3f((x + 1) * sizeX + min.GetX() + margin, (z + 1) * sizeY + min.GetY() + margin,
                          (y + 1) * sizeZ + min.GetZ() + margin));
}

int CWallCrawlerSwarmMP1::GetPartitionForPosition(const CVector3f& pos) const {
  const CAABox bounds = GetBoundingBox();
  const uint x = int((pos.GetX() - bounds.GetMinPoint().GetX()) / ((bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX()) / 10.f));
  const uint y = int((pos.GetZ() - bounds.GetMinPoint().GetZ()) / ((bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ()) / 10.f));
  const uint z = int((pos.GetY() - bounds.GetMinPoint().GetY()) / ((bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY()) / 10.f));
  if (x < 10 && y < 10 && z < 10) {
    const uint partition = x + y * 10 + z * 100;
    return partition < 1000 ? partition : -1;
  }
  return -1;
}

// The rest of the division by 100 isn't what is left of the partition, so the box is another one.
CAABox CWallCrawlerSwarmMP1::GetBoxForPartition(int partition) const {
  const int z = partition / 100;
  const int y = (partition - z) / 10;
  const int x = (partition - z) - y;
  return BoxForPosition(x, y, z, 0.f);
}

bool CWallCrawlerSwarmMP1::IsPartitionPlayingSound(int partition) const {
  const TUniqueId id = mPartitionEmitters[partition];
  if (id == kInvalidUniqueId) {
    return false;
  }
  const CAudioEmitterData* data =
      CAudioManager::GetEmitterData(id.GetRaw(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
  return data != nullptr && data->mUsed;
}

CWallCrawlerSwarmMP1::CBoid*
CWallCrawlerSwarmMP1::GetBoidClosestToPartitionCenter(int partition) const {
  if (uint(partition) >= 1000) {
    return nullptr;
  }
  CBoid* closest = mPartitionedBoidLists[partition];
  if (closest != nullptr) {
    const CVector3f center = GetBoxForPartition(partition).GetCenterPoint();
    float minDistance = (center - closest->GetTranslation()).MagSquared();
    for (CBoid* boid = closest->mNext; boid != nullptr; boid = boid->mNext) {
      const float distance = (center - boid->GetTranslation()).MagSquared();
      if (distance < minDistance) {
        minDistance = distance;
        closest = boid;
      }
    }
  }
  return closest;
}

int CWallCrawlerSwarmMP1::FindPartitionWithClosestHeadBoid(const CVector3f& pos) const {
  int result = -1;
  float minDistance = 3.4028235e38f;
  for (int x = 0; x < 10; ++x) {
    for (int y = 0; y < 10; ++y) {
      for (int z = 0; z < 10; ++z) {
        const int partition = x + y * 10 + z * 100;
        if (const CBoid* boid = mPartitionedBoidLists[partition]) {
          const float distance = (boid->GetTranslation() - pos).MagSquared();
          if (distance < minDistance) {
            minDistance = distance;
            result = partition;
          }
        }
      }
    }
  }
  return result;
}

int CWallCrawlerSwarmMP1::FindBestPartitionForLocomotionSound(CStateManager& mgr) {
  const CVector3f camera = GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr).GetTranslation();
  float minDistance = 3.4028235e38f;
  uint closest = -1;
  for (int i = 0; i < 1000; ++i) {
    if (mPartitionedBoidLists[i] != nullptr) {
      const float distance = (GetBoxForPartition(i).GetCenterPoint() - camera).MagSquared();
      if (distance < minDistance) {
        minDistance = distance;
        closest = i;
      }
    }
  }
  if (closest < 1000) {
    if (!IsPartitionPlayingSound(closest)) {
      return closest;
    }
    int total = 0;
    rstl::vector< rstl::pair< int, int > > counts;
    for (int i = 0; i < 1000; ++i) {
      if (const CBoid* boid = mPartitionedBoidLists[i]) {
        int count = 1; // one more than there are
        for (; boid != nullptr; boid = boid->mNext) {
          ++count;
        }
        rstl::reserve_by_doubling(counts, ulong(long(counts.size())) + 1, 1);
        counts.push_back(rstl::pair< int, int >(i, count));
        total += count;
      }
    }
    int left = Area()->Random().RangeI(0, total - 1);
    for (int i = 0; i < counts.size(); ++i) {
      if (left < counts[i].second) {
        return counts[i].first;
      }
      left -= counts[i].second;
    }
  }
  return -1;
}

void CWallCrawlerSwarmMP1::PlayLocomotionSound(CStateManager& mgr, const CObjectId& sfx) {
  CTransform4f xf = CTransform4f::skIdentity;
  const uint partition = FindBestPartitionForLocomotionSound(mgr);
  TUniqueId emitter = kInvalidUniqueId;
  if (partition >= 1000) {
    if (mOutlierBoidList == nullptr) {
      return;
    }
    emitter = GetOwnerGOC()->GetEntityUniqueId();
    xf = mOutlierBoidList->GetTransform();
  } else {
    xf = GetBoidClosestToPartitionCenter(partition)->GetTransform();
    emitter = mPartitionEmitters[partition];
    if (!IsPartitionPlayingSound(partition)) {
      CAudioManager::UpdateLeafEmitter(mPartitionEmitters[partition].GetRaw(),
                                       GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), xf);
    }
  }
  const int volume = mNumBoids > 0 ? mCrawlingBoids * 44 / mNumBoids + 83 : 83;
  NMP1AudioUtils::CSfxManager::AddEmitter(sfx, *GetOwnerGOC(), emitter, xf, CVector3f::skZeroVector,
                                          uchar(volume), true, false, 0x7f, 0);
}

void CWallCrawlerSwarmMP1::OnScriptEvent(void* data, const CAnimScriptNotify& notify) {
  CWallCrawlerSwarmMP1& swarm = *static_cast< CWallCrawlerSwarmMP1* >(data);
  if (!swarm.mPlaySounds) {
    return;
  }
  CObjectId sfx = CObjectId::Invalid();
  if (notify.GetType() == 0) {
    const uint value = notify.GetValue();
    if (value == swarm.mLocomotionEvent1.GetId()) {
      sfx = swarm.mLocomotionSfx1;
    } else if (value == swarm.mLocomotionEvent2.GetId()) {
      sfx = swarm.mLocomotionSfx2;
    } else if (value == swarm.mLocomotionEvent3.GetId()) {
      sfx = swarm.mLocomotionSfx3;
    }
  }
  if (sfx != CObjectId::Invalid()) {
    swarm.PlayLocomotionSound(*notify.GetStateManager(), sfx);
  }
}

void CWallCrawlerSwarmMP1::UpdatePartition(CStateManager& mgr) {
  mPartitionedBoidLists.clear();
  for (int i = 0; i < 1000; ++i) {
    mPartitionedBoidLists.push_back(nullptr);
  }
  mOutlierBoidList = nullptr;
  const CAABox bounds = GetBoundingBox();
  const CVector3f extent = bounds.GetMaxPoint() - bounds.GetMinPoint();
  const CVector3f size(extent.GetX() / 10.f, extent.GetY() / 10.f, extent.GetZ() / 10.f);
  for (auto it = mBoids.begin(); it != mBoids.end(); ++it) {
    if (it->GetActive()) {
      const CVector3f delta = it->GetTranslation() - bounds.GetMinPoint();
      const int x = int(delta.GetX() / size.GetX());
      const int y = int(delta.GetZ() / size.GetZ());
      const int z = int(delta.GetY() / size.GetY());
      const int index = x + 10 * y + 100 * z;
      if (index < 0 || index >= 1000 || x < 0 || x >= 10 || y < 0 || y >= 10 || z < 0 || z >= 10) {
        it->mNext = mOutlierBoidList;
        mOutlierBoidList = &*it;
      } else {
        it->mNext = mPartitionedBoidLists[index];
        mPartitionedBoidLists[index] = &*it;
      }
    }
  }
  for (int i = 0; i < 1000; ++i) {
    if (const CBoid* boid = mPartitionedBoidLists[i]) {
      if (mPartitionEmitters[i] == kInvalidUniqueId) {
        const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
        mPartitionEmitters[i] = id;
        CAudioManager::RegisterLeafEmitter(NAudioManager::EEmitterCategory(1), id.GetRaw(),
                                           GetOwnerGOC()->EntityGOC()->GetAreaAssetId(),
                                           boid->GetTransform(), mBoidRadius);
      }
    }
  }
}

CWallCrawlerSwarmMP1::CBoid* CWallCrawlerSwarmMP1::GetListAt(const CVector3f& pos) {
  const CVector3f delta = pos - mPartition.GetMinPoint();
  const uint index = int(delta.GetX() / ((mPartition.GetMaxPoint().GetX() - mPartition.GetMinPoint().GetX()) / 10.f)) +
                     int(delta.GetZ() / ((mPartition.GetMaxPoint().GetZ() - mPartition.GetMinPoint().GetZ()) / 10.f)) * 10 +
                     int(delta.GetY() / ((mPartition.GetMaxPoint().GetY() - mPartition.GetMinPoint().GetY()) / 10.f)) * 100;
  if (index >= 1000) {
    return mOutlierBoidList;
  }
  return mPartitionedBoidLists[index];
}

void CWallCrawlerSwarmMP1::BuildBoidNearList(
    const CBoid& boid, float radius,
    rstl::reserved_vector< CBoid*, 50 >& nearList) {
  CBoid* other = GetListAt(boid.GetTranslation());
  const CVector3f pos = boid.GetTranslation();
  while (other != nullptr && nearList.size() < 50) {
    const float distance = (other->GetTranslation() - pos).MagSquared();
    if (distance != 0.f && distance < radius) {
      nearList.push_back(other);
    }
    other = other->mNext;
  }
}

void CWallCrawlerSwarmMP1::ApplySeparation(
    CBoid& boid,
    const rstl::reserved_vector< CBoid*, 50 >& nearList, CVector3f& ahead) {
  if (nearList.size() > 0) {
    CVector3f closest(0.f, 0.f, 0.f);
    float minDistance = 3.4028235e38f;
    for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
      const CVector3f delta = boid.GetTranslation() - (*it)->GetTranslation();
      const float distance = delta.MagSquared();
      if (distance != 0.f && distance < minDistance) {
        minDistance = distance;
        closest = (*it)->GetTranslation();
      }
    }
    ApplySeparation(boid, closest, mSeparationRadius, mSeparationMagnitude, ahead);
  }
}

void CWallCrawlerSwarmMP1::ApplySeparation(CBoid& boid, const CVector3f& pos,
                                           float radius, float magnitude, CVector3f& ahead) {
  const CVector3f delta = boid.GetTranslation() - pos;
  if (delta.IsNormalizable()) {
    const float distance = delta.MagSquared();
    const float radiusSquared = radius * radius;
    if (distance < radiusSquared) {
      const float factor = 1.f - distance / radiusSquared;
      ahead += factor * delta.AsNormalized() * magnitude;
    }
  }
}

void CWallCrawlerSwarmMP1::ApplyCohesion(
    CBoid& boid,
    const rstl::reserved_vector< CBoid*, 50 >& nearList, CVector3f& ahead) {
  if (nearList.size() > 0) {
    CVector3f center(0.f, 0.f, 0.f);
    for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
      center += (*it)->GetTranslation();
    }
    center = (1.f / nearList.size()) * center;
    ApplyCohesion(boid, center, mSeparationRadius, mCohesionMagnitude, ahead);
  }
}

void CWallCrawlerSwarmMP1::ApplyCohesion(CBoid& boid, const CVector3f& pos,
                                         float radius, float magnitude, CVector3f& ahead) {
  const CVector3f delta = pos - boid.GetTranslation();
  if (delta.IsNormalizable()) {
    const float distance = delta.MagSquared();
    const float radiusSquared = radius * radius;
    const float factor = distance > radiusSquared ? 1.f : distance / radiusSquared;
    ahead += factor * delta.AsNormalized() * magnitude;
  }
}

void CWallCrawlerSwarmMP1::ApplyAttraction(CBoid& boid, const CVector3f& pos,
                                           float radius, float magnitude, CVector3f& ahead) {
  const CVector3f delta = pos - boid.GetTranslation();
  if (delta.IsNormalizable()) {
    const float distance = delta.MagSquared();
    const float radiusSquared = radius * radius;
    const float factor = distance > radiusSquared ? 0.f : 1.f - distance / radiusSquared;
    ahead += factor * delta.AsNormalized() * magnitude;
  }
}

void CWallCrawlerSwarmMP1::ApplyAlignment(
    CBoid& boid,
    const rstl::reserved_vector< CBoid*, 50 >& nearList, CVector3f& ahead) {
  if (nearList.size() > 0) {
    CVector3f direction(0.f, 0.f, 0.f);
    for (auto it = (nearList.begin()); it != nearList.end(); ++it) {
      direction += (*it)->GetTransform().GetColumn(2);
    }
    direction = (1.f / nearList.size()) * direction;
    const float angle =
        CVector3f::GetAngleDiff(boid.GetTransform().GetColumn(2), direction) / CMath::skPi;
    ahead += angle * (mAlignmentWeight * direction);
  }
}

void CWallCrawlerSwarmMP1::ApplyContainment(CBoid& boid,
                                            const rstl::reserved_vector< CBoid*, 50 >& nearList,
                                            CVector3f& ahead) {
  const CAABox bounds = GetBoundingBox();
  const CVector3f predicted = boid.GetTranslation() + boid.mVelocity * 1.5f;
  if (!bounds.PointInside(predicted)) {
    float minDistance = 3.4028235e38f;
    int face = 0;
    for (int i = 0; i < 6; ++i) {
      const CTri tri = bounds.GetTri(CAABox::EBoxFaceId(i), 0);
      const CPlane plane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
      const float distance = plane.GetHeight(predicted);
      if (distance >= 0.f && distance < minDistance) {
        minDistance = distance;
        face = i;
      }
    }
    const CTri tri = bounds.GetTri(CAABox::EBoxFaceId(face), 0);
    const CPlane plane(tri.GetPointA(), tri.GetPointB(), tri.GetPointC());
    const float distance = plane.GetHeight(predicted);
    const float factor = distance > 5.f ? 1.f : 5.f / (distance + 0.00001f);
    ahead -= plane.GetNormal() * factor;
  }
}

void CWallCrawlerSwarmMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const bool thermalHot = gameLogic.GetThermalFlag() == 0;
  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  if (gameLogic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
    flags = CModelFlagsMPT::AlphaBlended(0.3f);
  }
  const TProxies* proxies = &mProxies;
  switch (CModelDataMP1::GetRenderingModel(mgr)) {
  case NModelDataMP1::kWM_ThermalHot:
    if (mInfra.second != CObjectId::Invalid()) {
      proxies = &mInfraProxies;
    }
    break;
  case NModelDataMP1::kWM_XRay:
    if (mXRay.second != CObjectId::Invalid()) {
      proxies = &mXRayProxies;
    }
    break;
  default:
    break;
  }
  const CPlayerStateMP1::EPlayerVisorMP1 visor = gameLogic.GetPlayerState()->GetActiveVisor(mgr);
  for (int i = 0; i < mPartitionedBoidLists.size(); ++i) {
    for (CBoid* boid = mPartitionedBoidLists[i]; boid != nullptr; boid = boid->mNext) {
      if (boid->mInFrustum && boid->mActive) {
        RenderBoid(mgr, boid, thermalHot, flags, proxies, visor == CPlayerStateMP1::kPV_XRay);
      }
    }
  }
  for (CBoid* boid = mOutlierBoidList; boid != nullptr; boid = boid->mNext) {
    if (boid->mInFrustum && boid->mActive) {
      RenderBoid(mgr, boid, thermalHot, flags, proxies, visor == CPlayerStateMP1::kPV_XRay);
    }
  }
}

// The game calls it.
[[gnu::noinline]] void CWallCrawlerSwarmMP1::RenderBoid(const CStateManager& mgr, CBoid* boid, bool thermalHot,
                                      const CModelFlagsMPT& flags, const TProxies* proxies,
                                      bool xray) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  uint index = boid->mIndex & 3;
  if (boid->mLaunched) {
    index = 8;
  } else if (boid->mTimeToDie > 0.f) {
    index = 9;
  } else if (boid->mScarabExplodeTimerEnabled || boid->mNearPlayer) {
    index += 4;
  }
  const rstl::ncrc_ptr< CSkinnedModelSceneNodeProxyMP1 >& proxy = (*proxies)[boid->mIndex];
  proxy->SetTransform(boid->GetTransform());
  proxy->SetCharRenderData(mAnimBoids[index]->GetRender()->GetRenderData());
  if (thermalHot) {
    const SModelThermalParams params =
        SModelThermalParams::OverrideWithThermalHeat(flags.GetColor().GetAlpha(), GetThermalHeat());
    proxy->QueueRenderThermal(*gameLogic.RenderCommandState(), params, flags);
  } else if (xray) {
    proxy->QueueRenderXRay(*gameLogic.RenderCommandState(), skXRayColor);
  } else {
    proxy->QueueRenderDefault_Unsorted(*gameLogic.RenderCommandState(), flags);
  }
}

CAdvancementDeltas CWallCrawlerSwarmMP1::UpdateAnimationForAnimBoid(float dt, bool playSounds,
                                                                    CRandom16& random, CChar* chr) {
  mPlaySounds = playSounds;
  chr->SetPlaybackRate(mAnimPlaybackSpeed);
  chr->AdvanceAnim(dt, &random);
  CAdvancementDeltas deltas;
  uchar parts = 0;
  if (const CCoordsNoScale* movement = chr->GetAdvanceMovement(parts)) {
    deltas = CAdvancementDeltas(movement->GetTranslation(), movement->GetRotation());
  }
  chr->AdvanceEffects(dt, NParticle::TUpdateFlags(1));
  chr->BuildPose();
  CCharRender& render = *chr->Render();
  CAnimRenderDataRef data = chr->GetInfo()->AllocRenderData(chr->GetPose(), render.GetRenderData());
  if (const CAABox* bounds = render.RenderBounds()->Update(chr)) {
    data->SetBounds(*bounds);
  }
  render.SetRenderData(data);
  return deltas;
}

void CWallCrawlerSwarmMP1::MoveBoid(CBoid& boid, CVector3f offset, float dt) {
  boid.mVelocity = (1.f / dt) * (boid.GetTransform().Rotate(offset) * 1.5f);
  CVector3f move = boid.mVelocity * dt;
  if (boid.mSurface.valid()) {
    const CCollisionTriangle& surface = *boid.mSurface;
    if (CVector3f::Cross(surface.GetPointB() - surface.GetPointA(),
                         surface.GetPointC() - surface.GetPointA())
            .IsNormalizable()) {
      const CPlane plane(surface.GetPointA(), surface.GetPointB(), surface.GetPointC());
      if (PointOnSurface(surface, boid.GetTranslation(), plane)) {
        move = ProjectVectorToPlane(move, surface.GetNormal());
      }
    }
  }
  boid.mTransform.AddTranslation(move);
}

void CWallCrawlerSwarmMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  mPartition = GetBoundingBox();
  if (!GetActive()) {
    return;
  }
  SetNotInSortedLists(true);
  mBoidGenCooldownTimer -= dt;
  mCrabDamageCooldownTimer -= dt;
  ++mThinkCounter;
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = gameLogic.AreaGameLogic(GetAreaId());
  if (area->GetOcclusionState() != NGameAreaMP1::kOS_Visible) {
    if (mOccludedTimer > 0.f) {
      mOccludedTimer -= dt;
    }
    if (mOccludedTimer <= 0.f) {
      return;
    }
    if (mThinkCounter & 2) {
      return;
    }
  } else {
    mOccludedTimer = 7.f;
  }
  UpdateParticles(dt);
  mLockOnIdx = GetLockOnIndex(mgr);
  SetTargetable(mLockOnIdx != -1);
  if (mLockOnIdx == -1) {
    RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
  } else {
    AddMaterial(kMT_Target, kMT_Orbit, mgr);
  }
  while ((mMaxCreatedBoids == 0 || mCreatedBoids < mMaxCreatedBoids) &&
         mBoidGenCooldownTimer <= 0.f) {
    bool created = false;
    for (int i = 0; i < mBoids.size(); ++i) {
      if (!mBoids[i].GetActive()) {
        CreateBoid(mgr, i);
        ++mCreatedBoids;
        mBoidGenCooldownTimer += 1.f / mBoidGenRate;
        created = true;
        break;
      }
    }
    if (!created) {
      mBoidGenCooldownTimer += 1.f / mBoidGenRate;
      break;
    }
  }
  UpdatePartition(mgr);
  rstl::reserved_vector< SSurfaceInfo, 100 > surfaces;
  uint count = 0;
  mAabox = GetBoundingBox();
  for (int x = 0; x < 10; ++x) {
    for (int y = 0; y < 10; ++y) {
      for (int z = 0; z < 10; ++z) {
        CBoid* boid = mPartitionedBoidLists[x + y * 10 + z * 100];
        if (boid != nullptr) {
          const CAABox box = BoxForPosition(x, y, z, 0.5f + mBoidRadius);
          NPhysicsTypes::CPhysicsNearList nearList;
          NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), box, kInvalidPhysicsObjectId, nearList);
          CWallCrawlerSurfaceIteratorMP1 iterator(nearList, box, box.GetCenterPoint());
          surfaces.clear();
          int length = 0;
          for (const CBoid* it = boid; it != nullptr; it = it->mNext) {
            ++length;
          }
          if (length > 1) {
            while (iterator.NextSurface(mgr)) {
              if (surfaces.size() == 100) {
                surfaces.clear();
                break;
              }
              if (iterator.GetTriangle().valid()) {
                const CCollisionTriangle& triangle = *iterator.GetTriangle();
                CAABox bounds(triangle.GetPointA(), triangle.GetPointA());
                bounds.AccumulateBounds(triangle.GetPointB());
                bounds.AccumulateBounds(triangle.GetPointC());
                if (bounds.DoBoundsOverlap(box)) {
                  const SSurfaceInfo surface = {triangle, iterator.GetPlane()};
                  surfaces.push_back(surface);
                }
              }
            }
          }
          for (; boid != nullptr; boid = boid->mNext) {
            ++count;
            if (boid->GetActive()) {
              if (mFlavor == kWCT_Scarab) {
                const CVector3f extent = mScarabBoxMargin * CVector3f(1.f, 1.f, 1.f);
                mAabox.AccumulateBounds(boid->GetTranslation() + extent);
                mAabox.AccumulateBounds(boid->GetTranslation() - extent);
              } else {
                mAabox.AccumulateBounds(boid->GetTranslation());
              }
            }
            if (((mThinkCounter & 1) == (count & 1) && boid->mActive && boid->mTimeToDie < 0.1f) ||
                boid->mLaunched) {
              UpdateBoid(mgr, iterator, surfaces, dt, *boid);
            }
          }
        }
      }
    }
  }
  surfaces.clear();
  for (CBoid* boid = mOutlierBoidList; boid != nullptr; boid = boid->mNext) {
    ++count;
    if (boid->GetActive()) {
      mAabox.AccumulateBounds(boid->GetTranslation());
    }
    if (((mThinkCounter & 1) == (count & 1) && boid->mActive && boid->mTimeToDie < 0.1f) ||
        boid->mLaunched) {
      const CVector3f pos = boid->GetTranslation();
      const CVector3f extent = (1.5f + (0.5f + mBoidRadius)) * CVector3f(1.f, 1.f, 1.f);
      const CAABox box(pos - extent, pos + extent);
      NPhysicsTypes::CPhysicsNearList nearList;
      NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), box, kInvalidPhysicsObjectId, nearList);
      CWallCrawlerSurfaceIteratorMP1 iterator(nearList, box, pos);
      UpdateBoid(mgr, iterator, surfaces, dt, *boid);
    }
  }
  CRandom16& random = GetOwnerGOC()->EntityGOC()->GetArea()->Random();
  int crawling = 0;
  int index = 0;
  bool normalModels[4] = {false, false, false, false};
  bool attractModels[4] = {false, false, false, false};
  for (auto it = mBoids.begin(); it != mBoids.end(); ++it, ++index) {
    if (it->mActive && !it->mLaunched) {
      if (it->mScarabExplodeTimerEnabled || it->mNearPlayer) {
        attractModels[index & 3] = true;
      } else {
        normalModels[index & 3] = true;
        ++crawling;
      }
    }
  }
  mCrawlingBoids = crawling;
  if (mLaunchAnim.valid()) {
    UpdateAnimationForAnimBoid(dt, false, random, mAnimBoids[8].get());
  }
  for (int i = 0; i < 4; ++i) {
    const CAdvancementDeltas normalDelta =
        UpdateAnimationForAnimBoid(dt, normalModels[i], random, mAnimBoids[i].get());
    const CAdvancementDeltas attractDelta =
        UpdateAnimationForAnimBoid(dt, attractModels[i], random, mAnimBoids[i + 4].get());
    for (int j = i; j < mBoids.size(); j += 4) {
      CBoid& boid = mBoids[j];
      if (boid.mActive) {
        if (boid.mLaunched) {
          boid.mTransform.AddTranslation(dt * boid.mVelocity);
        } else if (boid.mTimeToDie > 0.f) {
          boid.mTimeToDie -= dt;
          if (mBoids[j].mTimeToDie < 0.7f * Area()->Random().Float()) {
            KillBoid(mBoids[j], mgr, 1.f, 0.05f, true);
          }
        } else if (boid.mScarabExplodeTimerEnabled || boid.mNearPlayer) {
          MoveBoid(boid, attractDelta.mPosDelta, dt);
        } else {
          MoveBoid(boid, normalDelta.mPosDelta, dt);
        }
      }
    }
  }
  if (mFlavor == kWCT_Crab) {
    const CVector3f playerPos = gameLogic.GetPlayer()->GetTranslation();
    for (auto it = mBoids.begin(); it != mBoids.end(); ++it) {
      if (it->mActive && close_enough(it->mTimeToDie, 0.f) && !it->mLaunched) {
        it->mNearPlayer = (playerPos - it->GetTranslation()).Magnitude() < mAttractionRadius;
      }
    }
  }
  if (mFlavor == kWCT_Parasite && mMaxLaunches > 0) {
    const CVector3f target = gameLogic.GetPlayer()->GetTranslation() + CVector3f(0.f, 1.f, 0.f);
    for (auto it = mDoorRepulsors.begin(); it != mDoorRepulsors.end(); ++it) {
      if ((it->mCenter - target).MagSquared() < it->mMagnitude * it->mMagnitude) {
        return;
      }
    }
    int launched = 0;
    for (auto it = mBoids.begin(); it != mBoids.end(); ++it) {
      if (it->mActive && it->mLaunched) {
        ++launched;
      }
    }
    if (launched < mMaxLaunches) {
      for (auto it = mBoids.begin(); it != mBoids.end() && launched < mMaxLaunches; ++it) {
        if (it->mActive && close_enough(it->mTimeToDie, 0.f) && !it->mLaunched &&
            (it->GetTranslation() - target).MagSquared() < 18.f * 18.f &&
            Area()->Random().Float() <= PORT_PER_TICK(0.02f)) {
          const CVector3f pos = it->GetTranslation();
          const float distance = (target - pos).Magnitude();
          if (!gameLogic.RayStaticIntersection(pos, (target - pos) / distance, distance, skSolidFilter)
                  .IsValid()) {
            LaunchParasiteBoid(*it, target);
            ++launched;
          }
        }
      }
    }
  }
}

void CWallCrawlerSwarmMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  bool active = false;
  for (auto it = mBoids.begin(); it != mBoids.end(); ++it) {
    if (it->mActive) {
      it->mInFrustum =
          frustum.SphereInFrustumPlanes(CSphere(it->GetTranslation(), 2.f * mBoidRadius));
      active = true;
    } else {
      it->mInFrustum = false;
    }
  }
  SetPreRenderClipped(!active);
  if (mParticleGen.get() != nullptr && mUpdateRenderState) {
    mParticleGen->HACK_ForceUpdateRenderState(CParticleGen::kR_Yes);
    mUpdateRenderState = false;
  }
}

void CWallCrawlerSwarmMP1::AddToRenderer(const CFrustumPlanes& p1, const CStateManager& mgr) const {
  if (GetActive()) {
    RenderParticles(mgr);
    if (!GetPreRenderClipped()) {
      if (CanRenderUnsorted(mgr)) {
        Render(mgr);
      } else {
        EnsureRendered(mgr);
      }
    }
  }
}

void CWallCrawlerSwarmMP1::UpdateBoid(CStateManager& mgr, CWallCrawlerSurfaceIteratorMP1& iterator,
                                      const rstl::reserved_vector< SSurfaceInfo, 100 >& surfaces,
                                      float dt, CBoid& boid) {
  if (boid.mScarabExplodeTimerEnabled) {
    if (mFlavor == kWCT_Scarab) {
      if (boid.mSurface.valid()) {
        // It lies down on what it has hit.
        const CUnitVector3f normal = boid.mSurface->GetNormal();
        if (CVector3f::Dot(normal, CVector3f(0.f, 1.f, 0.f)) <
            CVector3f::Dot(boid.GetTransform().GetColumn(1), CVector3f(0.f, 1.f, 0.f))) {
          boid.mTurnSpeed += (0.f - boid.mTurnSpeed) * (1.f - powf(1.f - 0.99f, dt / 0.15f));
          const CVector3f up = boid.GetTransform().GetColumn(1);
          boid.mTransform.SetTranslation(boid.GetTranslation() - up * mBoidRadius);
          boid.mTransform = LookAt(up, normal, CRelAngle::FromRadians(boid.mTurnSpeed * dt))
                                .MultiplyIgnoreTranslation(boid.GetTransform());
          boid.mTransform.AddTranslation(boid.GetTransform().GetColumn(1) * mBoidRadius);
        }
      }
      if (boid.mTimeToExplode > 0.f) {
        boid.mTimeToExplode -= 2.f * dt;
        if (boid.mTimeToExplode <= 0.f) {
          Explode(boid, mgr);
        }
      }
    }
  } else if (boid.mLaunched) {
    const float boidRadius = mBoidRadius;
    const float speed = boid.mVelocity.Magnitude();
    float distance = speed * dt;
    CVector3f pos = boid.GetTranslation();
    const CVector3f direction = close_enough(speed, 0.f) ? -boid.GetTransform().GetColumn(2)
                                                         : -boid.mVelocity / speed;
    const CVector3f step = boidRadius * direction;
    bool found = false;
    while (distance >= 0.f && !found) {
      CCollisionTriangle surface(CVector3f(-1.f, 0.f, 0.f), CVector3f(0.f, 0.f, 1.f),
                                 CVector3f(0.f, 1.f, 0.f),
                                 CCollisionMaterial::DefaultCollisionMaterial());
      CPlane plane(CUnitVector3f(0.f, 1.f, 0.f), 0.f);
      const CVector3f offset = mFlavor == kWCT_Scarab
                                   ? mBoidRadius * -boid.GetTransform().GetColumn(1)
                                   : CVector3f(0.f, 0.f, 0.f);
      const CVector3f predicted = pos + boid.mVelocity * dt + offset;
      if (FindBestSurface(mgr, iterator, predicted, 2.f * boidRadius, surface, plane) &&
          boid.mRemainingLaunchNotOnSurfaceFrames == 0) {
        boid.mSurface = surface;
        if (mFlavor == kWCT_Scarab) {
          boid.mTransform.SetTranslation(predicted - offset);
        } else {
          boid.mTransform = LookAt(boid.GetTransform().GetColumn(1), plane.GetNormal(),
                                   CRelAngle::FromRadians(CMath::skPi))
                                .MultiplyIgnoreTranslation(boid.GetTransform());
          boid.mTransform.SetTranslation(predicted);
        }
        const float height = plane.GetHeight(predicted) - 0.01f;
        boid.mTransform.SetTranslation(boid.GetTranslation() - plane.GetNormal() * height);
        boid.mFramesNotOnSurface = 0;
        boid.mLaunched = false;
        if (mFlavor == kWCT_Scarab) {
          boid.mScarabExplodeTimerEnabled = true;
          boid.mTimeToExplode = mScarabTimeToExplode;
          NMP1AudioUtils::CSfxManager::AddEmitter(mScatterSfx, *GetOwnerGOC(), boid.GetTransform(),
                                                  CVector3f::skZeroVector, true, false, 0x7f,
                                                  ushort(GetAreaId().Value()));
        } else {
          boid.mTransform.AddTranslation(boidRadius * plane.GetNormal());
        }
        found = true;
      }
      distance -= boidRadius;
      pos += step;
    }
    if (!found) {
      const float gravity = mFlavor == kWCT_Scarab ? 3.f * CPhysicsActorMP1::kGravityAccel
                                                   : CPhysicsActorMP1::kGravityAccel;
      boid.mVelocity += gravity * CVector3f(0.f, -1.f, 0.f) * dt;
      if (boid.mRemainingLaunchNotOnSurfaceFrames != 0) {
        boid.mRemainingLaunchNotOnSurfaceFrames -= PORT_SIXTIETHS;
      }
      if (mFlavor == kWCT_Scarab && boid.mVelocity.IsNormalizable()) {
        boid.mTransform = LookAt(boid.GetTransform().GetColumn(1), -boid.mVelocity.AsNormalized(),
                                 CRelAngle::FromRadians(CMath::skPi))
                              .MultiplyIgnoreTranslation(boid.GetTransform());
      }
    }
  } else if (boid.mFramesNotOnSurface >= 30) {
    boid.mActive = false;
  } else {
    const float boidRadius = mBoidRadius;
    const CVector3f pos = boid.GetTranslation();
    bool found = false;
    CCollisionTriangle surface(CVector3f(-1.f, 0.f, 0.f), CVector3f(0.f, 0.f, 1.f),
                               CVector3f(0.f, 1.f, 0.f),
                               CCollisionMaterial::DefaultCollisionMaterial());
    CPlane plane(CUnitVector3f(0.f, 1.f, 0.f), 0.f);
    const CVector3f predicted = pos + boid.mVelocity * dt * 1.5f;
    const bool hit = surfaces.size() != 0
                         ? FindBestSurface(surfaces, predicted, 2.f * boidRadius, surface, plane)
                         : FindBestSurface(mgr, iterator, predicted, 2.f * boidRadius, surface, plane);
    if (hit) {
      boid.mSurface = surface;
      boid.mTransform = LookAt(boid.GetTransform().GetColumn(1), plane.GetNormal(),
                               CRelAngle::FromDegrees(dt * 180.f))
                            .MultiplyIgnoreTranslation(boid.GetTransform());
      const float height = plane.GetHeight(boid.GetTranslation());
      if (height <= 1.5f * mBoidRadius) {
        boid.mTransform.SetTranslation(boid.GetTranslation() -
                                       (height - boidRadius - 0.01f) * plane.GetNormal());
        boid.mFramesNotOnSurface = 0;
        found = true;
      }
    }
    if (!found) {
      boid.mSurface.clear();
      const float angularSpeed = boid.mVelocity.Magnitude() / boidRadius;
      boid.mTransform = LookAt(boid.GetTransform().GetColumn(1), boid.GetTransform().GetColumn(2),
                               CRelAngle::FromRadians(angularSpeed * dt))
                            .MultiplyIgnoreTranslation(boid.GetTransform());
      ++boid.mFramesNotOnSurface;
    }
    rstl::reserved_vector< CBoid*, 50 > nearList;
    BuildBoidNearList(boid, mSeparationRadius, nearList);
    CVector3f ahead = 0.3f * boid.GetTransform().GetColumn(2);
    for (int i = 0; i < 8; ++i) {
      switch (i) {
      case 0:
        for (auto it = mDoorRepulsors.begin(); it != mDoorRepulsors.end(); ++it) {
          if ((it->mCenter - boid.GetTranslation()).MagSquared() < it->mMagnitude * it->mMagnitude) {
            ApplySeparation(boid, it->mCenter, it->mMagnitude, 4.5f, ahead);
          }
        }
        break;
      case 4:
        ApplySeparation(boid, nearList, ahead);
        break;
      case 5:
        MoveToWayPoint(boid, mgr, ahead);
        break;
      case 6:
        ApplyCohesion(boid, nearList, ahead);
        break;
      case 7:
        ApplyAlignment(boid, nearList, ahead);
        break;
      case 3:
        ApplyAttraction(boid, GameLogicMP1(mgr).GetPlayer()->GetTranslation(), mAttractionRadius,
                        mAttractionMagnitude, ahead);
        break;
      default:
        break;
      }
      if (ahead.MagSquared() >= 9.f) {
        break;
      }
    }
    const CVector3f projected = ProjectVectorToPlane(ahead, boid.GetTransform().GetColumn(1));
    boid.mTransform = LookAt(boid.GetTransform().GetColumn(2), projected.AsNormalized(),
                             CRelAngle::FromRadians(dt * CMath::skPi))
                          .MultiplyIgnoreTranslation(boid.GetTransform());
  }
}

void CWallCrawlerSwarmMP1::LaunchParasiteBoid(CBoid& boid, const CVector3f& target) {
  boid.mSurface.clear();
  const CVector3f pos = boid.GetTranslation();
  static float attackTime = 2.f * CMath::SqrtF(2.5f / CPhysicsActorMP1::kGravityAccel);
  static float attackVelocity = 15.f / attackTime;
  const float gravity = -CPhysicsActorMP1::kGravityAccel;
  const CVector3f difference = target - pos;
  const float height = difference.GetY();
  CVector3f delta(difference.GetX(), 0.f, difference.GetZ());
  const float distance = delta.Magnitude();
  boid.mTransform.SetRotation(CTransform4f::skIdentity);
  boid.mTransform = LookAt(boid.GetTransform().GetColumn(2), delta.AsNormalized(),
                           CRelAngle::FromRadians(CMath::skPi))
                        .MultiplyIgnoreTranslation(boid.GetTransform());
  CVector3f velocity = boid.GetTransform().GetColumn(2) * attackVelocity;
  velocity.SetY(0.5f * attackVelocity);
  if (distance > 1.1920929e-07f) {
    delta = delta / distance;
    const float dot = CVector3f::Dot(delta, velocity);
    if (dot > 1.1920929e-07f) {
      float time = 0.f;
      const bool below = height < 0.f;
      float positive, negative;
      if (CSteeringBehaviorsMP1::SolveQuadratic(gravity, velocity.GetY(), -height, positive,
                                                negative)) {
        time = below ? negative : positive;
      }
      if (!below) {
        time += distance / dot;
      }
      if (time < 10.f) {
        const CVector3f flatVelocity = (distance / time) * delta;
        velocity.SetX(0.6f * flatVelocity.GetX());
        velocity.SetZ(0.6f * flatVelocity.GetZ());
        velocity.SetY(-(0.5f * gravity * time - height / time));
      }
    }
  }
  boid.mVelocity = velocity;
  boid.mLaunched = true;
  boid.mRemainingLaunchNotOnSurfaceFrames = 1;
  NMP1AudioUtils::CSfxManager::AddEmitter(mLaunchSfx, *GetOwnerGOC(), boid.GetTransform(),
                                          CVector3f::skZeroVector, true, false, 0x7f,
                                          ushort(GetAreaId().Value()));
}

void CWallCrawlerSwarmMP1::LaunchScarabBoid(CBoid& boid, CStateManager& mgr) {
  boid.mSurface.clear();
  boid.mVelocity = CVector3f(0.f, 0.f, 0.f);
  const float angle = Area()->Random().Float() * (2.f * CMath::skPi);
  const float speed = Area()->Random().Float() * mScarabScatterXYVelocity;
  boid.mVelocity.SetX(CMath::FastCosR(angle) * speed);
  boid.mVelocity.SetZ(speed * CMath::FastSinR(angle));
  if (boid.mVelocity.IsNormalizable()) {
    boid.mTransform = LookAt(boid.GetTransform().GetColumn(1), -boid.mVelocity.AsNormalized(),
                             CRelAngle::FromRadians(CMath::skPi))
                          .MultiplyIgnoreTranslation(boid.GetTransform());
  }
  boid.mLaunched = true;
  boid.mRemainingLaunchNotOnSurfaceFrames = 5;
  NMP1AudioUtils::CSfxManager::AddEmitter(mLaunchSfx, *GetOwnerGOC(), boid.GetTransform(),
                                          CVector3f::skZeroVector, true, false, 0x7f,
                                          ushort(GetAreaId().Value()));
}

void CWallCrawlerSwarmMP1::MoveToWayPoint(CBoid& boid, CStateManager& mgr,
                                          CVector3f& ahead) {
  if (CScriptWaypointMP1* waypoint =
          TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(boid.mTargetWaypoint))) {
    if ((waypoint->GetTranslation() - boid.GetTranslation()).MagSquared() <
        mWaypointGoalRadius * mWaypointGoalRadius) {
      boid.mTargetWaypoint = waypoint->NextWaypoint(mgr);
      if (boid.mTargetWaypoint == kInvalidUniqueId) {
        if (mFlavor == kWCT_Scarab) {
          LaunchScarabBoid(boid, mgr);
        } else {
          boid.mActive = false;
          return;
        }
      } else {
        waypoint =
            TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(boid.mTargetWaypoint));
      }
    }
    ahead +=
        (waypoint->GetTranslation() - boid.GetTranslation()).AsNormalized() * mMoveToWaypointWeight;
  }
}

void CWallCrawlerSwarmMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  CActorMP1::Touch(actor, mgr);
  if (const CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(actor)) {
    const CDamageInfoMP1& damage = projectile->GetCurrentDamageInfo();
    if (mDamageVulnerability.WeaponHurts(damage.GetWeaponMode(), CDamageVulnerabilityMP1::kRD_No)) {
      const rstl::optional_object< CAABox > touchBounds = projectile->GetTouchBounds();
      if (touchBounds.valid()) {
        const CAABox projectileBounds = *touchBounds;
        const float radius = 0.1f + mTouchRadius;
        const float radiusSq = radius * radius;
        const CVector3f extent = radiusSq * CVector3f(1.f, 1.f, 1.f);
        for (auto it = (mBoids.begin()); it != mBoids.end(); ++it) {
          if (it->GetActive()) {
            const CVector3f pos = it->GetTranslation();
            const CAABox bounds(pos - extent, pos + extent);
            if (bounds.DoBoundsOverlap(projectileBounds)) {
              it->mHealth -= damage.GetDamage(mDamageVulnerability);
              if (it->mHealth <= 0.f) {
                KillBoid(*it, mgr, 1.f, 0.1f, true);
              }
            }
          }
        }
      }
    }
  }
  if (const CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(actor)) {
    const float radius = close_enough(mPlayerTouchRadius, 0.f) ? mTouchRadius : mPlayerTouchRadius;
    const CAABox playerBounds = *player->GetTouchBounds();
    const CVector3f scarabExtent = mScarabBoxMargin * CVector3f(1.f, 1.f, 1.f);
    const CVector3f extent(radius, radius, radius);
    for (auto it = (mBoids.begin()); it != mBoids.end(); ++it) {
      if (it->mActive && it->mTimeToDie <= 0.f) {
        if (mFlavor == kWCT_Scarab && it->mScarabExplodeTimerEnabled) {
          const CAABox bounds =
              CAABox(it->GetTranslation() - scarabExtent, it->GetTranslation() + scarabExtent);
          if (playerBounds.DoBoundsOverlap(bounds)) {
            Explode(*it, mgr);
            SetProximityFuses(it->GetTranslation(), 0.5f, 0.5f, 2.5f);
          }
        }
        const CAABox bounds = CAABox(it->GetTranslation() - extent, it->GetTranslation() + extent);
        if (playerBounds.DoBoundsOverlap(bounds)) {
          if (it->mLaunched && mFlavor == kWCT_Parasite) {
            GameLogicMP1(mgr).ApplyDamage(
                mgr, GetUniqueId(), GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
                CDamageInfoMP1(CWeaponModeMP1(kWT_AI), 0.00002f, 0.f, 0.f, CObjectId::Invalid(),
                               1.f, CDataEnumValue::Invalid(), false),
                NStateManagerLogicDefaults::default_damage_filter(),
                NStateManagerLogicDefaults::default_knockback_dir(),
                rstl::optional_object< CVector3f >(), true);
            KillBoid(*it, mgr, 0.f, 1.f, false);
          } else if (mFlavor == kWCT_Scarab) {
            Explode(*it, mgr);
          } else if (mCrabDamageCooldownTimer <= 0.f) {
            GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(),
                                          mCrabDamage,
                                          NStateManagerLogicDefaults::default_damage_filter(),
                                          NStateManagerLogicDefaults::default_knockback_dir(),
                                          rstl::optional_object< CVector3f >(), true);
            mCrabDamageCooldownTimer = mCrabDamageCooldown;
            break;
          }
        }
      }
    }
  }
}

int CWallCrawlerSwarmMP1::GetLockOnIndex(const CStateManager& mgr) const {
  const CTransform4f& cameraXf =
      GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetTransform();
  const CVector3f cameraPos = cameraXf.GetTranslation();
  const CVector3f cameraForward = cameraXf.GetColumn(2);
  if (mLockOnIdx != -1) {
    const CBoid& boid = mBoids[mLockOnIdx];
    if (boid.GetActive()) {
      const CVector3f delta = boid.GetTranslation() - cameraPos;
      const float distance = delta.Magnitude();
      const CVector3f dir = delta / distance;
      if (CVector3f::Dot(cameraForward, dir) > 0.9238795f) {
        if (!GameLogicMP1(mgr).RayStaticIntersection(cameraPos, dir, distance, skSolidFilter).IsValid()) {
          return mLockOnIdx;
        }
      }
    }
    return -1;
  }
  float maxDot = 0.5f;
  int index = 0;
  int result = -1;
  const float maxDistance = GameLogicMP1(mgr).GetPlayer()->GetOrbitMaxTargetDistance(mgr);
  const float maxDistanceSq = maxDistance * maxDistance;
  for (auto it = mBoids.begin(); it != mBoids.end(); ++it, ++index) {
    if (it->GetActive()) {
      const CVector3f delta = it->GetTranslation() - cameraPos;
      if (delta.MagSquared() > maxDistanceSq) {
        continue;
      }
      if (delta.IsNormalizable()) {
        const float dot = CVector3f::Dot(cameraForward, delta.AsNormalized());
        if (dot > maxDot) {
          result = index;
          maxDot = dot;
        }
      }
    }
  }
  return result;
}

void CWallCrawlerSwarmMP1::ApplyRadiusDamage(CVector3f pos, const CDamageInfoMP1& info,
                                             CStateManager& mgr) {
  const float radiusSquared = info.GetRadius() * info.GetRadius();
  for (auto it = (mBoids.begin()); it != mBoids.end(); ++it) {
    if (it->GetActive()) {
      const CVector3f boidPos = it->GetTranslation();
      if ((boidPos - pos).MagSquared() < radiusSquared) {
        it->mHealth -= info.GetRadiusDamage(mDamageVulnerability);
        if (it->mHealth <= 0.f) {
          KillBoid(*it, mgr, 1.f, 0.1f, true);
        }
      }
    }
  }
}

void CWallCrawlerSwarmMP1::SetProximityFuses(const CVector3f& pos, float radius, float minTime,
                                            float maxTime) {
  const float radiusSquared = radius * radius;
  for (auto it = (mBoids.begin()); it != mBoids.end(); ++it) {
    if (it->GetActive() && it->mTimeToDie <= 0.f) {
      const float distanceSquared = (it->GetTranslation() - pos).MagSquared();
      if (distanceSquared < radiusSquared) {
        const float time = (distanceSquared / radiusSquared) * (maxTime - minTime) + minTime;
        if (it->mTimeToExplode > time || it->mTimeToExplode == 0.f) {
          it->mTimeToExplode = time;
        }
      }
    }
  }
}

void CWallCrawlerSwarmMP1::Explode(CBoid& boid, CStateManager& mgr) {
  CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  KillBoid(boid, mgr, 0.f, 1.f, true);
  gameLogic.ApplyDamageToWorld(mgr, GetUniqueId(), *this, boid.GetTranslation(), mScarabExplodeDamage,
                               CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player)));
}

CVector3f CWallCrawlerSwarmMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  if (mLockOnIdx == -1) {
    return mLastOrbitPosition;
  }
  return mLastOrbitPosition + dt * mBoids[mLockOnIdx].mVelocity;
}

CVector3f CWallCrawlerSwarmMP1::GetOrbitPosition(const CStateManager& mgr) const {
  if (mLockOnIdx == -1) {
    return mLastOrbitPosition;
  }
  mLastOrbitPosition = mBoids[mLockOnIdx].GetTranslation();
  return mLastOrbitPosition;
}

float CWallCrawlerSwarmMP1::GetScanObjectIndicatorOffset(const CStateManager& mgr) const {
  return close_enough(mPlayerTouchRadius, 0.f) ? mTouchRadius : mPlayerTouchRadius;
}

CVector3f CWallCrawlerSwarmMP1::GetTranslationForScanRange(const CStateManager& mgr) const {
  return GetOrbitPosition(mgr);
}

void CWallCrawlerSwarmMP1::KillBoid(CBoid& boid, CStateManager& mgr, float deathRattleChance,
                                    float deadChance, bool effect) {
  mLastKilledOffset = boid.GetTranslation();
  if (effect) {
    AddParticle(boid.GetTransform());
  }
  boid.mActive = false;
  const float deadRoll = Area()->Random().Float();
  const float deathRattleRoll = Area()->Random().Float();
  if (deathRattleRoll < deathRattleChance) {
    SendScriptMsgs(kSS_DeathRattle, mgr, kSM_None);
  }
  if (deadRoll < deadChance) {
    SendScriptMsgs(kSS_Dead, mgr, kSM_None);
  }
}

void CWallCrawlerSwarmMP1::AddParticle(const CTransform4f& xf) {
  if (mParticleGen.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_translation(*mParticleGen, xf.GetTranslation());
    NParticleUtilsMP1::
        elementgen_force_recursive_particle_creation_after_external_transform_data_was_set(
            *mParticleGen);
    mUpdateRenderState = true;
  }
}

void CWallCrawlerSwarmMP1::UpdateParticles(float dt) {
  if (mParticleGen.get() != nullptr) {
    mParticleGen->Update(dt, NParticle::TUpdateFlags(1));
  }
}

void CWallCrawlerSwarmMP1::RenderParticles(const CStateManager& mgr) const {
  if (mParticleGen.get() != nullptr) {
    GameLogicMP1(mgr).AddParticleGen(*mParticleGen, 0.f);
  }
}

void CWallCrawlerSwarmMP1::FreezeCollision(const CMarkerGridMP1& grid, float duration) {
  const float radius = mTouchRadius * mTouchRadius;
  const float xy = radius + 0.3f;
  const float z = radius + 0.5f;
  for (auto it = (mBoids.begin()); it != mBoids.end(); ++it) {
    if (it->GetActive()) {
      const CVector3f extent(xy, z, xy);
      const CAABox bounds = CAABox(it->GetTranslation() - extent, it->GetTranslation() + extent);
      if (grid.AABoxTouchesData(bounds, 1)) {
        it->mTimeToDie = 1.f;
      }
    }
  }
}
