#include "MetroidPrime/Enemies/CSnakeWeedSwarmMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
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
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NRenderThermalVisor.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "libm.h"

static const CIncludeExcludeCollisionFilterMP1 skGroundFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

void* CSnakeWeedSwarmMP1::TypesMatch(int type) const {
  if (type == kTI_CSnakeWeedSwarmMP1) {
    return const_cast< CSnakeWeedSwarmMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

CSnakeWeedSwarmMP1::CBoid::CBoid(const CVector3f& pos, float depth, float speed, float scale)
: mPos(pos), mState(kSWBS_Raising), mDepth(depth), mSpeed(speed), mScale(scale) {}

void CSnakeWeedSwarmMP1::CBoid::SetBoidState(ESnakeWeedBoidState state) { mState = state; }
CSnakeWeedSwarmMP1::ESnakeWeedBoidState CSnakeWeedSwarmMP1::CBoid::GetBoidState() const {
  return mState;
}
const CVector3f& CSnakeWeedSwarmMP1::CBoid::GetLocation() const { return mPos; }
float CSnakeWeedSwarmMP1::CBoid::GetTimeOut() const { return mTimeOut; }
void CSnakeWeedSwarmMP1::CBoid::SetTimeOut(float time) { mTimeOut = time; }
float CSnakeWeedSwarmMP1::CBoid::GetDepth() const { return mDepth; }
void CSnakeWeedSwarmMP1::CBoid::SetDepth(float depth) { mDepth = depth; }
float CSnakeWeedSwarmMP1::CBoid::GetSpeed() const { return mSpeed; }
void CSnakeWeedSwarmMP1::CBoid::SetSpeed(float speed) { mSpeed = speed; }
float CSnakeWeedSwarmMP1::CBoid::GetSize() const { return mScale; }

CSnakeWeedSwarmMP1::CSnakeWeedSwarmMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CVector3f& pos,
                                       const CVector3f& scale, const CAnimResMPT& animRes,
                                       const CActorParametersMP1& actor, float spacing, float height, float variance,
                                       float weaponDamageRadius, float maxPlayerDistance, float loweredTime,
                                       float loweredTimeVariation, float maxDepth, float speed, float speedVariation,
                                       float slopeAngle, float scaleMin, float scaleMax, float distanceBelowGround,
                                       const CDamageInfoMP1& damage, float f, CObjectId sound1, CObjectId sound2,
                                       CObjectId sound3, CObjectId id1, int i, CObjectId id2, float g)
: CActorMP1(info, CTransform4f::Translate(pos), CModelDataMP1(), CMaterialListMP1(kMT_Trigger, kMT_NonSolidDamageable),
            actor, kInvalidUniqueId)
, mParticleData(mgr)
, mScale(scale)
, mBoidSpacing(spacing)
, mHeight(height)
, mVariance(variance)
, mWeaponDamageRadius(weaponDamageRadius)
, mMaxPlayerDistance(maxPlayerDistance)
, mLoweredTime(loweredTime)
, mLoweredTimeVariation(loweredTimeVariation)
, mMaxDepth(maxDepth)
, mSpeed(speed)
, mSpeedVariation(speedVariation)
, mCosSlopeAngle(cosf((CMath::skPi / 180.f) * slopeAngle))
, mScaleMin(scaleMin)
, mScaleMax(scaleMax)
, mDistanceBelowGround(distanceBelowGround)
, x264_(0)
, mHasGround(false)
, mPlayerTouching(false)
, mTouchBounds(CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f)))
, mDamageInfo(damage)
, mDefaultAnim(-1)
, mInfra(actor.GetInfra())
, mXRay(actor.GetXRay())
, mBoidPositions(NEW rstl::vector< CVector3f >())
, mBoidPlacement(NEW rstl::vector< EBoidPlacement >())
, mSfx1(sound1)
, mSfx2(sound2)
, mSfx3(sound3)
, mParticleCount(i)
, x404_(g)
, mParticleTimer(0.f) {
  const CObjectId& areaAssetId = info.GetOwner()->EntityGOC()->GetAreaAssetId();
  const rstl::ncrc_ptr< CSceneProxy >& scene = info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy();
  const CModelDataMP1 model(mgr, *GetOwnerGOC(), animRes, CAnimDataMP1::ETransformMode(1),
                            CModelLightingDataMP1::FromParams(actor));
  mDefaultAnim =
      model.GetAnimationData()->GetChar()->GetInfo()->GetAnimIdByNameHash(animRes.GetDefaultAnim().GetHash());
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), animRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), animRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), animRes));
  mAnimBoids.push_back(BuildAnimBoid(mgr, *GetOwnerGOC(), animRes));
  if (id1 != gkInvalidAssetId) {
    mParticleGenDesc1 = rstl::auto_ptr< TLockedToken< CGenDescription > >(
        NEW TLockedToken< CGenDescription >(NParticleUtilsMP1::build_gen_description(id1, areaAssetId)));
    mParticleGen1 = rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        scene, *mParticleGenDesc1,
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)));
  }
  if (id2 != gkInvalidAssetId) {
    mParticleGenDesc2 = rstl::auto_ptr< TLockedToken< CGenDescription > >(
        NEW TLockedToken< CGenDescription >(NParticleUtilsMP1::build_gen_description(id2, areaAssetId)));
    mParticleGen2 = rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        scene, *mParticleGenDesc2,
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)));
  }
}

