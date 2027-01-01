#include "MetroidPrime/Enemies/CMagdoliteMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CFlameThrowerMP1GOC.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

#include <float.h>
#include "libm.h"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

static const char* const skMouthLocator = "LCTR_MAGMOUTH";
static const char* const skHeadLocator = "head";
static const char* const skTopLocator = "Top_LCTR";
static const char* const skBottomLocator = "Bottom_LCTR";

struct SSphereJointInfo {
  const char* name;
  float radius;
};

struct SOBBJointInfo {
  const char* from;
  const char* to;
  float bounds[3];
};

static const SSphereJointInfo skSpineJoints[] = {
    {"spine1", 0.75f}, {"spine3", 0.75f}, {"spine5", 0.75f}, {"spine7", 0.75f}, {"spine9", 0.75f},
};

static const SOBBJointInfo skHeadJoints[] = {
    {"head", "Top_LCTR", {1.f, 0.15f, 0.5f}},
    {"head", "Bottom_LCTR", {0.75f, 0.15f, 0.25f}},
};

CMagdoliteMP1::CMagdoliteMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                             const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                             const CActorParametersMP1& actParms, float headTrackAngle,
                             float losAngle, const CDamageInfoMP1& flameThrowerDamage,
                             const CDamageInfoMP1& headContactDamage,
                             const CDamageVulnerabilityMP1& headVuln,
                             const CDamageVulnerabilityMP1& bodyVuln, CObjectId headlessModel,
                             CObjectId headlessSkin, float minHp, float initialDelay,
                             float minDelay, float maxDelay, const CFlameInfoMP1& flameInfo,
                             float f1, float f2, float f3, bool b)
: CPatternedMP1(kPA_Magdolite, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, actParms, CKnockBackMgrMP1::kCS_Large)
, mInitialDelay(initialDelay)
, mMinDelay(minDelay)
, mMaxDelay(maxDelay)
, mMinHp(minHp)
, mLosMaxDistance(cosf(losAngle * 0.017453292f))
, mHeadTrackAngle(headTrackAngle)
, mTargetActorId(kInvalidUniqueId)
, mLookTracking(*this, headTrackAngle, headTrackAngle, string_hashed_case_l("HeadTrackGrid"),
                string_hashed_case_l("HeadTrackGrid.X"), string_hashed_case_l("HeadTrackGrid.Y"),
                string_hashed_case_l("neck_stabilizer_bind"), 0.5f)
, mInstaKillVulnerability(headVuln)
, mNormalVulnerability(bodyVuln)
, mHeadlessSkin(headlessSkin)
, mHeadActorId(kInvalidUniqueId)
, mFlameInfo(flameInfo)
, mFlameThrowerId(kInvalidUniqueId)
, mFlameThrowerDesc(NParticleUtilsMP1::build_weapon_description_by_name("FlameThrower"))
, mFlameThrowerDamage(flameThrowerDamage)
, mHeadContactDamage(headContactDamage)
, mAttackOffset(CVector3f::skZeroVector)
, mAttackTarget(xf.GetTranslation())
, mCachedTarget(CVector3f::skZeroVector)
, xa60_(0.f)
, xa64_(0.f)
, xa68_(0.f)
, xa6c_(0.f)
, xa70_(f1)
, xa74_(f2)
, xa78_(f3)
, mAiStage(0)
, mUp(false)
, mLostMyHead(false)
, mFlameThrowerActive(false)
, mAlert(false)
, mUseDetectionRange(true)
, mInProjectileAttack(false)
, mIgnorePlayerInside(b)
, xa84_(0.f) {
  KnockBackCtrl().EnableKnockBackPhysics(false);
  KnockBackCtrl().SetEnableBurn(false);
}