rstl::ncrc_ptr< CChar > CSnakeWeedSwarmMP1::BuildAnimBoid(CStateManager& mgr,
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
  chr->SetDebugName("SnakeWeed Swarm Model without GOC");
  return chr;
}

CSnakeWeedSwarmMP1::~CSnakeWeedSwarmMP1() {}

void CSnakeWeedSwarmMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    InitAnimBoids(mgr);
    break;
  case kSM_Deleted:
    if (mSfxHandle.IsValid()) {
      mSfxHandle.Stop();
      mSfxHandle.SetNull();
    }
    mProxies.clear();
    mXRayProxies.clear();
    mAnimBoids.clear();
    break;
  }
}

void CSnakeWeedSwarmMP1::InitAnimBoids(const CStateManager& mgr) {
  CRandom16& random = GetOwnerGOC()->EntityGOC()->GetArea()->Random();
  for (int i = 0; i < 4; ++i) {
    const float duration = mAnimBoids[i]->GetAnimationDuration(*mDefaultAnim, nullptr);
    const CAnimPlaybackParms parms(uint(*mDefaultAnim), true);
    mAnimBoids[i]->PlayAnim(parms);
    mAnimBoids[i]->AdvanceAnim(duration * (float(i) / 4.f), &random);
  }
}

void CSnakeWeedSwarmMP1::ReserveBoidRenderProxies(int count) {
  mProxies.reserve(count);
  mXRayProxies.reserve(count);
}

void CSnakeWeedSwarmMP1::CreateBoidRenderProxies(CStateManager& mgr, const CChar& chr, int index) {
  if (mProxies.size() <= index) {
    const int count = index - mProxies.size();
    for (int i = 0; i <= count; ++i) {
      CSkinnedModelSceneNodeProxyMP1* const proxy = CreateBoidRenderProxy(
          chr.GetInfo()->GetId(), chr.GetInfo()->GetModelId(*chr.GetSelectedModelIdx()), chr.GetModelToWorld(),
          rstl::string_l("SnakeWeedRenderProxy"));
      proxy->SetActive(false);
      mProxies.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(proxy));
      if (mXRay.second != CObjectId::Invalid()) {
        CSkinnedModelSceneNodeProxyMP1* const xray =
            CreateBoidRenderProxy(chr.GetInfo()->GetId(), mXRay.second, chr.GetModelToWorld(),
                                  rstl::string_l("SnakeWeedRenderProxy--XRay"));
        xray->SetActive(false);
        mXRayProxies.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(xray));
      }
    }
  }
}

CSkinnedModelSceneNodeProxyMP1*
CSnakeWeedSwarmMP1::CreateBoidRenderProxy(const CObjectId& requester, const CObjectId& model,
                                            const CTransform4f& xf, const rstl::string& name) {
  const CModelSceneNodeCreateData data(
      CRenderSceneNodeCreateData(name.c_str()), gpResourceStore, model, requester,
      CModelLightingData::Default(), NBakedLighting::SAtlasLookup(), SRenderMaterialOverrideData(),
      SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(), 0.f, uint(-1));
  return CSkinnedModelSceneNodeProxyMP1::Build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), data, xf, true,
      CSkinnedModelSceneNodeProxy::kST_Unknown1, NSkinnedModelSceneNode::ERenderBoundsSpace(1));
}