void* CMagdoliteMP1::TypesMatch(int type) const {
  if (type == kTI_CMagdoliteMP1) {
    return const_cast< CMagdoliteMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CMagdoliteMP1::Think(float dt, CStateManager& mgr) {
  CPatternedMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }
  xa84_ += dt;
  if (GetBodyCtrl()->GetPercentageFrozen() > 0.f && mFlameThrowerActive) {
    SetFlameThrowerActive(mgr, false);
  }
  if (!IsAlive()) {
    if (CFlameThrowerMP1* flame =
            static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrowerId))) {
      const CTransform4f xf = GetLctrTransform(rstl::string_l(skMouthLocator));
      flame->UpdateFx(xf, dt, mgr);
    }
  }

  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  const CTransform4f mouthXf = GetLctrTransform(rstl::string_l(skMouthLocator));
  const CVector3f aimDir = (aimPos - mouthXf.GetTranslation()).AsNormalized();
  const float maxAngle = CRelAngle::FromDegrees(mHeadTrackAngle).AsRadians();
  float angle = rstl::min_val(CVector3f::GetAngleDiff(mouthXf.GetColumn(2), aimDir), maxAngle);
  if (CVector3f::Dot(mouthXf.GetColumn(1), aimDir) < 0.f) {
    angle = -angle;
  }
  const float blend = (angle + maxAngle) / (2.f * maxAngle);
  mAttackOffset = CVector3f::Lerp(playerPos, aimPos, blend);

  if (GetActive()) {
    if (IsAlive()) {
      AnimationData()->PreRender(mgr);
      if (!GetBodyCtrl()->IsFrozen()) {
        mLookTracking.UpdateLookTracking(mgr, dt);
      }
      if (CFlameThrowerMP1* flame =
              static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrowerId))) {
        const CTransform4f xf = GetLctrTransform(rstl::string_l(skMouthLocator));
        flame->UpdateFx(xf, dt, mgr);
      }
    }
    UpdateCollisionManager(dt, mgr);
    SetNotInSortedLists(true);
  }

  switch (mAiStage) {
  case 1:
    if (xa60_ < xa64_ / 2.f) {
      xa6c_ += xa68_ * dt;
    } else {
      xa6c_ -= xa68_ * dt;
    }
    xa60_ += xa6c_ * dt;
    {
      const CVector3f pos = GetTranslation();
      SetTranslation(pos + CVector3f(-0.f, xa6c_ * dt, 0.f));
    }
    if (GetTranslation().GetY() > mCachedTarget.GetY()) {
      SetTranslation(mCachedTarget);
      mAiStage = 0;
    }
    break;
  case 2:
    if (xa60_ < xa64_ / 2.f) {
      xa6c_ += xa68_ * dt;
    } else {
      xa6c_ -= xa68_ * dt;
    }
    xa60_ += xa6c_ * dt;
    {
      const CVector3f pos = GetTranslation();
      SetTranslation(pos - CVector3f(-0.f, xa6c_ * dt, 0.f));
    }
    if (GetTranslation().GetY() < mCachedTarget.GetY()) {
      SetTranslation(mCachedTarget);
      mAiStage = 0;
    }
    break;
  }
}

void CMagdoliteMP1::KnockBack(const CVector3f& direction, CStateManager& mgr,
                              const CDamageInfoMP1& info, float magnitude, bool direct,
                              bool inDeferred) {
  CPatternedMP1::KnockBack(direction, mgr, info, magnitude, direct, inDeferred);
}

void CMagdoliteMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

void CMagdoliteMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) {
  bool handled = false;
  switch (msg) {
  case kSM_Damage:
  case kSM_InvulnDamage:
    if (mTargetActorId == uid) {
      if (const CCollisionActorMP1* actor =
              TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(uid))) {
        if (const CWeaponMP1* weapon = TCastToConstPtr< CWeaponMP1 >(
                GameLogicMP1(mgr).GetObjectById(actor->GetLastTouchedObject()))) {
          const TUniqueId owner = weapon->GetOwnerId();
          if (owner == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
            GameLogicMP1(mgr).ApplyDamage(
                mgr, weapon->GetUniqueId(), GetUniqueId(), owner, weapon->GetCurrentDamageInfo(),
                CMaterialFilterMP1::MakeInclude(CMaterialListMP1()),
                weapon->GetTransform().GetColumn(2), rstl::optional_object< CVector3f >(), true);
          }
        }
      }
    } else if (const CGameProjectileMP1* proj =
                   TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
      {
        if (GetBodyCtrl()->GetPercentageFrozen() > 0.f &&
            mInstaKillVulnerability.GetVulnerability(proj->GetCurrentDamageInfo().GetWeaponMode(),
                                                     CDamageVulnerabilityMP1::kRD_No) !=
                kVN_Deflect) {
          if (IsAlive()) {
            mLostMyHead = true;
            mPendingDeath = true;
          }
        } else {
          if (mCurHealth - HealthInfo(mgr)->GetHP() > mMinHp) {
            mCurHealth = HealthInfo(mgr)->GetHP();
            mRetreat = true;
          } else if (mNormalVulnerability.GetVulnerability(
                         proj->GetCurrentDamageInfo().GetWeaponMode(),
                         CDamageVulnerabilityMP1::kRD_No) != kVN_Deflect) {
            mHitByPlayerProjectile = true;
          }
        }
      }
    }
    handled = true;
    break;
  case kSM_Registered: {
    BodyCtrl()->Activate(mgr);
    RemoveMaterial(kMT_Solid, mgr);
    AddMaterial(kMT_ProjectilePassthrough, mgr);
    mLookTracking.StopLookTracking();
    SetDrawShadow(false);
    CreateCollisionActors(mgr);
    const CAABox bounds = GetBoundingBox();
    const float x = (bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX()) * 0.5f;
    const float y = (bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY()) * 0.5f;
    const float z = (bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ()) * 0.5f;
    SetBoundingBox(mgr, CAABox(CVector3f(-x, -y, -z), CVector3f(x, y + 8.f, z)));
    mStateMachineState.SetDelay(0.f);
    CreateFlameThrower(mgr);
    mCurHealth = HealthInfo(mgr)->GetHP();
    const CMaterialListMP1 exclude(
        GetMaterialFilter().GetExcludeList().GetValue() |
        CMaterialListMP1(kMT_Player, kMT_NoStaticCollision, kMT_CollisionActor).GetValue());
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
    break;
  }
  case kSM_Deleted:
    mCollisionManager->Destroy(mgr);
    mTargetActorId = kInvalidUniqueId;
    if (mFlameThrowerId != kInvalidUniqueId) {
      GameLogicMP1(mgr).DeleteObjectRequest(mFlameThrowerId);
      mFlameThrowerId = kInvalidUniqueId;
    }
    x940_ = rstl::ncrc_ptr< CModelDataMP1 >();
    break;
  case kSM_Touched:
    DoContactDamage(uid, mgr);
    break;
  case kSM_SuspendedMove:
    if (mCollisionManager.get()) {
      mCollisionManager->ProcessAIUpdateDisabled(mgr);
    }
    break;
  }
  if (!handled) {
    CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  }
}

void CMagdoliteMP1::UpdateCollisionManager(float dt, CStateManager& mgr) {
  if (mIgnorePlayerInside) {
    CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
    const bool morphed = player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed;
    const CAABox bounds =
        player->GetCollisionPrimitive()->GetTransformedAABox(player->GetTransform());
    for (auto it = mHeadCollisionActors.begin(); it != mHeadCollisionActors.end(); ++it) {
      UpdateCollisionActorMaterialFilter(*it, mgr, morphed, bounds);
    }
    UpdateCollisionActorMaterialFilter(mHeadActorId, mgr, morphed, bounds);
  }
  mCollisionManager->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
}

// The player may leave a part that closed around them.
void CMagdoliteMP1::UpdateCollisionActorMaterialFilter(TUniqueId id, CStateManager& mgr,
                                                       bool morphed, const CAABox& playerBounds) {
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
    CMaterialFilterMP1 filter = actor->GetMaterialFilter();
    if (morphed) {
      const rstl::ncrc_ptr< CCollidableObject > object = actor->GetCollisionObject(mgr);
      const CAABox bounds = object->GetTransformedAABox(actor->GetTransform());
      if (!bounds.DoBoundsOverlap(playerBounds)) {
        filter.ExcludeList().Remove(kMT_Player);
      }
    } else {
      filter.ExcludeList().Add(kMT_Player);
    }
    actor->SetMaterialFilter(mgr, filter);
  }
}

void CMagdoliteMP1::EnableTargetAndOrbit(CStateManager& mgr) {
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mTargetActorId))) {
    actor->AddMaterial(kMT_Target, kMT_Orbit, mgr);
  }
}