CAABox CSnakeWeedSwarmMP1::GetBoundingBox() const {
  const CVector3f scale = mScale * 0.75f;
  return CAABox(GetTranslation() - scale, GetTranslation() + scale);
}

rstl::optional_object< CAABox > CSnakeWeedSwarmMP1::GetTouchBounds() const {
  if (!mHasGround) {
    return rstl::optional_object< CAABox >();
  }
  return mTouchBounds;
}

void CSnakeWeedSwarmMP1::UpdateTouchBounds() {
  if (mBoids.size() > 0) {
    mTouchBounds = CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
    const float radius = mWeaponDamageRadius;
    for (auto it = mBoids.begin(); it != mBoids.end(); ++it) {
      mTouchBounds.AccumulateBounds(it->GetLocation() - CVector3f(radius, radius, radius));
      mTouchBounds.AccumulateBounds(it->GetLocation() + CVector3f(radius, radius, radius));
    }
  } else {
    mTouchBounds = CAABox(GetTranslation(), GetTranslation());
  }
  SetNotInSortedLists(true);
}

void CSnakeWeedSwarmMP1::Think(float dt, CStateManager& mgr) {
  CEntityMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }
  if (mParticleGen1.get() != nullptr) {
    mParticleGen1->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mParticleGen2.get() != nullptr) {
    mParticleGen2->Update(dt, NParticle::TUpdateFlags(1));
  }
  mParticleTimer -= dt;
  bool emitParticle = false;
  if (mParticleTimer < 0.f) {
    mParticleTimer = 0.f;
    emitParticle = true;
  }
  if (!mHasGround) {
    CreateSwarm(mgr);
  }
  if (mHasGround && mBoidPositions.get() != nullptr && mBoidPositions->size() > 0) {
    FloodFill(mgr, static_cast< int >(mBoidPlacement->size() * dt) + 1);
  }
  CRandom16& random = GetOwnerGOC()->EntityGOC()->GetArea()->Random();
  for (int i = 0; i < 4; ++i) {
    UpdateAnimationForAnimBoid(dt, random, mAnimBoids[i].get());
  }
  int raisedBoids = 0;
  for (auto it = mBoids.begin(); it != mBoids.end(); ++it) {
    CBoid& boid = *it;
    switch (boid.GetBoidState()) {
    case kSWBS_Raised:
      ++raisedBoids;
      if (emitParticle) {
        AddContinuousParticles(boid.GetLocation());
      }
      break;
    case kSWBS_Raising:
      boid.SetDepth(boid.GetDepth() - boid.GetSpeed() * dt);
      if (boid.GetDepth() <= 0.f) {
        boid.SetDepth(0.f);
        boid.SetBoidState(kSWBS_Raised);
      }
      break;
    case kSWBS_Lowered:
      boid.SetTimeOut(boid.GetTimeOut() - dt);
      if (boid.GetTimeOut() <= 0.f) {
        boid.SetBoidState(kSWBS_Raising);
        NMP1AudioUtils::CSfxManager::AddEmitter(mSfx3, *GetOwnerGOC(), CTransform4f::Translate(boid.GetLocation()),
                                                CVector3f::skZeroVector, true, false, 0x7f,
                                                ushort(GetAreaId().Value()));
        AddRetreatParticles(boid.GetLocation());
      }
      break;
    case kSWBS_Lowering:
      boid.SetDepth(boid.GetDepth() + boid.GetSpeed() * dt);
      if (boid.GetDepth() > mMaxDepth * boid.GetSize()) {
        boid.SetDepth(mMaxDepth * boid.GetSize());
        boid.SetTimeOut(mLoweredTimeVariation * Area()->Random().Float() + mLoweredTime);
        boid.SetBoidState(kSWBS_Lowered);
      }
      break;
    }
  }
  if (mParticleGen1.get() != nullptr) {
    mParticleGen1->HACK_ForceUpdateRenderState(CParticleGen::kR_No);
  }
  if (mParticleGen2.get() != nullptr) {
    mParticleGen2->HACK_ForceUpdateRenderState(CParticleGen::kR_No);
  }
  if (raisedBoids > 0) {
    if (!mSfxHandle.IsValid()) {
      mSfxHandle = NMP1AudioUtils::CSfxManager::AddEmitter(mSfx1, *GetOwnerGOC(), GetTransform(),
                                                           CVector3f::skZeroVector, true, true, 0x7f,
                                                           ushort(GetAreaId().Value()));
    }
  } else if (mSfxHandle.IsValid()) {
    mSfxHandle.Stop();
    mSfxHandle.SetNull();
  }
  if (mPlayerTouching) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.ApplyDamage(mgr, GetUniqueId(), logic.GetPlayer()->GetUniqueId(), GetUniqueId(),
                      mDamageInfo.MakeScaledForTime(dt), NStateManagerLogicDefaults::default_damage_filter(),
                      NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(), true);
  }
  mPlayerTouching = false;
}

void CSnakeWeedSwarmMP1::CreateSwarm(CStateManager& mgr) {
  const CAABox box = GetBoundingBox();
  const CVector3f pos = box.GetCenterPoint();
  const CVector3f down(-0.f, -1.f, 0.f);
  const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
      pos, down, box.GetMaxPoint().GetY() - box.GetMinPoint().GetY(), skGroundFilter);
  if (result.IsValid()) {
    mBoids.reserve(GetGridWidth() * GetGridDepth());
    mBoidPositions->reserve(GetGridWidth() * GetGridDepth());
    mBoidPlacement->resize(GetGridWidth() * GetGridDepth(), kBP_None);
    mBoidPositions->push_back(result.GetPoint());
    ReserveBoidRenderProxies(GetGridWidth() * GetGridDepth());
    mHasGround = true;
  }
}

void CSnakeWeedSwarmMP1::FloodFill(CStateManager& mgr, int count) {
  const int width = GetGridWidth();
  for (int i = 0; i < count && mBoidPositions->size() > 0; ++i) {
    const CVector3f pos = mBoidPositions->back();
    mBoidPositions->pop_back();
    const CVector2i grid = GetGridPosition(pos);
    if (PlaceSnakeWeedAtPoint(pos, mgr)) {
      (*mBoidPlacement)[grid.GetX() + width * grid.GetY()] = kBP_Placed;
      PushBackPoint(CVector3f(pos.GetX(), pos.GetY(), pos.GetZ() - mBoidSpacing));
      PushBackPoint(CVector3f(pos.GetX(), pos.GetY(), pos.GetZ() + mBoidSpacing));
      PushBackPoint(CVector3f(pos.GetX() - mBoidSpacing, pos.GetY(), pos.GetZ()));
      PushBackPoint(CVector3f(pos.GetX() + mBoidSpacing, pos.GetY(), pos.GetZ()));
    } else {
      (*mBoidPlacement)[grid.GetX() + width * grid.GetY()] = kBP_Invalid;
    }
  }
  UpdateTouchBounds();
  if (mBoidPositions->size() == 0) {
    mBoidPositions.reset();
    mBoidPlacement.reset();
  }
}

void CSnakeWeedSwarmMP1::UpdateAnimationForAnimBoid(float dt, CRandom16& random, CChar* chr) {
  chr->AdvanceAnim(dt, &random);
  chr->EnableAudioEvents(true);
  chr->AdvanceEffects(dt, NParticle::TUpdateFlags(1));
  chr->BuildPose();
  CCharRender& render = *chr->Render();
  render.SetRenderData(chr->GetInfo()->AllocRenderData(chr->GetPose(), render.GetRenderData()));
}

void CSnakeWeedSwarmMP1::AddContinuousParticles(const CVector3f& pos) {
  if (mParticleGen2.get()) {
    mParticleGen2->SetParticleEmission(true, CParticleGen::kR_Yes);
    NParticleUtilsMP1::elementgen_set_translation(*mParticleGen2, pos);
    NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(*mParticleGen2, 1);
    mParticleGen2->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
}

void CSnakeWeedSwarmMP1::AddRetreatParticles(const CVector3f& pos) {
  if (mParticleGen1.get()) {
    mParticleGen1->SetParticleEmission(true, CParticleGen::kR_Yes);
    NParticleUtilsMP1::elementgen_set_translation(*mParticleGen1, pos);
    NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(*mParticleGen1, mParticleCount);
    mParticleGen1->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
}

void CSnakeWeedSwarmMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(actor)) {
    if (projectile->GetCurrentDamageInfo().GetWeaponMode().GetType() != kWT_AI) {
      ScareSnakeWeeds(mgr, projectile->GetTranslation(), mWeaponDamageRadius);
    }
  }
  if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(actor)) {
    for (auto it = (mBoids.begin()); it != mBoids.end(); ++it) {
      if ((it->GetLocation() - player->GetTranslation()).Magnitude() < mMaxPlayerDistance &&
          it->GetBoidState() == kSWBS_Raised) {
        GameLogicMP1(mgr).DeliverScriptMsg(player, kInvalidUniqueId, kSM_InSnakeWeed);
        mPlayerTouching = true;
        if (mDamageInfo.GetDamage() > 0.f) {
          player->SetX16e1(true);
        }
        return;
      }
    }
  }
}