void CMagdoliteMP1::DisableTargetAndOrbit(CStateManager& mgr) {
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mTargetActorId))) {
    actor->RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
  }
}

void CMagdoliteMP1::CreateCollisionActors(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(8);
  const CAnimDataMP1* animData = GetAnimationData();
  for (uint i = 0; i < 5; ++i) {
    const SSphereJointInfo& info = skSpineJoints[i];
    SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::SphereCollision(
        animData->GetLocatorSegId(rstl::string_l(info.name)), info.radius,
        rstl::string_l(info.name), 200.f);
    joints.push_back(desc);
  }
  for (uint i = 0; i < 2; ++i) {
    const SOBBJointInfo& info = skHeadJoints[i];
    SJointCollisionDescriptionMP1 desc = SJointCollisionDescriptionMP1::OBBAutoSizeCollision(
        animData->GetLocatorSegId(rstl::string_l(info.from)),
        animData->GetLocatorSegId(rstl::string_l(info.to)),
        CVector3f(info.bounds[0], info.bounds[2], info.bounds[1]),
        SJointCollisionDescriptionMP1::kOT_One, rstl::string_l(info.to), 200.f);
    joints.push_back(desc);
  }
  const CAABox bounds = GetBoundingBox();
  const float width = bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX();
  const float height = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
  const float depth = bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ();
  const float invScale = 1.f / GetModelData()->GetScale().GetX();
  const SJointCollisionDescriptionMP1 headDesc = SJointCollisionDescriptionMP1::OBBCollision(
      animData->GetLocatorSegId(rstl::string_l(skHeadLocator)),
      CVector3f(width * 0.5f * invScale, depth * 0.5f * invScale, height * 0.5f * invScale),
      CVector3f::skZeroVector, rstl::string_l(skHeadLocator), 200.f);
  joints.push_back(headDesc);
  mCollisionManager.reset(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, GetActive()));
  for (uint i = 0; i < mCollisionManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mCollisionManager->GetCollisionDescFromIndex(i);
    const TUniqueId id = desc.mActorId;
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
      actor->AddMaterial(kMT_AIJoint, mgr);
    }
  }
  for (uint i = 0; i < mCollisionManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mCollisionManager->GetCollisionDescFromIndex(i);
    if (desc.mName == rstl::string_l(skTopLocator) ||
        desc.mName == rstl::string_l(skBottomLocator)) {
      const TUniqueId id = desc.mActorId;
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
        actor->AddMaterial(kMT_ProjectilePassthrough, mgr);
        actor->Set_x475(true);
        mHeadCollisionActors.push_back(actor->GetUniqueId());
      }
    } else if (desc.mName == rstl::string_l(skHeadLocator)) {
      mHeadActorId = desc.mActorId;
      if (CCollisionActorMP1* actor =
              TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mHeadActorId))) {
        actor->Set_x475(true);
      }
    }
  }
  const SJointCollisionDescriptionMP1& last =
      mCollisionManager->GetCollisionDescFromIndex(mCollisionManager->GetNumCollisionActors() - 1);
  if (CCollisionActorMP1* actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(last.mActorId))) {
    mTargetActorId = last.mActorId;
    actor->SetDamageVulnerability(*GetDamageVulnerability());
    actor->AddMaterial(kMT_NonSolidDamageable, kMT_Target, kMT_Orbit, kMT_NonSolidDamageable, mgr);
    RemoveMaterial(kMT_Solid, kMT_Target, kMT_Orbit, mgr);
    const CHealthInfoMP1& health = *HealthInfo(mgr);
    *actor->HealthInfo(mgr) = health;
    MoveScannableObjectInfoToActor(actor, mgr);
  }
}

const CDamageVulnerabilityMP1* CMagdoliteMP1::GetDamageVulnerability() const {
  if (IsAlive()) {
    return CAiMP1::GetDamageVulnerability();
  }
  return &CDamageVulnerabilityMP1::sImmuneVulnerability;
}

const CDamageVulnerabilityMP1*
CMagdoliteMP1::GetDamageVulnerability(TUniqueId p1, const CVector3f& p2, const CVector3f& p3,
                                      const CDamageInfoMP1& p4) const {
  return GetDamageVulnerability();
}

void CMagdoliteMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                    EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_DamageOn:
    SetFlameThrowerActive(mgr, true);
    break;
  case kUE_DamageOff:
    SetFlameThrowerActive(mgr, false);
    break;
  case kUE_BreakLockOn:
    DisableTargetAndOrbit(mgr);
    handled = true;
    GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                   CPlayerMP1::kOB_ActivateOrbitSource, mgr);
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CMagdoliteMP1::SnapToFacePlayer(CStateManager& mgr) {
  CVector3f direction = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  direction.SetY(0.f);
  direction = direction.AsNormalizedOrZero();
  CRelAngle angle =
      CRelAngle::FromRadians(CVector3f::GetAngleDiff(GetTransform().GetColumn(2), direction));
  if (CVector3f::Dot((-GetTransform().GetColumn(0)), direction) > 0.f) {
    angle = CRelAngle::FromRadians(-angle.AsRadians());
  }
  SetTransform((CQuaternion::Multiply(CQuaternion::FromMatrix(GetTransform()),
                                      CQuaternion::YawRotation(angle)))
                   .BuildTransform4f(GetTranslation()));
}

void CMagdoliteMP1::InActive(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    SetEnableRender(false);
    BodyCtrl()->SetLocomotionType(pas::kLT_Internal7);
    DisableTargetAndOrbit(mgr);
    break;
  case kStateMsg_Deactivate:
    EnableTargetAndOrbit(mgr);
    mUp = false;
    SnapToFacePlayer(mgr);
    SetEnableRender(true);
    break;
  }
}

void CMagdoliteMP1::Lurk(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    mLookTracking.StopLookTracking();
    mStateMachineState.SetDelay(0.f);
    EnableTargetAndOrbit(mgr);
    break;
  case kStateMsg_Deactivate:
    mUp = true;
    break;
  }
}

void CMagdoliteMP1::Active(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    mLookTracking.StartLookTracking(false);
    mHitByPlayerProjectile = false;
    mUseDetectionRange = false;
    mStateMachineState.SetDelay(mInitialDelay);
    break;
  case kStateMsg_Update: {
    CVector3f direction = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    direction.SetY(0.f);
    if (direction.IsNormalizable()) {
      const CVector3f& normal = direction.AsNormalized();
      if (CVector3f::Dot(GetTransform().GetColumn(2), normal) < mLosMaxDistance) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, direction.AsNormalized(), 1.f));
      }
    }
    break;
  }
  case kStateMsg_Deactivate:
    mStateMachineState.SetDelay((mMaxDelay - mMinDelay) * Area()->Random().Float() + mMinDelay);
    break;
  }
}

void CMagdoliteMP1::Taunt(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mLookTracking.StartLookTracking(false);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Taunt, &CPatternedMP1::TryTaunt, 1);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mLookTracking.StopLookTracking();
    break;
  }
}

void CMagdoliteMP1::Attack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate: {
    mAnimState = kAS_Ready;
    mLookTracking.StopLookTracking();
    const float zDiff = (GetLctrTransform(rstl::string_l(skHeadLocator)).GetTranslation() -
                         GameLogicMP1(mgr).GetPlayer()->GetTranslation())
                            .GetY();
    float height = zDiff - xa78_;
    if (height < 0.f) {
      height = 0.f;
    } else if (height > xa74_) {
      height = xa74_;
    }
    mCachedTarget = mAttackTarget - CVector3f(-0.f, height, 0.f);
    xa6c_ = 0.f;
    xa60_ = 0.f;
    xa64_ = height;
    xa68_ = (2.f * xa64_) / (xa70_ * xa70_);
    if (mCachedTarget.GetY() < GetTranslation().GetY()) {
      mAiStage = 2;
    } else {
      mAiStage = 1;
    }
    mInProjectileAttack = true;
    break;
  }
  case kStateMsg_Update: {
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 1);
    CVector3f direction = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    direction.SetY(0.f);
    direction = direction.AsNormalizedOrZero();
    CRelAngle angle =
        CRelAngle::FromRadians(CVector3f::GetAngleDiff(GetTransform().GetColumn(2), direction));
    if (CVector3f::Dot((-GetTransform().GetColumn(0)), direction) > 0.f) {
      angle = CRelAngle::FromRadians(-angle.AsRadians());
    }
    if (angle.AsDegrees() > mTurnSpeed) {
      angle = CRelAngle::FromDegrees(mTurnSpeed);
    } else if (angle.AsDegrees() < -mTurnSpeed) {
      angle = CRelAngle::FromDegrees(-mTurnSpeed);
    }
    angle = CRelAngle::FromRadians(angle.AsRadians() * arg);
    RotateInOneFrameOR(mgr, CQuaternion::YawRotation(angle), arg);
    break;
  }
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    SetFlameThrowerActive(mgr, false);
    mAiStage = 1;
    mCachedTarget = mAttackTarget;
    xa6c_ = 0.f;
    xa60_ = 0.f;
    xa64_ = mCachedTarget.GetY() - GetTranslation().GetY();
    xa68_ = (2.f * xa64_) / (xa70_ * xa70_);
    mInProjectileAttack = false;
    break;
  }
}

void CMagdoliteMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mLookTracking.StartLookTracking(false);
    mLookTracking.SetCanTrackYaw(false);
    mInProjectileAttack = true;
    break;
  case kStateMsg_Update:
    if (TooClose(mgr, 0.f)) {
      TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 0);
    } else {
      TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 1);
    }
    mLookTracking.SetLookTrackingUseTargetLocation(true);
    mLookTracking.SetLookTrackingTargetLocation(mAttackOffset);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    SetFlameThrowerActive(mgr, false);
    mLookTracking.StopLookTracking();
    mLookTracking.SetCanTrackYaw(true);
    mInProjectileAttack = false;
    mLookTracking.SetLookTrackingUseTargetLocation(false);
    break;
  }
}

void CMagdoliteMP1::Flinch(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mHitByPlayerProjectile = false;
    mLookTracking.StopLookTracking();
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_KnockBack, &CPatternedMP1::TryFlinch, 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMagdoliteMP1::Retreat(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mRetreat = false;
    mLookTracking.StopLookTracking();
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_NextState));
    mAlert = true;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Generate, &CPatternedMP1::TryGenerate, 1);
    if (mAnimState == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Internal7);
    }
    break;
  case kStateMsg_Deactivate:
    mAlert = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMagdoliteMP1::Generate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mRetreat = false;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Generate, &CPatternedMP1::TryGenerateActivate, 0);
    if (mAnimState == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMagdoliteMP1::GetUp(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mRetreat = false;
    mAlert = true;
    EnableTargetAndOrbit(mgr);
    break;
  case kStateMsg_Update:
    if (mUp) {
      TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, pas::kSD_Up);
    } else {
      TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, pas::kSD_Forward);
    }
    if (mAnimState == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mAlert = false;
    break;
  }
}

void CMagdoliteMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mRetreat = false;
    mLookTracking.StopLookTracking();
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryStep, pas::kSD_Down);
    if (mAnimState == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Internal7);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CMagdoliteMP1::Death(CStateManager& mgr, const CVector3f& direction,
                          EScriptObjectState state) {
  if (IsAlive()) {
    if (!mLostMyHead) {
      const CTransform4f oldXf = GetTransform();
      SetTransform(GetLctrTransform(rstl::string_l(skHeadLocator)));
      SendScriptMsgs(kSS_MassiveDeath, mgr, kSM_None);
      CreateXDamageParticles(mgr);
      SetTransform(oldXf);
      AnimationData()->SetSkinnedModel(mHeadlessSkin);
    }
    KnockBackCtrl().SetEnableFreeze(false);
    BodyCtrl()->UnFreeze(mgr);
    if (!mLostMyHead) {
      KnockBackCtrl().SetSeverity(pas::kS_Two);
    } else {
      AnimationData()->SetSkinnedModel(mHeadlessSkin);
    }
    if (CCollisionActorMP1* actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mTargetActorId))) {
      actor->SetDamageVulnerability(*GetDamageVulnerability());
    }
    SetFlameThrowerActive(mgr, false);
    CPatternedMP1::Death(mgr, direction, state);
    SetVerticalMovement(true);
  }
}

void CMagdoliteMP1::Touch(CActorMP1& actor, CStateManager& mgr) {}