void CSnakeWeedSwarmMP1::ScareSnakeWeeds(CStateManager& mgr, const CVector3f& pos, float radius) {
  const float radiusSquared = radius * radius;
  for (auto it = (mBoids.begin()); it != mBoids.end(); ++it) {
    CBoid& boid = *it;
    if ((boid.GetLocation() - pos).MagSquared() < radiusSquared &&
        (boid.GetBoidState() == kSWBS_Raised || boid.GetBoidState() == kSWBS_Raising)) {
      boid.SetBoidState(kSWBS_Lowering);
      boid.SetSpeed(mSpeedVariation * Area()->Random().Float() + mSpeed);
      NMP1AudioUtils::CSfxManager::AddEmitter(mSfx2, *GetOwnerGOC(), CTransform4f::Translate(boid.GetLocation()),
                                              CVector3f::skZeroVector, true, false, 0x7f,
                                              ushort(GetAreaId().Value()));
      AddRetreatParticles(boid.GetLocation());
    }
  }
  if (mParticleGen1.get() != nullptr) {
    mParticleGen1->HACK_ForceUpdateRenderState(CParticleGen::kR_No);
  }
}

void CSnakeWeedSwarmMP1::ApplyRadiusDamage(CVector3f pos, const CDamageInfoMP1& info,
                                           CStateManager& mgr) {
  EWeaponType type = info.GetWeaponMode().GetType();
  if (type == kWT_Bomb || type == kWT_PowerBomb) {
    ScareSnakeWeeds(mgr, pos, info.GetRadius());
  }
}

void CSnakeWeedSwarmMP1::CalculateRenderBounds() { SetRenderBounds(GetBoundingBox()); }

void CSnakeWeedSwarmMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  SetPreRenderClipped(!frustum.BoxInFrustumPlanes(mTouchBounds));
}

void CSnakeWeedSwarmMP1::RenderBoid(const CStateManager& mgr, int index, const CBoid& boid) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CModelDataMP1::EWhichModel which = CModelDataMP1::GetRenderingModel(mgr);
  mProxies[index]->SetActive(false);
  if (!mXRayProxies.empty()) {
    mXRayProxies[index]->SetActive(false);
  }
  const TProxies& proxies = which == NModelDataMP1::kWM_XRay && !mXRayProxies.empty() ? mXRayProxies : mProxies;
  CSkinnedModelSceneNodeProxyMP1& proxy = *proxies[index];
  proxy.SetActive(true);
  const rstl::ncrc_ptr< CChar >& chr = mAnimBoids[index & 3];
  CVector3f scale(boid.GetSize(), boid.GetSize(), boid.GetSize());
  if (chr->GetPose().HasCharToLocal()) {
    scale = CVector3f::ByElementMultiply(scale, chr->Pose()->CharToLocal().GetScale());
  }
  const CVector3f pos = boid.GetLocation() - CVector3f(-0.f, boid.GetDepth(), 0.f);
  proxy.SetTransform(CTransform4f::Translate(pos) * CTransform4f::Scale(scale));
  proxy.SetCharRenderData(chr->GetRender()->GetRenderData());
  proxy.SetActive(true);
  const CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  if (which != NModelDataMP1::kWM_ThermalHot) {
    proxy.QueueRenderDefault_Unsorted(*logic.RenderCommandState(), flags);
  }
}

void CSnakeWeedSwarmMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  if (GetPreRenderClipped()) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mParticleGen1.get() != nullptr) {
    logic.AddParticleGen(*mParticleGen1, 0.f);
  }
  if (mParticleGen2.get() != nullptr) {
    logic.AddParticleGen(*mParticleGen2, 0.f);
  }
  int index = 0;
  for (auto it = mBoids.begin(); it != mBoids.end(); ++it, ++index) {
    RenderBoid(mgr, index, *it);
  }
  if (CModelDataMP1::GetRenderingModel(mgr) == NModelDataMP1::kWM_ThermalHot) {
    QueueRenderBoidThermalInstances(mgr, CModelFlagsMPT::Normal());
  }
}