bool CMagdoliteMP1::ShouldRetreat(CStateManager& mgr, float arg) { return mRetreat; }

bool CMagdoliteMP1::Leash(CStateManager& mgr, float arg) {
  return (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
         mLeashRadius * mLeashRadius;
}

bool CMagdoliteMP1::LineOfSight(CStateManager& mgr, float arg) {
  const CVector3f mouth = GetLctrTransform(rstl::string_l(skMouthLocator)).GetTranslation();
  const CVector3f target = mAttackOffset;
  CVector3f direction = target - mouth;
  direction.SetY(0.f);
  const CVector3f forward = GetTransform().GetColumn(2);
  if (direction.IsNormalizable()) {
    direction = direction.AsNormalized();
    if (CVector3f::Dot(direction, forward) < mLosMaxDistance) {
      return false;
    }
  }
  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeIncludeExclude(
      CMaterialListMP1(kMT_Solid, kMT_Character),
      CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough));
  const CCollisionActorMP1* actor =
      TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(
          mCollisionManager
              ->GetCollisionDescFromIndex(mCollisionManager->GetNumCollisionActors() - 1)
              .mActorId));
  return GameLogicMP1(mgr).LineOfSightTest(mouth, target, filter, actor);
}

bool CMagdoliteMP1::InAttackPosition(CStateManager& mgr, float arg) {
  const CVector3f pos = GetTranslation();
  const CVector3f headPos = GetLctrTransform(rstl::string_l(skHeadLocator)).GetTranslation();
  const float headHeight = headPos.GetY();
  const CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  CVector3f direction = aimPos - pos;
  const CVector3f forward = GetTransform().GetColumn(2);
  if (aimPos.GetY() > pos.GetY() && aimPos.GetY() < headHeight) {
    direction.SetY(0.f);
  }
  const float distance = direction.Magnitude();
  if (close_enough(distance, 0.f)) {
    return false;
  }
  direction *= 1.f / distance;
  return !(CVector3f::Dot(direction, forward) < mLosMaxDistance);
}

TUniqueId CMagdoliteMP1::GetBestConnectedObject(CStateManager& mgr, EScriptObjectState state,
                                                EScriptObjectMessage msg) {
  float bestDistance = FLT_MAX;
  TUniqueId bestId = kInvalidUniqueId;
  int count = 0;
  const float maxDistance =
      mUseDetectionRange ? mDetectionRange * mDetectionRange : mMaxAttackRange * mMaxAttackRange;
  const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  for (auto it = (GetConnectionList().begin()); it != GetConnectionList().end(); ++it) {
    if (IsMP1Connection(mgr, *it, state, msg, true)) {
      TUniqueId id = mgr.GetObjectManager().GetUniqueIdForConnection(it->mTarget);
      const CEntityMP1* entity = GameLogicMP1(mgr).GetObjectById(id);
      if (entity && entity->GetActive()) {
        if (const CScriptWaypointMP1* waypoint = TCastToConstPtr< CScriptWaypointMP1 >(entity)) {
          ++count;
          const float distance = (waypoint->GetTranslation() - playerPos).MagSquared();
          if (distance < maxDistance && distance < bestDistance) {
            bestId = id;
            bestDistance = distance;
          }
        }
      }
    }
  }
  if (!mUseDetectionRange) {
    int skip = Area()->Random().Next() % count;
    for (auto it = (GetConnectionList().begin()); it != GetConnectionList().end(); ++it) {
      if (IsMP1Connection(mgr, *it, state, msg, true)) {
        TUniqueId id = mgr.GetObjectManager().GetUniqueIdForConnection(it->mTarget);
        const CEntityMP1* entity = GameLogicMP1(mgr).GetObjectById(id);
        if (entity && entity->GetActive()) {
          if (const CScriptWaypointMP1* waypoint = TCastToConstPtr< CScriptWaypointMP1 >(entity)) {
            if (skip == 0) {
              bestId = id;
              break;
            }
            --skip;
          }
        }
      }
    }
  }
  return bestId;
}

bool CMagdoliteMP1::HasAttackPattern(CStateManager& mgr, float arg) {
  return GetBestConnectedObject(mgr, kSS_Attack, kSM_Follow) != kInvalidUniqueId;
}

void CMagdoliteMP1::SelectTarget(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Update: {
    const TUniqueId target = GetBestConnectedObject(mgr, kSS_Attack, kSM_Follow);
    if (target != kInvalidUniqueId) {
      if (const CScriptWaypointMP1* waypoint =
              TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(target))) {
        SetTransform(waypoint->GetTransform());
        mAttackTarget = GetTranslation();
      }
    }
    break;
  }
  case kStateMsg_Deactivate:
    SnapToFacePlayer(mgr);
    break;
  }
}

void CMagdoliteMP1::CreateFlameThrower(CStateManager& mgr) {
  if (mFlameThrowerId == kInvalidUniqueId) {
    mFlameThrowerId = CFlameThrowerMP1GOC::CreateFlameThrowerGameObject(
        mgr, mFlameThrowerDesc, rstl::string_l("Magdolite_Flame"), kWT_Plasma, mFlameInfo,
        CTransform4f::skIdentity, kMT_CollisionActor, mFlameThrowerDamage, GetUniqueId(),
        GetOwnerGOC()->EntityGOC()->GetAreaId(), CWeaponMP1::kPA_None,
        SPlayerFrozenStateDataShip1(), 0.f);
  }
}

void CMagdoliteMP1::SetFlameThrowerActive(CStateManager& mgr, bool fire) {
  if ((!fire || mInProjectileAttack) && IsAlive()) {
    if (CFlameThrowerMP1* flame =
            static_cast< CFlameThrowerMP1* >(GameLogicMP1(mgr).ObjectById(mFlameThrowerId))) {
      if (fire) {
        flame->Fire(GetTransform(), mgr, false);
      } else {
        flame->Reset(mgr, false);
      }
    }
    mFlameThrowerActive = fire;
  }
}

CTransform4f CMagdoliteMP1::GetAudioEmitterTransform() const {
  const CVector3f position = GetLctrTransform(rstl::string_l(skHeadLocator)).GetTranslation();
  return GetTransform().WithTranslation(position);
}

CTransform4f CMagdoliteMP1::GetIceXDamageParticlesTransform() const {
  return GetLctrTransform(rstl::string_l(skHeadLocator));
}

void CMagdoliteMP1::FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water,
                                 CStateManager& mgr) {
  if (mAlert && state == kFS_InFluid) {
    if (GameLogicMP1(mgr).GetFluidPlaneManager()->GetLastRippleDeltaTime(GetUniqueId()) >= 2.3f) {
      const CVector3f center(GetTranslation().GetX(),
                             water.GetTriggerBoundsWR().GetMaxPoint().GetY(),
                             GetTranslation().GetZ());
      water.FluidPlane().CreateRipple(GetUniqueId(), center, 3.f, water, mgr);
    }
  }
}

void CMagdoliteMP1::DoContactDamage(TUniqueId uid, CStateManager& mgr) {
  if (const CCollisionActorMP1* actor =
          TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
    if (IsAlive()) {
      CDamageInfoMP1 damage = GetContactDamage();
      for (auto it = (mHeadCollisionActors.begin()); it != mHeadCollisionActors.end(); ++it) {
        if (actor->GetUniqueId() == *it) {
          damage = mHeadContactDamage;
          break;
        }
      }
      const TUniqueId touched = actor->GetLastTouchedObject();
      if (touched == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() && 0.f >= mCurDamageRemTime) {
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(),
                                      GameLogicMP1(mgr).GetPlayer()->GetUniqueId(), GetUniqueId(),
                                      damage, NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
        mCurDamageRemTime = mDamageWaitTime;
      }
    }
  }
}

CMagdoliteMP1::~CMagdoliteMP1() {}

EWeaponCollisionResponseTypes
CMagdoliteMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& position,
                                        const CVector3f& direction, const CWeaponModeMP1& mode,
                                        int attrib) const {
  return static_cast< EWeaponCollisionResponseTypes >(0x31);
}

bool CMagdoliteMP1::ShouldUseCollisionActorOwnerForResponseType() const { return true; }

bool CMagdoliteMP1::ShouldDeleteOnMassiveFrozenDeath() const { return false; }