void CSnakeWeedSwarmMP1::QueueRenderBoidThermalInstances(const CStateManager& mgr, const CModelFlagsMPT& flags) const {
  CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
  const SModelThermalParams params =
      SModelThermalParams::OverrideWithThermalHeat(flags.GetColor().GetAlpha(), GetThermalHeat());
  NRenderThermalVisor::TInstances instances;
  instances.reserve(mProxies.size());
  for (auto it = mProxies.begin(); it != mProxies.end(); ++it) {
    if (it->get() != nullptr) {
      instances.push_back((*it)->GetNode());
    }
  }
  if (!instances.empty()) {
    NRenderThermalVisor::queue_render_thermal_instances(state, rstl::move(instances), params, flags);
  }
}

int CSnakeWeedSwarmMP1::GetGridWidth() {
  const CAABox box = GetBoundingBox();
  return static_cast< int >((box.GetMaxPoint().GetX() - box.GetMinPoint().GetX()) / mBoidSpacing) +
         1;
}

int CSnakeWeedSwarmMP1::GetGridDepth() {
  const CAABox box = GetBoundingBox();
  return static_cast< int >((box.GetMaxPoint().GetZ() - box.GetMinPoint().GetZ()) / mBoidSpacing) +
         1;
}

CVector2i CSnakeWeedSwarmMP1::GetGridPosition(CVector3f pos) {
  const CAABox box = GetBoundingBox();
  return CVector2i(static_cast< int >((pos.GetX() - box.GetMinPoint().GetX()) / mBoidSpacing),
                   static_cast< int >((pos.GetZ() - box.GetMinPoint().GetZ()) / mBoidSpacing));
}

void CSnakeWeedSwarmMP1::PushBackPoint(CVector3f pos) {
  const int width = GetGridWidth();
  const int depth = GetGridDepth();
  const CVector2i grid = GetGridPosition(pos);
  if (grid.GetY() < depth && grid.GetX() < width && grid.GetX() >= 0 && grid.GetY() >= 0) {
    const int index = grid.GetX() + width * grid.GetY();
    if ((*mBoidPlacement)[index] == kBP_None) {
      (*mBoidPlacement)[index] = kBP_Ready;
      mBoidPositions->push_back(pos);
    }
  }
}

bool CSnakeWeedSwarmMP1::PlaceSnakeWeedAtPoint(const CVector3f& point, CStateManager& mgr) {
  const CVector3f pos = point + CVector3f(GetXVariance(point), mHeight, GetYVariance(point));
  const CVector3f down(-0.f, -1.f, 0.f);
  const CRayCastResultMP1 result =
      GameLogicMP1(mgr).RayStaticIntersection(pos, down, 2.f * mHeight, skGroundFilter);
  if (result.IsValid() &&
      CVector3f::Dot(result.GetPlane().GetNormal(), CVector3f(-0.f, 1.f, 0.f)) > mCosSlopeAngle) {
    const CVector3f boidPos = result.GetPoint() - CVector3f(-0.f, mDistanceBelowGround, 0.f);
    const CBoid boid(boidPos, mMaxDepth, mSpeed + mSpeedVariation,
                     (mScaleMax - mScaleMin) * Area()->Random().Float() + mScaleMin);
    mBoids.push_back(boid);
    const int index = mBoids.size() - 1;
    CreateBoidRenderProxies(mgr, *mAnimBoids[index % mAnimBoids.size()], index);
    return true;
  }
  return false;
}

float CSnakeWeedSwarmMP1::GetXVariance(const CVector3f& pos) {
  const float f = 8.21395f * pos.GetX() + 0.112869f * (pos.GetZ() * pos.GetZ());
  return mVariance * (2.f * __builtin_fabsf(f - static_cast< int >(f)) - 1.f);
}

float CSnakeWeedSwarmMP1::GetYVariance(const CVector3f& pos) {
  const float f = 2.4729404f * pos.GetZ() + 0.3478602f * (pos.GetX() * pos.GetX());
  return mVariance * (2.f * __builtin_fabsf(f - static_cast< int >(f)) - 1.f);
}

