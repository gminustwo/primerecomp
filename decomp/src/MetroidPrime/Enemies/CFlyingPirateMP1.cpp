#include "MetroidPrime/Enemies/CFlyingPirateMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Animation/CSysAnimResourcesRef.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CExplosionMP1.hpp"
#include "MetroidPrime/CFlyingPirateRagdoll.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Enemies/CFlyingPirateRagDollMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/Enemies/CSpacePirateMP1.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlyingPirateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCoverPointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "libm.h"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"

#include <float.h>

const SBurst CFlyingPirateMP1::skBurstsFlying[] = {
    {10, {3, 4, 11, 12, -1, 0, 0, 0}, 0.1f, 0.05f},
    {20, {2, 3, 4, 5, -1, 0, 0, 0}, 0.1f, 0.05f},
    {20, {10, 11, 12, 13, -1, 0, 0, 0}, 0.1f, 0.05f},
    {25, {15, 16, 1, 2, -1, 0, 0, 0}, 0.1f, 0.05f},
    {25, {5, 6, 7, 8, -1, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CFlyingPirateMP1::skBurstsFlyingOOV[] = {
    {5, {3, 4, 11, 12, -1, 0, 0, 0}, 0.1f, 0.05f},
    {10, {2, 3, 4, 5, -1, 0, 0, 0}, 0.1f, 0.05f},
    {10, {10, 11, 12, 13, -1, 0, 0, 0}, 0.1f, 0.05f},
    {40, {15, 16, 1, 2, -1, 0, 0, 0}, 0.1f, 0.05f},
    {35, {5, 6, 7, 8, -1, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CFlyingPirateMP1::skBurstsLanded[] = {
    {30, {3, 4, 5, 11, 12, 4, -1, 0}, 0.1f, 0.05f},  {20, {2, 3, 4, 5, 4, 3, -1, 0}, 0.1f, 0.05f},
    {20, {5, 4, 3, 13, 12, 11, -1, 0}, 0.1f, 0.05f}, {30, {1, 2, 3, 4, 5, 6, -1, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CFlyingPirateMP1::skBurstsLandedOOV[] = {
    {10, {6, 5, 4, 14, 13, 12, -1, 0}, 0.1f, 0.05f},
    {20, {14, 13, 12, 11, 10, 9, -1, 0}, 0.1f, 0.05f},
    {20, {14, 15, 16, 11, 10, 9, -1, 0}, 0.1f, 0.05f},
    {50, {11, 10, 9, 8, 7, 6, -1, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst* CFlyingPirateMP1::skBursts[] = {
    skBurstsFlying, skBurstsFlyingOOV, skBurstsLanded, skBurstsLandedOOV, nullptr,
};

const float CFlyingPirateMP1::skGravityConstant = 50.f;
const float CFlyingPirateMP1::skScubaGravityConstant = 5.f;
const float CFlyingPirateMP1::skFluidGravityConstant = -3.f;

const rstl::string CFlyingPirateMP1::skJetPackName = rstl::string_l("JetPack");
const rstl::string CFlyingPirateMP1::skScubaGearName = rstl::string_l("ScubaGear");
const rstl::string CFlyingPirateMP1::skScubaBubblesName = rstl::string_l("ScubaBubbles");
const rstl::string CFlyingPirateMP1::skJetPackSparksName = rstl::string_l("Sparks");
const rstl::string CFlyingPirateMP1::skJetPackLandingSmokeName = rstl::string_l("LandingSmoke");
const rstl::string CFlyingPirateMP1::skEyeParticlesName = rstl::string_l("Eyes");

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

static const rstl::string skLegacyParts[] = {
    rstl::string_l("Collar"),  rstl::string_l("Head_1"),  rstl::string_l("R_shoulder"),
    rstl::string_l("R_elbow"), rstl::string_l("R_wrist"), rstl::string_l("L_shoulder"),
    rstl::string_l("L_elbow"), rstl::string_l("L_wrist"), rstl::string_l("R_hip"),
    rstl::string_l("R_knee"),  rstl::string_l("R_ankle"), rstl::string_l("L_hip"),
    rstl::string_l("L_knee"),  rstl::string_l("L_ankle"), rstl::string_l("rocket_LCTR")};
static const rstl::string skParts[] = {
    rstl::string_l("Collar"),          rstl::string_l("neck_bind"),
    rstl::string_l("shoulder_r_bind"), rstl::string_l("elbow_r_bind"),
    rstl::string_l("wrist_r_bind"),    rstl::string_l("shoulder_l_bind"),
    rstl::string_l("elbow_l_bind"),    rstl::string_l("wrist_l_bind"),
    rstl::string_l("hip_r_bind"),      rstl::string_l("knee_r_bind"),
    rstl::string_l("ankle_r_bind"),    rstl::string_l("hip_l_bind"),
    rstl::string_l("knee_l_bind"),     rstl::string_l("ankle_l_bind"),
    rstl::string_l("rocket_LCTR")};

static rstl::intrusive_ptr< CCharSolver > GetRagdollSolver(CAnimDataMP1& anim,
                                                           const CStringHashedCase& name) {
  if (anim.Pose_IsLegacy()) {
    return rstl::intrusive_ptr< CCharSolver >();
  }
  CChar* chr = anim.GetChar();
  rstl::intrusive_ptr< CCharSolver > solver = chr->GetProcedural(name);
  if (solver.get() == nullptr) {
    solver = CSysAnimResourcesRef::CreateProcedural(chr, name);
    if (solver.get() == nullptr || !chr->AddProcedural(solver)) {
      return rstl::intrusive_ptr< CCharSolver >();
    }
  } else {
    solver->Stop(true);
  }
  return solver;
}

CFlyingPirateDataMP1::CFlyingPirateDataMP1(const SLdrFlyingPirateMP1& properties,
                                           const CObjectId& assets)
: mMaxCoverDistance(properties.mMaxCoverDistance)
, mHearingDistance(properties.mHearingDistance)
, mType(properties.mType)
, mGunProjectileInfo(
      properties.mGunProjectile, assets,
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mGunProjectileDamage))
, mGunSfx(properties.mGunSfx)
, mAltProjectileInfo1(
      properties.mAltProjectile1, assets,
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mAltProjectileDamage))
, mAltProjectileInfo2(properties.mAltProjectile2, assets, CDamageInfoMP1())
, mKnockBackDelay(properties.mKnockBackDelay)
, mFlyingHeight(properties.mFlyingHeight)
, mParticleGenDesc(NParticleUtilsMP1::build_gen_description(properties.mParticleGenDesc, assets))
, mDInfo(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x410_))
, x148_(properties.x4fc_)
, x14c_(properties.x500_)
, x150_(properties.x504_)
, x154_(properties.x508_)
, mRagDollSfx1(properties.mRagDollSfx1)
, mRagDollSfx2(properties.mRagDollSfx2)
, mCoverCheckChance(properties.mCoverCheckChance)
, x17c_(properties.x510_)
, x180_(properties.x514_)
, mParticleGen1(properties.mParticleGen1)
, mParticleGen2(properties.mParticleGen2)
, mParticleGen3(properties.mParticleGen3)
, mKnockBackSfx(properties.mKnockBackSfx)
, mDeathSfx(properties.mDeathSfx)
, mAggressionChance(properties.mAggressionChance)
, x1d8_(properties.x51c_)
, mProjectileHomingDistance(properties.mProjectileHomingDistance)
, x1e0_(properties.x524_) {
  mGunProjectileInfo.Token().Lock();
  mAltProjectileInfo1.Token().Lock();
  mAltProjectileInfo2.Token().Lock();
}

CFlyingPirateMP1::CFlyingPirateMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                   const CTransform4f& xf, const CModelDataMP1& model,
                                   const CActorParametersMP1& actParms,
                                   const CPatternedInfoMP1& pInfo, const SLdrFlyingPirateMP1& p7)
: CPatternedMP1(kPA_FlyingPirate, kFT_Zero, info, xf, model, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_AiMovedFlyer, actParms, CKnockBackMgrMP1::kCS_Medium)
, mParticleData(mgr)
, mData(p7, GetOwnerGOC()->EntityGOC()->GetAreaAssetId())
, mIsFlyingPirate(mData.mType & 1)
, mIsAquaPirate(mData.mType & 2)
, mHearShot(false)
, mCanPatrol(false)
, x6a0_4_(false)
, mCheckForProjectiles(false)
, x6a0_6_(false)
, mCantSeePlayer(true)
, mPrevInCineCam(false)
, x6a1_1_(false)
, mIsAttackingObject(false)
, x6a1_4_(false)
, mIsMoving(false)
, mSpinToDeath(false)
, mStopped(false)
, mAggressive(false)
, mAggressionChecked(false)
, mJetpackActive(false)
, mSparksActive(false)
, x6a2_4_(false)
, mCurrentCoverPoint(kInvalidUniqueId)
, mId2(kInvalidUniqueId)
, mPathFindSearch(nullptr, mIsAquaPirate ? 4 : 3, pInfo.GetPathfindingIndex(),
                  pInfo.GetHalfExtent(), pInfo.GetHeight())
, x790_(0)
, mInitialHealth(pInfo.GetHealthInfo().GetHP())
, mHeadSegId(CSegId())
, x79c_(-1)
, mLookTracking(*this, 50.f, 20.f, string_hashed_case_l("headTracking_grid"),
                string_hashed_case_l("headTracking_grid.X"),
                string_hashed_case_l("headTracking_grid.Y"), string_hashed_case_l("Head_1"), 1.f)
, x7d8_(0.f)
, x7dc_(0)
, mGunSegId(CSegId())
, x7e4_(1.f)
, mTargetId(kInvalidUniqueId)
, mBurstFire(skBursts, 0)
, mDodgeDirection(pas::kSD_Invalid)
, mHeight(3.f)
, x854_(FLT_MAX)
, x858_(FLT_MAX)
, mAttackObjectId(kInvalidUniqueId)
, x860_(15.f)
, x86c_(0.f)
, x870_(CVector3f::skZeroVector)
, x87c_(CVector3f::skZeroVector)
, x888_(10.f)
, mRagDollTimer(3.f)
, mTeamAiMgr(kInvalidUniqueId)
, mPitchBend(1.f)
, x898_(1.f)
, mRagDoll(nullptr)
, mPatrolTarget(kInvalidUniqueId)
, xd44_(0.f)
, xd58_(0.f)
, mSounds{p7.x438_, p7.x448_, p7.x458_, p7.x468_, p7.x478_, p7.x488_,
          p7.x498_, p7.x4a8_, p7.x4b8_, p7.x4c8_, p7.x4d8_} {
  const CAnimDataMP1* animData = GetModelData()->GetAnimationData();
  mHeadSegId = animData->GetLocatorSegId(rstl::string_l("Head_1"));
  mGunSegId = animData->GetLocatorSegId(rstl::string_l("L_gun_LCTR"));
  mMissileSegments.push_back(animData->GetLocatorSegId(rstl::string_l("L_Missile_LCTR")));
  mMissileSegments.push_back(animData->GetLocatorSegId(rstl::string_l("R_Missile_LCTR")));
  const CPASAnimParmData parms(pas::kAS_Step, CPASAnimParm::FromEnum(3), CPASAnimParm::FromEnum(1));
  mHeight = GetModelData()->GetScale().GetX() * GetAnimationDistance(parms);
  const CAABox bounds = GetBoundingBox();
  mHeight += 0.5f * (bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX());
  if (mData.mParticleGen1 != gkInvalidAssetId && mData.mParticleGen2 != gkInvalidAssetId &&
      mData.mParticleGen3 != gkInvalidAssetId) {
    const CObjectId& assets = info.GetOwner()->EntityGOC()->GetAreaAssetId();
    CGameArea& area = *info.GetOwner()->EntityGOC()->GetArea();
    mParticleGenDescs.emplace_back(
        NParticleUtilsMP1::build_gen_description(CObjectId(this->mData.mParticleGen1), assets));
    mParticleGenDescs.emplace_back(
        NParticleUtilsMP1::build_gen_description(CObjectId(this->mData.mParticleGen2), assets));
    mParticleGenDescs.emplace_back(
        NParticleUtilsMP1::build_gen_description(CObjectId(this->mData.mParticleGen3), assets));
    for (int i = 0; i < mParticleGenDescs.size(); ++i) {
      mParticleGens.push_back(rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
          area.GetSceneProxy(), mParticleGenDescs[i],
          NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                          mParticleData.mData))));
      mParticleGens[i]->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
  KnockBackCtrl().SetLocomotionDuringElectrocution(true);
  x491_2_ = false;
  mPathFindSearch.SetAllowOffMeshPathEndpointsForFliers(pInfo.AllowsOffMeshPathEndpoints());
}

CFlyingPirateMP1::~CFlyingPirateMP1() {}

void* CFlyingPirateMP1::TypesMatch(int type) const {
  if (type == kTI_CFlyingPirateMP1) {
    return const_cast< CFlyingPirateMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

bool CFlyingPirateMP1::Listen(const CVector3f& pos, EListenNoiseType type) {
  bool heard = false;
  if (mAlive) {
    const float hearingDistance = mData.mHearingDistance * mData.mHearingDistance;
    const CVector3f delta = pos - GetTranslation();
    if (delta.MagSquared() < hearingDistance &&
        (mDetectionHeightRange == 0.f ||
         delta.GetY() * delta.GetY() < mDetectionHeightRange * mDetectionHeightRange)) {
      mHearShot = true;
      heard = true;
    }
    if (type == kLNT_PlayerFire) {
      mCheckForProjectiles = true;
    }
  }
  const bool result = heard;
  return result;
}

void CFlyingPirateMP1::HackLieOnGround() {
  if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_LieOnGround) {
    BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
  }
}

void CFlyingPirateMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                       CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    break;
  case kSM_Alert:
    if (GetActive()) {
      mHitByPlayerProjectile = true;
    }
    break;
  case kSM_Activate:
    SquadAdd(mgr);
    break;
  case kSM_Deactivate:
  case kSM_Deleted:
    SquadRemove(mgr);
    if (mSoundHandle.IsValid()) {
      mSoundHandle.Stop();
      mSoundHandle.SetNull();
    }
    if (mRagDoll.get() != nullptr) {
      mRagDoll->StopSpinSound();
      mRagDoll = rstl::single_ptr< CFlyingPirateRagDollMP1 >();
    }
    break;
  default:
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_InitializedInArea: {
    for (auto it = (GetConnectionList().begin()); it != GetConnectionList().end(); ++it) {
      if (IsMP1State(*it, kSS_Retreat, true)) {
        const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
        if (CScriptCoverPointMP1* cover =
                TCastToPtr< CScriptCoverPointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
          cover->Reserve(GetUniqueId());
        }
      } else if (IsMP1Connection(mgr, *it, kSS_Patrol, kSM_Follow, true)) {
        mCanPatrol = true;
      } else if (IsMP1Connection(mgr, *it, kSS_Attack, kSM_Action, true)) {
        mAttackObjectId = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
      }
    }
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPathFindSearch.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    if (mData.x1e0_ > 0.f) {
      mPathFindSearch.SetMaxSearchRadiusOutsideRegion(mData.x1e0_);
    }
    if (GetActive()) {
      SquadAdd(mgr);
    }
    SetJetPackPower(mgr, mIsFlyingPirate, 0.f);
    ModelData()->AnimationData()->SetEffectState(skEyeParticlesName, true, mgr);
    break;
  }
  case kSM_Registered: {
    const float range = mData.x150_;
    const float delay = mData.x14c_;
    x86c_ = range * Area()->Random().Float() + delay;
    break;
  }
  case kSM_Falling:
    if (GetCoverPoint(mgr, mCurrentCoverPoint) != nullptr && !mVerticalMovement) {
      SetMovementType(mgr, kMT_OnGround);
      break;
    }
    if (GetBodyCtrl()->GetPercentageFrozen() == 0.f && !mFadeToDeath && !mSpinToDeath) {
      SetConstantForceWR(mgr, CVector3f(-0.f, -GetGravityConstant() * GetMass(mgr), 0.f));
    }
    mBurstFire.SetBurstType(0);
    break;
  case kSM_OnFloor:
    mBurstFire.SetBurstType(2);
    break;
  case kSM_Jumped:
    if (CScriptCoverPointMP1* cover = GetCoverPoint(mgr, mCurrentCoverPoint)) {
      mVerticalMovement = false;
      SetConstantForceWR(mgr, CVector3f(-0.f, -GetMass(mgr) * GetGravityConstant(), 0.f));
      AddMaterial(kMT_GroundCollider, mgr);
      SetMovementType(mgr, kMT_OffGround);
      SetDestPos(cover->GetTranslation());
      const CVector3f delta = cover->GetTranslation() - GetTranslation();
      if (delta.GetY() < 0.f) {
        SetMovementType(mgr, kMT_OnGround);
        CVector3f velocity = GetVelocityWR(mgr);
        const float gravity = GetGravityConstant();
        const float root =
            FastSqrtF(-(2.f * gravity * delta.GetY() - velocity.GetY() * velocity.GetY()));
        float verticalVelocity = -velocity.GetY();
        verticalVelocity += root;
        const float time = verticalVelocity / gravity;
        if (time > 0.f) {
          const CVector2f normal(CVector2f(delta.GetX(), delta.GetZ()).AsNormalized());
          const float speed = CVector2f(delta.GetX(), delta.GetZ()).Magnitude() / time;
          velocity.SetX(speed * normal.GetX());
          velocity.SetZ(speed * normal.GetY());
          SetVelocityWR(mgr, velocity);
          x870_ = CVector3f::skZeroVector;
          x87c_ = CVector3f::skZeroVector;
          x898_ = 1.f;
        }
      }
    }
    break;
  case kSM_Start:
    mStopped = false;
    break;
  case kSM_Stop:
    mStopped = true;
    break;
  case kSM_SetToZero:
    x6a2_4_ = true;
    break;
  default:
    break;
  }
}

void CFlyingPirateMP1::SetJetPackPower(CStateManager& mgr, bool active, float intensity) {
  if (!HasModelData()) {
    return;
  }
  CAnimDataMP1* animData = AnimationData();
  const rstl::string& name = mIsAquaPirate ? skScubaGearName : skJetPackName;
  if (active != mJetpackActive) {
    animData->SetEffectState(name, active, mgr);
    if (mIsAquaPirate) {
      animData->SetEffectState(skScubaBubblesName, active, mgr);
    }
    mJetpackActive = active;
  }
  if (active) {
    animData->SetEffectComponentExternalParam(name, 0, 0.75f * intensity + 2.25f);
    animData->SetEffectComponentExternalParam(name, 1, -0.13f * intensity + -0.1f);
  }
  if (!mIsAquaPirate) {
    bool sparks = active && intensity > 0.8f;
    if (sparks != mSparksActive) {
      animData->SetEffectState(skJetPackSparksName, sparks, mgr);
      mSparksActive = sparks;
    }
  }
}

void CFlyingPirateMP1::SetLandingSmoke(CStateManager& mgr, bool active) {
  if (!HasModelData()) {
    return;
  }
  if (active) {
    if (!mParticleGens.empty()) {
      float particleLevel = GetTranslation().GetY() - 5.f;
      CScriptCoverPointMP1* cover = GetCoverPoint(mgr, mCurrentCoverPoint);
      if (cover != nullptr) {
        particleLevel = cover->GetTranslation().GetY() - 1.f;
      }
      const CRayCastResultMP1 result = GameLogicMP1(mgr).RayStaticIntersection(
          GetTranslation(), CVector3f::skDownVector, GetTranslation().GetY() - particleLevel,
          skSolidFilter);
      int index = 1;
      if (result.IsValid()) {
        const CMaterialListMP1& material = result.GetMaterial();
        if (material.HasMaterial(kMT_Ice) || material.HasMaterial(kMT_Snow)) {
          index = 2;
        } else if (material.HasMaterial(kMT_Dirt) || material.HasMaterial(kMT_MudSlow) ||
                   material.HasMaterial(kMT_Sand)) {
          index = 0;
        }
        particleLevel = GetTranslation().GetY() - result.GetTime();
      }
      mParticleGens[index]->SetParticleEmission(true, CParticleGen::kR_Yes);
      NParticleUtilsMP1::elementgen_set_translation(
          *mParticleGens[index],
          CVector3f(GetTranslation().GetX(), particleLevel, GetTranslation().GetZ()));
    }
    AnimationData()->SetEffectState(skJetPackLandingSmokeName, true, mgr);
  } else {
    for (int i = 0; i < mParticleGens.size(); ++i) {
      mParticleGens[i]->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
    AnimationData()->SetEffectState(skJetPackLandingSmokeName, false, mgr);
  }
}

void CFlyingPirateMP1::SetFunctorsActive(CStateManager& mgr, bool active) {}

CVector3f CFlyingPirateMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                               const CVector3f& aimPos) {
  return GetTranslation();
}

void CFlyingPirateMP1::SquadAdd(CStateManager& mgr) {
  if (mTeamAiMgr == kInvalidUniqueId) {
    mTeamAiMgr = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
  }
  if (mTeamAiMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiMgr))) {
      team->JoinTeam(*this, CTeamAiRoleMP1::kTAR_Projectile, CTeamAiRoleMP1::kTAR_Unknown,
                     CTeamAiRoleMP1::kTAR_Invalid);
    }
  }
}

void CFlyingPirateMP1::SquadRemove(CStateManager& mgr) {
  if (mTeamAiMgr != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* team =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiMgr))) {
      if (team->IsPartOfTeam(GetUniqueId())) {
        team->QuitTeam(GetUniqueId());
        mTeamAiMgr = kInvalidUniqueId;
      }
    }
  }
}

void CFlyingPirateMP1::CheckForProjectiles(CStateManager& mgr) {
  if (mCheckForProjectiles) {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    const CVector3f extent(5.f, 5.f, 5.f);
    const CAABox box(playerPos - extent, playerPos + extent);
    x6a0_6_ = false;
    TEntityList nearList;
    GameLogicMP1(mgr).BuildNearList(
        nearList, box, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Projectile)), nullptr);
    for (int i = 0; i < nearList.size(); ++i) {
      if (const CGameProjectileMP1* const projectile =
              TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(nearList[i]))) {
        CVector3f delta = GetBoundingBox().GetCenterPoint() - projectile->GetTranslation();
        if (delta.IsNormalizable()) {
          if (CVector3f::Dot(GetTransform().GetColumn(2), delta) < 0.f) {
            delta.Normalize();
            CVector3f movement = projectile->GetVelocity();
            if (movement.IsNormalizable()) {
              movement.Normalize();
              if (CVector3f::Dot(movement, delta) > 0.939f) {
                x6a0_6_ = true;
              }
            }
          }
        } else {
          x6a0_6_ = true;
        }
        if (x6a0_6_) {
          break;
        }
      }
    }
    mCheckForProjectiles = false;
  }
}

bool CFlyingPirateMP1::LineOfSightTest(CStateManager& mgr, const CVector3f& start,
                                       const CVector3f& end, const CMaterialListMP1& exclude) {
  const CMaterialFilterMP1 filter =
      CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), exclude);
  return GameLogicMP1(mgr).LineOfSightTest(start, end, filter, this);
}

void CFlyingPirateMP1::UpdateCantSeePlayer(CStateManager& mgr) {
  if (x7dc_ % 7 == 0) {
    const CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    const CVector3f origin = GetGunEyePos();
    bool cantSee = true;
    if (LineOfSightTest(mgr, origin + GetTransform().GetColumn(0) /*R*/, target,
                        CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough))) {
      if (LineOfSightTest(mgr, origin - GetTransform().GetColumn(0) /*R*/, target,
                          CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough))) {
        cantSee = false;
      }
    }
    mCantSeePlayer = cantSee;
  }
  ++x7dc_;
}

CVector3f CFlyingPirateMP1::AvoidActors(CStateManager& mgr) {
  CVector3f separation = CVector3f::skZeroVector;
  const CVector3f extent(8.f, 8.f, 8.f);
  const CAABox box(GetTranslation() - extent, GetTranslation() + extent);
  TEntityList nearList;
  GameLogicMP1(mgr).BuildNearList(
      nearList, box, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character)), this);
  for (int i = 0; i < nearList.size(); ++i) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(nearList[i]))) {
      separation += mSteeringBehaviors.Separation(*this, actor->GetTranslation(), 10.f);
    }
  }
  CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  delta.SetY(0.f);
  separation += mSteeringBehaviors.Separation(*this, GetTranslation() + delta, 20.f);
  return separation;
}

pas::EStepDirection CFlyingPirateMP1::GetDodgeDirection(CStateManager& mgr, float arg) {
  const float argSquared = arg * arg;
  bool canDodgeLeft = true;
  bool canDodgeRight = true;
  bool canDodgeUp = true;
  bool canDodgeDown = true;
  pas::EStepDirection direction = pas::kSD_Invalid;
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPhysicsActorMP1* actor =
            TCastToConstPtr< CPhysicsActorMP1 >(*object->GetEntityMP1())) {
      if (actor != this && actor->GetAreaId() == GetAreaId()) {
        const CVector3f delta = actor->GetTranslation() - GetTranslation();
        const float magSquared = delta.MagSquared();
        if (magSquared < argSquared) {
          const CVector3f right = -GetTransform().GetColumn(0);
          const float rightDot = CVector3f::Dot(delta, right);
          if (rightDot > 0.866f * magSquared || (rightDot > 0.f && magSquared < 3.f)) {
            canDodgeRight = false;
          } else if (rightDot < 0.866f * -magSquared || (rightDot < 0.f && magSquared < 3.f)) {
            canDodgeLeft = false;
          }
          float upDot = CVector3f::Dot(delta, GetTransform().GetColumn(1));
          if (upDot > 0.866f * magSquared || (upDot > 0.f && magSquared < 3.f)) {
            canDodgeUp = false;
          } else if (upDot < 0.866f * -magSquared || (upDot < 0.f && magSquared < 3.f)) {
            canDodgeDown = false;
          }
        }
      }
    }
  }
  const CVector3f center = GetBoundingBox().GetCenterPoint();
  if (canDodgeRight) {
    if (!LineOfSightTest(mgr, center, center - arg * GetTransform().GetColumn(0),
                         CMaterialListMP1())) {
      canDodgeRight = false;
    }
  }
  if (canDodgeLeft) {
    if (!LineOfSightTest(mgr, center, center + arg * GetTransform().GetColumn(0),
                         CMaterialListMP1())) {
      canDodgeLeft = false;
    }
  }
  if (canDodgeUp) {
    if (!LineOfSightTest(mgr, center, center + arg * GetTransform().GetColumn(1),
                         CMaterialListMP1())) {
      canDodgeUp = false;
    }
  }
  if (canDodgeDown) {
    if (!LineOfSightTest(mgr, center, center - arg * GetTransform().GetColumn(1),
                         CMaterialListMP1())) {
      canDodgeDown = false;
    }
  }
  if ((canDodgeLeft || canDodgeRight) && (canDodgeUp || canDodgeDown)) {
    if ((Area()->Random().Next() & 0x4000) != 0) {
      canDodgeLeft = false;
      canDodgeRight = false;
    } else {
      canDodgeUp = false;
      canDodgeDown = false;
    }
  }
  if (canDodgeLeft && canDodgeRight) {
    if ((Area()->Random().Next() & 0x4000) != 0) {
      canDodgeLeft = false;
    } else {
      canDodgeRight = false;
    }
  }
  if (canDodgeUp && canDodgeDown) {
    const float height = mData.mFlyingHeight;
    if (GetTargetPos(mgr).GetY() - (GetTranslation().GetY() - -height) > 0.f) {
      canDodgeDown = false;
    } else {
      canDodgeUp = false;
    }
  }
  if (canDodgeUp) {
    direction = pas::kSD_Up;
  } else if (canDodgeDown) {
    direction = pas::kSD_Down;
  } else if (canDodgeLeft) {
    direction = pas::kSD_Left;
  } else if (canDodgeRight) {
    direction = pas::kSD_Right;
  }
  return direction;
}

CVector3f CFlyingPirateMP1::GetTargetPos(CStateManager& mgr) {
  if (mTargetId != GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mTargetId))) {
      if (actor->GetActive()) {
        return actor->GetTranslation();
      }
    }
    mLookTracking.SetLookTrackingUseTargetLocation(false);
    mTargetId = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
  }
  return GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
}

bool CFlyingPirateMP1::CanFireMissiles(CStateManager& mgr) {
  bool canFire = true;
  for (int i = 0; i < 2; ++i) {
    const CTransform4f xf = GetLctrTransform(mMissileSegments[i]);
    const CVector3f end = xf.GetTranslation() + 3.f * xf.GetColumn(2);
    if (!LineOfSightTest(mgr, xf.GetTranslation(), end,
                         CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough)) ||
        !LineOfSightTest(mgr, end, GetTargetPos(mgr),
                         CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough))) {
      x6a1_4_ = true;
      canFire = false;
      break;
    }
  }
  const bool result = canFire;
  return result;
}

void CFlyingPirateMP1::KnockBack(const CVector3f& pos, CStateManager& mgr,
                                 const CDamageInfoMP1& info, float magnitude, bool direct,
                                 bool inDeferred) {
  if (IsAlive()) {
    KnockBackCtrl().SetSeverity(mVerticalMovement ? pas::kS_Zero : pas::kS_One);
  } else if (!IsOnGround()) {
    const float chance = mData.x148_;
    if (Area()->Random().RangeF(0.f, 100.f) < chance) {
      mSpinToDeath = true;
      SetConstantForceWR(mgr, CVector3f::skZeroVector);
    } else {
      SetJetPackPower(mgr, false, 0.f);
      SetConstantForceWR(mgr, CVector3f(-0.f, -GetGravityConstant() * GetMass(mgr), 0.f));
    }
    KnockBackCtrl().SetAnimReactionRange(CKnockBackMgrMP1::kAR_Hurled,
                                         CKnockBackMgrMP1::kAR_Hurled);
    mVerticalMovement = false;
    const TUniqueId waypointId = GetConnectedObject(mgr, kSS_Retreat, kSM_Next);
    if (waypointId != kInvalidUniqueId) {
      const CActorMP1* actor =
          TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(waypointId));
    }
    const CVector3f homingPos = GameLogicMP1(mgr).GetPlayer()->GetHomingPosition(mgr, 0.f);
    const CVector3f delta = homingPos - GetTranslation();
    CVector3f cross = CVector3f::Cross(delta, CVector3f::skUpVector);
    if (close_enough(cross, CVector3f::skZeroVector, 0.0001f)) {
      cross = CVector3f::Cross(delta, CVector3f::skForwardVector);
    }
    cross = Area()->Random().RangeF(-5.f, 5.f) * cross.AsNormalized();
    SetDestPos(homingPos + cross);
    mLookTracking.StopLookTracking();
  }
  CPatternedMP1::KnockBack(pos, mgr, info, magnitude, direct, inDeferred);
  if (IsAlive()) {
    switch (KnockBackCtrl().GetActiveParms().mAnimReaction) {
    case CKnockBackMgrMP1::kAR_Hurled:
      if (!GetBodyCtrl()->IsFrozen()) {
        mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("GetUpNow"));
        mStateMachineState.SetDelay(mData.mKnockBackDelay);
      }
      x6a1_4_ = false;
      mVerticalMovement = false;
      NMP1AudioUtils::CSfxManager::AddEmitter(mData.mKnockBackSfx, *GetOwnerGOC(),
                                              GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                              uchar(127), true, false, 0x7f, 0);
      break;
    }
  } else
    switch (KnockBackCtrl().GetActiveParms().mAnimReaction) {
    case CKnockBackMgrMP1::kAR_Hurled:
      mSoundHandle = NMP1AudioUtils::CSfxManager::AddEmitter(
          mData.mDeathSfx, *GetOwnerGOC(), GetAudioEmitterTransform(), CVector3f::skZeroVector,
          uchar(127), true, false, 0x7f, 0);
      if (mFadeToDeath) {
        mSpinToDeath = false;
        SetJetPackPower(mgr, false, 0.f);
        SetConstantForceWR(mgr, CVector3f(-0.f, -GetGravityConstant() * GetMass(mgr), 0.f));
      }
      break;
    }
}

void CFlyingPirateMP1::MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound p2) {
  CTransform4f xf = GetTransform();
  const CAnimDataMP1* animData = GetAnimationData();
  const CSegId root =
      animData->GetLocatorSegId((animData->Pose_IsLegacy() ? skLegacyParts : skParts)[14]);
  if (root != CSegId()) {
    if (const CChar* chr = animData->GetChar()) {
      xf = chr->GetTransform(root.GetId()).AsOrthonormalized();
    }
  }
  const TUniqueId id = CExplosionMP1GOC::CreateExplosionGameObject(
      mgr, mData.mParticleGenDesc, *GetOwnerGOC()->EntityGOC()->GetArea(), rstl::string_l(""), xf,
      0, CVector3f(1.5f, 1.5f, 1.5f), skWhite);
  if (id != kInvalidUniqueId) {
    GameLogicMP1(mgr).ApplyDamageToWorld(mgr, GetUniqueId(), *this, GetTranslation(), mData.mDInfo,
                                         NStateManagerLogicDefaults::default_damage_filter());
    GameLogicMP1(mgr).GetCameraManager()->AddCameraShaker(
        mgr, CCameraShakeDataMP1::HardHorizShake(0.5f, 0.3f), true, true);
  }
  CPatternedMP1::MassiveDeath(mgr, p2);
}

void CFlyingPirateMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  if (mCanPatrol) {
    CPatternedMP1::Patrol(mgr, msg, dt);
    switch (msg) {
    case kStateMsg_Activate:
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
      mPatrolTarget = mDestObj;
      xd44_ = 0.f;
      break;
    case kStateMsg_Update:
      if (mDestObj != mPatrolTarget) {
        mPatrolTarget = mDestObj;
        xd44_ = 0.f;
      }
      if (mPatrolState == kPS_Patrol) {
        const CVector3f direction = (mDestPos - GetTranslation()).AsNormalized();
        const float speed = mMoveSpeed * mData.x154_;
        xd44_ = dt * speed + xd44_;
        xd44_ = CMath::FastMin(xd44_, speed);
        x87c_ = (dt * (xd44_ * dt)) * direction;
        x898_ = 1.5f * mMoveSpeed;
        x870_ += x87c_;
      }
      switch (mBehaviorOrient) {
      case kBO_Constant:
        BodyCtrl()->CommandMgr().DeliverTargetVector(GetTargetPos(mgr) - GetTranslation());
        break;
      }
      UpdateCantSeePlayer(mgr);
      break;
    case kStateMsg_Deactivate:
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
      break;
    }
  }
}

void CFlyingPirateMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::Patrol(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    mDestObj = GetConnectedObject(mgr, kSS_Attack, kSM_Follow);
    const TUniqueId& id = mDestObj;
    if (id != kInvalidUniqueId) {
      if (const CScriptWaypointMP1* waypoint =
              TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id))) {
        mBehaviorOrient = static_cast< EBehaviorOrient >(waypoint->GetBehaviorOrient());
        mMoveSpeed = waypoint->GetSpeed();
      }
    }
    mPatrolTarget = mDestObj;
    xd44_ = 0.f;
    break;
  }
  case kStateMsg_Update:
    if (mDestObj != mPatrolTarget) {
      mPatrolTarget = mDestObj;
      xd44_ = 0.f;
    }
    if (mPatrolState == kPS_Patrol) {
      const CVector3f direction = (mDestPos - GetTranslation()).AsNormalized();
      const float speed = mMoveSpeed * mData.x154_;
      xd44_ = dt * speed + xd44_;
      xd44_ = CMath::FastMin(xd44_, speed);
      x87c_ = (dt * (xd44_ * dt)) * direction;
      x898_ = 1.5f * mMoveSpeed;
      x870_ += x87c_;
    }
    switch (mBehaviorOrient) {
    case kBO_Constant: {
      const CVector3f target = GetTargetPos(mgr) - GetTranslation();
      BodyCtrl()->CommandMgr().DeliverTargetVector(target);
      break;
    }
    }
    UpdateCantSeePlayer(mgr);
    break;
  }
}

void CFlyingPirateMP1::UpdateAvoidanceStuckTimer(CStateManager& mgr, float dt) {
  if (xd58_ > 0.f) {
    xd58_ -= dt;
  } else if (Stuck(mgr, 0.f) || mSolidCollision) {
    xd58_ = 3.f;
  }
}

bool CFlyingPirateMP1::PatternOver(CStateManager& mgr, float arg) {
  return mDestObj == kInvalidUniqueId;
}

bool CFlyingPirateMP1::HearShot(CStateManager& mgr, float arg) {
  const bool heard = mHearShot;
  mHearShot = false;
  return heard;
}

bool CFlyingPirateMP1::HearPlayer(CStateManager& mgr, float arg) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  bool heard = false;
  if (player.GetVelocityWR(mgr).MagSquared() > 0.1f) {
    const CVector3f delta = player.GetTranslation() - GetTranslation();
    if (delta.MagSquared() < mData.mHearingDistance * mData.mHearingDistance) {
      heard = true;
    }
  }
  return heard;
}

void CFlyingPirateMP1::Taunt(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    x6a0_4_ = true;
    mLookTracking.StartLookTracking(false);
    bool foundPirate = false;
    for (TMP1ObjectIterator< TListeningAiMP1List > it(
             GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
         const IMP1EntityBaseGOC* object = it.Next();) {
      if (const CSpacePirateMP1* pirate =
              TCastToConstPtr< CSpacePirateMP1 >(*object->GetEntityMP1())) {
        if (!pirate->GetEnableAim() && pirate->IsAlive() && pirate->GetAreaId() == GetAreaId() &&
            (pirate->GetTranslation() - GetTranslation()).MagSquared() <
                mData.mHearingDistance * mData.mHearingDistance) {
          foundPirate = true;
        }
      }
    }
    x79c_ = foundPirate ? 0 : 1;
    if (mTargetId == kInvalidUniqueId) {
      mTargetId = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
    }
    break;
  }
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    if (x79c_ == 0) {
      GameLogicMP1(mgr).InformListeners(GetTranslation(), kLNT_PlayerFire);
    }
    break;
  }
}

void CFlyingPirateMP1::GetUp(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgr,
                                   GetUniqueId(), true);
    break;
  case kStateMsg_Update:
    if (BodyCtrl()->GetCurrentStateId() == pas::kAS_LieOnGround) {
      CPathFindSearchMP1::EResult result =
          mPathFindSearch.Search(GetTranslation(), GetTranslation());
      if (result == CPathFindSearchMP1::kR_NoSourcePoint) {
        mPendingDeath = true;
        return;
      }
    }
    TryCommand(mgr, pas::kAS_Getup, &CPatternedMP1::TryGetUp, 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

void CFlyingPirateMP1::Bounce(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgr,
                                   GetUniqueId(), true);
    break;
  case kStateMsg_Update:
    switch (GetBodyCtrl()->GetCurrentStateId()) {
    case pas::kAS_Hurled:
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
      mVerticalMovement = true;
      break;
    case pas::kAS_LieOnGround:
      BodyCtrl()->CommandMgr().DeliverCmd(CBCGetupCmdMP1(pas::kGetup_Zero));
      break;
    case pas::kAS_Locomotion:
      mStateMachineState.SetCodeTrigger();
      break;
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CFlyingPirateMP1::Lurk(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    ReleaseCoverPoint(mgr, mCurrentCoverPoint);
    mCantSeePlayer = true;
    x7d8_ = 0.f;
    x7dc_ = 0;
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgr,
                                   GetUniqueId(), true);
    mStateMachineState.SetDelay(3.f);
    SetJetPackPower(mgr, true, 0.f);
    mAggressionChecked = false;
    break;
  case kStateMsg_Update:
    UpdateCantSeePlayer(mgr);
    if (mAnimState != kAS_NotReady) {
      TryCommand(mgr, pas::kAS_Turn, &CPatternedMP1::TryTurn, 0);
    }
    if (mAnimState != kAS_Repeat) {
      mDestPos = GetTargetPos(mgr);
      CVector3f delta = mDestPos - GetTranslation();
      delta.SetY(0.f);
      if (CVector3f::Dot(GetTransform().GetColumn(2), delta.AsNormalized()) < 0.8f) {
        mAnimState = kAS_Ready;
      }
    }
    break;
  case kStateMsg_Deactivate:
    x6a1_1_ = false;
    x6a1_4_ = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

bool CFlyingPirateMP1::CoverCheck(CStateManager& mgr, float arg) {
  if (x888_ <= 0.f) {
    x888_ = 10.f;
    const float chance = mData.mCoverCheckChance;
    return Area()->Random().RangeF(0.f, 100.f) < chance;
  }
  return false;
}

bool CFlyingPirateMP1::CoverFind(CStateManager& mgr, float arg) {
  bool found = false;
  float closestMag = mData.mMaxCoverDistance * mData.mMaxCoverDistance;
  const CScriptCoverPointMP1* closest = nullptr;
  for (TMP1ObjectIterator< TAiWaypointMP1List > it(
           GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_AiWaypoint));
       const IMP1EntityBaseGOC* object = it.Next();) {
    if (const CScriptCoverPointMP1* cover =
            TCastToConstPtr< CScriptCoverPointMP1 >(*object->GetEntityMP1())) {
      if (cover->GetActive() && cover->ShouldLandHere() && !cover->GetInUse(GetUniqueId()) &&
          cover->GetAreaId() == GetAreaId()) {
        float mag = (GetTranslation() - cover->GetTranslation()).MagSquared();
        if (mag < closestMag) {
          closestMag = mag;
          closest = cover;
        }
      }
    }
  }
  if (closest != nullptr) {
    ReleaseCoverPoint(mgr, mCurrentCoverPoint);
    if (CScriptCoverPointMP1* cover = TCastToPtr< CScriptCoverPointMP1 >(
            GameLogicMP1(mgr).ObjectById(closest->GetUniqueId()))) {
      SetCoverPoint(cover, mCurrentCoverPoint);
      found = true;
      mId2 = mCurrentCoverPoint;
    }
  }
  return found;
}

bool CFlyingPirateMP1::ShouldAttack(CStateManager& mgr, float arg) {
  bool shouldAttack = false;
  const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamAiMgr, GetUniqueId());
  if ((role == nullptr || role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Projectile) &&
      mTargetId == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() && (x86c_ <= 0.f || x854_ < 1.f) &&
      CanFireMissiles(mgr)) {
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    if (delta.GetY() * delta.GetY() < delta.GetX() * delta.GetX() + delta.GetZ() * delta.GetZ()) {
      if (mTeamAiMgr == kInvalidUniqueId ||
          CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgr,
                                           GetUniqueId())) {
        float range = mData.x150_;
        float delay = mData.x14c_;
        shouldAttack = true;
        x86c_ = range * Area()->Random().Float() + delay;
      }
    }
  }
  return shouldAttack;
}

void CFlyingPirateMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    if (!mAggressionChecked) {
      float chance;
      if (x858_ < 3.f) {
        chance = 2.f * mData.mAggressionChance;
      } else {
        chance = mData.mAggressionChance;
      }
      mAggressive = Area()->Random().RangeF(0.f, 100.f) < chance;
      mAggressionChecked = true;
    }
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 1);
    BodyCtrl()->FaceDirection(
        mgr, (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).AsNormalized(),
        dt);
    HackLieOnGround();
    UpdateCantSeePlayer(mgr);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    mAggressive = false;
    break;
  }
}

bool CFlyingPirateMP1::SpotPlayer(CStateManager& mgr, float arg) {
  const CVector3f dir = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) - GetGunEyePos();
  float distance = dir.Magnitude();
  float angle = mDetectionAngle;
  return CVector3f::Dot(dir, GetTransform().GetColumn(2)) > distance * angle;
}

bool CFlyingPirateMP1::LineOfSight(CStateManager& mgr, float arg) { return !mCantSeePlayer; }

bool CFlyingPirateMP1::InRange(CStateManager& mgr, float arg) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector3f pos = player.GetTranslation();
  return __builtin_fabsf(pos.GetY()) < mMinAttackRange &&
         pos.MagSquared() < mMaxAttackRange * mMaxAttackRange;
}

void CFlyingPirateMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    mDestPos = GetTargetPos(mgr);
    CVector3f delta = mDestPos - GetTranslation();
    delta.SetY(0.f);
    if (CVector3f::Dot(GetTransform().GetColumn(2), delta.AsNormalized()) < 0.8f) {
      mAnimState = kAS_Ready;
    }
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Turn, &CPatternedMP1::TryTurn, 0);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

bool CFlyingPirateMP1::ShouldDodge(CStateManager& mgr, float arg) {
  bool dodge = x6a1_4_;
  if (!x6a1_4_ && !x6a1_1_) {
    const CVector3f delta = GetTargetPos(mgr) - GetTranslation();
    if (CVector3f::Dot(delta, GetTransform().GetColumn(2)) > 0.f &&
        (x854_ < 0.33f || x858_ < 0.33f) && x7d8_ < 0.5f) {
      dodge = true;
    }
  }
  return dodge;
}

void CFlyingPirateMP1::Dodge(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mDodgeDirection = GetDodgeDirection(mgr, mHeight);
    if (mDodgeDirection == pas::kSD_Invalid) {
      mDodgeDirection = (Area()->Random().Next() & 0x4000) != 0 ? pas::kSD_Left : pas::kSD_Right;
    }
    SetJetPackPower(mgr, true, 1.f);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryDodge, mDodgeDirection);
    UpdateCantSeePlayer(mgr);
    x898_ = CMath::FastMax(1.f, 2.f - mStateMachineState.GetTime());
    HackLieOnGround();
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    x6a1_4_ = false;
    break;
  }
}

bool CFlyingPirateMP1::ShotAt(CStateManager& mgr, float arg) { return x858_ < (arg ? arg : 0.5f); }

bool CFlyingPirateMP1::Attacked(CStateManager& mgr, float arg) {
  return x854_ < (arg ? arg : 0.5f);
}

bool CFlyingPirateMP1::ShouldSpecialAttack(CStateManager& mgr, float arg) {
  if (mFlavor == kFT_One && mAttackObjectId != kInvalidUniqueId && x860_ <= 0.f) {
    x860_ = 15.f * Area()->Random().Float() + 15.f;
    if (!GameLogicMP1(mgr).GetPlayer()->CheckOrbitDisableSourceList()) {
      if (const CActorMP1* actor =
              TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mAttackObjectId))) {
        if (mTeamAiMgr == kInvalidUniqueId ||
            CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgr,
                                             GetUniqueId())) {
          SetDestPos(actor->GetTranslation() + 15.f * CVector3f::skDownVector);
          mIsMoving = true;
          return true;
        }
      }
    }
  }
  return false;
}

void CFlyingPirateMP1::Jump(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    mVerticalMovement = true;
    RemoveMaterial(kMT_GroundCollider, mgr);
    SetMovementType(mgr, kMT_Stepped);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    x888_ = 10.f;
    SetJetPackPower(mgr, true, 1.f);
    SetLandingSmoke(mgr, true);
    float chance = mData.x1d8_;
    mAggressive = Area()->Random().RangeF(0.f, 100.f) < chance;
    break;
  }
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    SetJetPackPower(mgr, true, 0.5f);
    SetLandingSmoke(mgr, false);
    mAggressive = false;
    break;
  }
}

bool CFlyingPirateMP1::Landed(CStateManager& mgr, float arg) {
  return BodyCtrl()->GetCurrentStateId() == pas::kAS_LieOnGround;
}

bool CFlyingPirateMP1::InPosition(CStateManager& mgr, float arg) {
  CScriptCoverPointMP1* cover = GetCoverPoint(mgr, mCurrentCoverPoint);
  if (cover != nullptr) {
    const CVector3f delta = cover->GetTranslation() - GetTranslation();
    return delta.GetY() < 0.f && delta.Magnitude() < 4.f;
  }
  return true;
}

void CFlyingPirateMP1::Land(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    SetLandingSmoke(mgr, true);
    SetJetPackPower(mgr, true, 1.f);
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Jump, &CPatternedMP1::TryJump, 0);
    if (mAnimState == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    SetLandingSmoke(mgr, false);
    SetJetPackPower(mgr, false, 0.f);
    break;
  }
}

void CFlyingPirateMP1::Walk(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    SetJetPackPower(mgr, false, 0.f);
    break;
  case kStateMsg_Update:
    if (mAnimState != kAS_NotReady) {
      TryCommand(mgr, pas::kAS_Turn, &CPatternedMP1::TryTurn, 0);
    }
    if (mAnimState != kAS_Repeat) {
      mDestPos = GetTargetPos(mgr);
      CVector3f delta = mDestPos - GetTranslation();
      delta.SetY(0.f);
      if (CVector3f::Dot(GetTransform().GetColumn(2), delta.AsNormalized()) < 0.8f) {
        mAnimState = kAS_Ready;
      }
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    mVerticalMovement = true;
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    break;
  }
}

void CFlyingPirateMP1::ProjectileAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mIsAttackingObject = true;
    mAnimState = kAS_Ready;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, 0);
    HackLieOnGround();
    break;
  case kStateMsg_Deactivate:
    mIsAttackingObject = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

void CFlyingPirateMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    if (mIsMoving) {
      target = mDestPos;
    } else if (const CScriptCoverPointMP1* cover = GetCoverPoint(mgr, mCurrentCoverPoint)) {
      target = cover->GetTranslation();
    }
    if (GetSearchPath()->Search(GetTranslation(), target) != CPathFindSearchMP1::kR_Success) {
      bool search = false;
      switch (GetSearchPath()->GetResult()) {
      case CPathFindSearchMP1::kR_NoPath:
      case CPathFindSearchMP1::kR_NoSourcePoint:
        search = !mBreadCrumb.HasPoint() ||
                 GetSearchPath()->Search(mBreadCrumb.GetPoint(*this), target) !=
                     CPathFindSearchMP1::kR_Success;
        break;
      case CPathFindSearchMP1::kR_NoDestPoint:
        search = true;
        break;
      default:
        break;
      }
      if (search && GetSearchPath()->FindClosestReachablePoint(GetTranslation(), target) ==
                        CPathFindSearchMP1::kR_Success) {
        GetSearchPath()->Search(GetTranslation(), target);
      }
    }
    SetJetPackPower(mgr, true, 0.5f);
    xd58_ = 0.f;
    break;
  }
  case kStateMsg_Update: {
    CVector3f move = CVector3f::skZeroVector;
    if (!GetSearchPath()->IsShagged() && !GetSearchPath()->IsOver()) {
      CVector3f out = GetTranslation() + GetTransform().GetColumn(2);
      GetSearchPath()->GetSplinePointWithLookahead(out, GetTranslation(), 3.f);
      if (GetSearchPath()->SegmentOver(out)) {
        GetSearchPath()->Advance();
      }
      move = out - GetTranslation();
      if (move.IsNormalizable()) {
        move.Normalize();
      }
    }
    UpdateAvoidanceStuckTimer(mgr, dt);
    const float avoidance = xd58_ > 0.f ? 1.f : 3.f;
    move += avoidance * AvoidActors(mgr);
    if (move.IsNormalizable()) {
      move.Normalize();
    }
    float speed = x858_ < 2.f ? 4.f : 1.f;
    const float multiplier = 1.5f * speed;
    speed = dt * (dt * (speed * mData.x154_));
    x87c_ = speed * move;
    x898_ = multiplier;
    x870_ += x87c_;
    const CVector3f face = (GetTargetPos(mgr) - GetTranslation()).AsNormalized();
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, face, 1.f));
    UpdateCantSeePlayer(mgr);
    break;
  }
  case kStateMsg_Deactivate:
    mIsMoving = false;
    break;
  }
}

void CFlyingPirateMP1::Retreat(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    const CVector3f playerPos = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    CVector3f target =
        GetTranslation() - mMinAttackRange * (playerPos - GetTranslation()).AsNormalized();
    float targetZ = playerPos.GetY();
    targetZ += mData.mFlyingHeight;
    target.SetY(targetZ);
    if (GetSearchPath()->OnPath(target) == CPathFindSearchMP1::kR_NoSourcePoint) {
      GetSearchPath()->FindClosestReachablePoint(GetTranslation(), target);
      target.SetY(target.GetY() + mData.mFlyingHeight);
      if ((playerPos - target).MagSquared() < 0.25f * mMinAttackRange * mMinAttackRange) {
        target = GetTranslation() + mMinAttackRange * (playerPos - GetTranslation()).AsNormalized();
        float targetZ = playerPos.GetY();
        targetZ += mData.mFlyingHeight;
        target.SetY(targetZ);
        if (GetSearchPath()->OnPath(target) == CPathFindSearchMP1::kR_NoSourcePoint) {
          GetSearchPath()->FindClosestReachablePoint(GetTranslation(), target);
          target.SetY(target.GetY() + mData.mFlyingHeight);
        }
      }
    }
    GetSearchPath()->Search(GetTranslation(), target);
    SetJetPackPower(mgr, true, 0.5f);
    xd58_ = 0.f;
    break;
  }
  case kStateMsg_Update: {
    CVector3f move = CVector3f::skZeroVector;
    if (!GetSearchPath()->IsOver()) {
      CVector3f out = GetTranslation() + GetTransform().GetColumn(2);
      GetSearchPath()->GetSplinePointWithLookahead(out, GetTranslation(), 3.f);
      if (GetSearchPath()->SegmentOver(out)) {
        GetSearchPath()->Advance();
      }
      move = out - GetTranslation();
      if (move.IsNormalizable()) {
        move.Normalize();
      }
    }
    UpdateAvoidanceStuckTimer(mgr, dt);
    const float avoidance = xd58_ > 0.f ? 1.f : 3.f;
    move += avoidance * AvoidActors(mgr);
    if (move.IsNormalizable()) {
      move.Normalize();
    }
    float speed = x858_ < 2.f ? 4.f : 1.f;
    const float multiplier = 1.5f * speed;
    speed = dt * (dt * (speed * mData.x154_));
    x87c_ = speed * move;
    x898_ = multiplier;
    x870_ += x87c_;
    const CVector3f face = (GetTargetPos(mgr) - GetTranslation()).AsNormalized();
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(move, face, 1.f));
    UpdateCantSeePlayer(mgr);
    break;
  }
  case kStateMsg_Deactivate:
    break;
  }
}

bool CFlyingPirateMP1::ShouldMove(CStateManager& mgr, float arg) {
  CVector3f delta = GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  float random = Area()->Random().Float();
  if (random < 0.5f) {
    random = Area()->Random().RangeF(-25.f, -15.f);
  } else {
    random = Area()->Random().RangeF(15.f, 25.f);
  }
  CVector3f dest = GetTranslation() + random * CVector3f::Cross(delta, CVector3f::skUpVector).AsNormalized();
  dest.SetY(GameLogicMP1(mgr).GetPlayer()->GetTranslation().GetY() + mData.mFlyingHeight);
  SetDestPos(dest);
  mIsMoving = true;
  return true;
}

bool CFlyingPirateMP1::Stuck(CStateManager& mgr, float arg) {
  return mStateMachineState.GetTime() > 0.5f &&
         (CPatternedMP1::Stuck(mgr, arg) ||
          GetSearchPath()->GetResult() != CPathFindSearchMP1::kR_Success);
}

bool CFlyingPirateMP1::AggressionCheck(CStateManager& mgr, float arg) { return mAggressive; }

void CFlyingPirateMP1::Enraged(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Update:
    x87c_ = (dt * (dt * mData.x154_)) * CVector3f::skUpVector;
    x898_ = 1.5f;
    x870_ += x87c_;
    BodyCtrl()->CommandMgr().DeliverCmd(CBCLocomotionCmdMP1(
        CVector3f::skUpVector, (GetTargetPos(mgr) - GetTranslation()).AsNormalized(), 1.f));
    break;
  }
}

void CFlyingPirateMP1::Dead(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::Dead(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate:
    mLookTracking.StopLookTracking();
    AnimationData()->SetEffectState(skEyeParticlesName, false, mgr);
    CScriptTeamAiMgrMP1::EndAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgr,
                                   GetUniqueId(), true);
    break;
  case kStateMsg_Update:
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

bool CFlyingPirateMP1::AnimOver(CStateManager& mgr, float arg) {
  if (BodyCtrl()->GetCurrentStateId() == pas::kAS_Death) {
    return true;
  }
  return CPatternedMP1::AnimOver(mgr, arg);
}

void CFlyingPirateMP1::Explode(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    RemoveMaterial(kMT_Target, kMT_Orbit, kMT_GroundCollider, kMT_Solid, mgr);
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    if (!mFadeToDeath) {
      MassiveDeath(mgr, kPS_Yes);
    }
    break;
  case kStateMsg_Update:
    if (mStateMachineState.GetTime() > 0.1f) {
      DeathDelete(mgr);
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CFlyingPirateMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float dt) {
  if (msg == kStateMsg_Activate) {
    mPendingDeath = true;
  }
}

bool CFlyingPirateMP1::ShouldRetreat(CStateManager& mgr, float arg) {
  bool shouldRetreat = false;
  if (x6a2_4_) {
    TUniqueId id = GetConnectedObject(mgr, kSS_Patrol, kSM_Follow);
    const CScriptWaypointMP1* waypoint =
        TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id));
    if (waypoint == nullptr) {
      id = GetConnectedObject(mgr, kSS_Retreat, kSM_Follow);
      waypoint = TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(id));
    }
    if (waypoint != nullptr) {
      x6a2_4_ = false;
      shouldRetreat = true;
      mDestObj = id;
      SetDestPos(waypoint->GetTranslation());
      mReflectedDestPos = GetTranslation();
      mInPosition = false;
      mIsMoving = true;
      mHearShot = false;
      x6a0_4_ = false;
      mHitByPlayerProjectile = false;
    }
  }
  return shouldRetreat;
}

bool CFlyingPirateMP1::FireProjectile(CStateManager& mgr, float dt) {
  bool fired = false;
  const CTransform4f xf = GetLctrTransform(mGunSegId);
  if (!IsAlive()) {
    fired =
        LaunchProjectile(xf, mgr, 8, CWeaponMP1::kPA_None, false,
                         rstl::optional_object< TLockedToken< CGenDescription > >(),
                         CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f), false) != nullptr;
  } else {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mTargetId))) {
      CVector3f origin = actor->GetTranslation();
      const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
      if (mTargetId == player.GetUniqueId()) {
        origin = ProjectileInfo()->PredictInterceptPos(
            mgr, xf.GetTranslation(), player.GetAimPosition(mgr, 0.f), player, true, dt);
      }
      CVector3f delta = origin - xf.GetTranslation();
      float distance = delta.Magnitude();
      delta *= 1.f / distance;
      float dot = CVector3f::Dot(xf.GetColumn(2), delta);
      if (dot > 0.707f || (distance < 6.f && dot > 0.5f)) {
        if (LineOfSightTest(mgr, xf.GetTranslation(), origin,
                            CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough))) {
          origin += GetTransform().Rotate(mBurstFire.GetDistanceCompensatedError(distance, 6.f));
          const CTransform4f aimXf = CTransform4f::LookAt(xf.GetTranslation(), origin,
                                                          CVector3f::skUpVector, 1.9073486e-06f);
          fired = LaunchProjectile(aimXf, mgr, 8, CWeaponMP1::kPA_None, false,
                                   rstl::optional_object< TLockedToken< CGenDescription > >(),
                                   CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f),
                                   false) != nullptr;
        }
      }
    }
  }
  if (fired) {
    const CPASAnimParmData parms(pas::kAS_AdditiveReaction, CPASAnimParm::FromEnum(2));
    const rstl::pair< float, int > anim = GetBodyCtrl()->FindBestAnimation(parms, Area()->Random());
    if (anim.first > 0.f) {
      AnimationData()->AddAdditiveAnimation(anim.second, 1.f, false, true);
    }
    NMP1AudioUtils::CSfxManager::AddEmitter(mData.mGunSfx, *GetOwnerGOC(),
                                            GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                            true, false, 0x7f, 0);
  }
  const bool result = fired;
  return result;
}

CProjectileInfoMP1* CFlyingPirateMP1::ProjectileInfo() { return &mData.mGunProjectileInfo; }

void CFlyingPirateMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                       EUserEventType type, float dt) {
  bool handled = false;
  switch (type) {
  case kUE_Projectile: {
    CProjectileInfoMP1& info =
        mIsAttackingObject ? mData.mAltProjectileInfo2 : mData.mAltProjectileInfo1;
    if (info.Token().TryToCache() &&
        GameLogicMP1(mgr).CanCreateProjectile(GetUniqueId(), kWT_AI, 16)) {
      const CTransform4f xf = GetLctrTransform(node);
      const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
          true, mgr, info.Token(), kWT_AI, xf, kMT_Character, info.GetDamage(), GetUniqueId(),
          GetAreaId(),
          mIsAttackingObject ? mAttackObjectId : GameLogicMP1(mgr).GetPlayer()->GetUniqueId(),
          CWeaponMP1::kPA_None, false, CVector3f(1.f, 1.f, 1.f),
          rstl::optional_object< TLockedToken< CGenDescription > >(),
          rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
          CObjectId::Invalid(), false, 1.f);
      if (CEnergyProjectileMP1* projectile =
              TCastToPtr< CEnergyProjectileMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
        if (!mIsAttackingObject) {
          projectile->SetCameraShakeData(CCameraShakeDataMP1::HardHorizShakeDistance(
              0.3f, 0.2f, 50.f, projectile->GetTranslation()));
          if (mIsAquaPirate) {
            projectile->SetMinHomingDistance(mData.mProjectileHomingDistance);
          }
        }
      }
    }
    handled = true;
    break;
  }
  case kUE_DeGenerate:
  case kUE_BecomeRagDoll:
    if (mRagDoll.get() == nullptr && HealthInfo(mgr)->GetHP() <= 0.f) {
      const rstl::intrusive_ptr< CCharSolver > solver =
          GetRagdollSolver(*AnimationData(), CFlyingPirateRagdoll::skStaticName);
      mRagDoll = rstl::single_ptr< CFlyingPirateRagDollMP1 >(
          NEW CFlyingPirateRagDollMP1(solver, mgr, this, mData.mRagDollSfx1, mData.mRagDollSfx2));
    }
    handled = true;
    break;
  case kUE_EggLay:
  case kUE_TakeOff:
  case kUE_SoundPlay:
  case kUE_SoundStop:
  case kUE_EffectOn:
  case kUE_EffectOff: {
    CObjectId sound = CObjectId::Invalid();
    ETrackedEmitterShouldLoop loop = kTL_Yes;
    const char* name = "UNKNOWN";
    switch (type) {
    case kUE_EggLay:
      sound = mSounds[4];
      name = "kUEVT_EggLay";
      break;
    case kUE_TakeOff:
      sound = mIsAquaPirate ? mSounds[1] : mSounds[0];
      loop = kTL_No;
      name = "kUEVT_Takeoff";
      break;
    case kUE_SoundPlay:
      sound = mIsAquaPirate ? mSounds[3] : mSounds[2];
      name = "kUEVT_SoundPlay";
      break;
    case kUE_SoundStop:
      sound = mIsAquaPirate ? mSounds[10] : mSounds[9];
      name = "kUEVT_SoundStop";
      break;
    case kUE_EffectOn:
      sound = mIsAquaPirate ? mSounds[6] : mSounds[5];
      name = "kUEVT_EffectOn";
      break;
    case kUE_EffectOff:
      sound = mIsAquaPirate ? mSounds[8] : mSounds[7];
      name = "kUEVT_EffectOff";
      break;
    default:
      break;
    }
    if (node.GetValue() == 1) {
      RequestPlayTrackedEmitterSound(mgr, sound, loop, name);
    } else {
      RequestStopTrackedEmitterSound(mgr, sound, name);
    }
    handled = true;
    break;
  }
  default:
    break;
  }
  if (!handled) {
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
  }
}

void CFlyingPirateMP1::CalculateRenderBounds() {
  if (mRagDoll.get() != nullptr && mRagDoll->IsPrimed()) {
    const CAABox bounds = mRagDoll->GetRenderBounds();
    const CVector3f scale = 0.25f * GetModelData()->GetScale();
    SetRenderBounds(CAABox(bounds.GetMinPoint() - scale, bounds.GetMaxPoint() + scale));
  } else {
    CActorMP1::CalculateRenderBounds();
  }
}

void CFlyingPirateMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  mBreadCrumb.TryDropCrumb(*this);
  if (!GetBodyCtrl()->GetIsActive()) {
    BodyCtrl()->Activate(mgr);
    if (mIsFlyingPirate) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
      mVerticalMovement = true;
    }
  }
  const bool inCineCam = GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera();
  if (inCineCam && !mPrevInCineCam) {
    RemoveMaterial(kMT_AIBlock, mgr);
    CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
    include.Remove(kMT_AIBlock);
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(include, GetMaterialFilter().GetExcludeList()));
  } else if (!inCineCam && mPrevInCineCam) {
    AddMaterial(kMT_AIBlock, mgr);
    SetMaterialFilter(mgr,
                      CMaterialFilterMP1::MakeIncludeExclude(
                          GetMaterialFilter().GetIncludeList().Union(CMaterialListMP1(kMT_AIBlock)),
                          GetMaterialFilter().GetExcludeList()));
  }
  mPrevInCineCam = inCineCam;
  for (int i = 0; i < mParticleGens.size(); ++i) {
    mParticleGens[i]->Update(dt, NParticle::TUpdateFlags(1));
  }
  x78c_ = CMath::FastMax(0.f, x78c_ - dt);
  if (IsAlive()) {
    x854_ += dt;
    x858_ += dt;
    if (x6a0_6_) {
      x858_ = 0.f;
      x6a0_6_ = false;
    }
    if (mHitByPlayerProjectile) {
      x854_ = 0.f;
      mHitByPlayerProjectile = false;
    }
    if (!mIsAquaPirate && InFluidId() != kInvalidUniqueId) {
      if (const CScriptWaterMP1* water =
              TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(InFluidId()))) {
        const float top = water->GetTriggerBoundsWR().GetMaxPoint().GetY();
        if (top > GetTranslation().GetY() + 2.f) {
          mPendingDeath = true;
        }
      }
    }
  }
  if (GetBodyCtrl()->GetPercentageFrozen() == 0.f) {
    x86c_ = CMath::FastMax(0.f, x86c_ - dt);
    x860_ = CMath::FastMax(0.f, x860_ - dt);
    x888_ = CMath::FastMax(0.f, x888_ - dt);
    if (mCantSeePlayer) {
      x7d8_ += dt;
    } else {
      x7d8_ = 0.f;
    }
    if (IsAlive()) {
      CheckForProjectiles(mgr);
    }
    if (!mIsAquaPirate &&
        (!IsAlive() ||
         (GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->CanShoot() && x6a0_4_ &&
          GetBodyCtrl()->GetCurrentStateId() != pas::kAS_ProjectileAttack && !mStopped &&
          !GetBodyCtrl()->IsElectrocuting()))) {
      if (mBurstFire.GetBurstType() != -1) {
        x7e4_ -= dt;
        if (x7e4_ < 0.f) {
          int type = mBurstFire.GetBurstType() & ~1;
          if (!PlayerSpot(mgr, 0.f)) {
            ++type;
          }
          mBurstFire.SetBurstType(type);
          mBurstFire.Start(mgr, *this);
          if (IsAlive()) {
            x7e4_ = mAttackTimeVariation * Area()->Random().Float() + mAverageAttackTime;
            const CVector3f& delta = (GetBoundingBox().GetCenterPoint() -
                                      GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f))
                                         .AsNormalized();
            if (CVector3f::Dot(delta, GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2)) <
                0.9f) {
              for (TMP1ObjectIterator< TListeningAiMP1List > it(
                       GameLogicMP1(mgr).GetGameObjectSmallList(kGOL_ListeningAi));
                   const IMP1EntityBaseGOC* object = it.Next();) {
                const CSpacePirateMP1* pirate =
                    TCastToConstPtr< CSpacePirateMP1 >(*object->GetEntityMP1());
                if (pirate != nullptr && pirate->GetEnableAim() &&
                    pirate->GetAreaId() == GetAreaId()) {
                  x7e4_ += 0.2f;
                }
              }
            }
          } else {
            x7e4_ = 22050.f;
          }
        }
        mBurstFire.Update(mgr, dt, *this);
        if (mBurstFire.ShouldFire()) {
          FireProjectile(mgr, dt);
          const float variation = mData.x180_;
          const float delay = mData.x17c_;
          mBurstFire.SetTimeToNextShot(variation * (Area()->Random().Float() - 0.5f) + delay);
        }
      }
    }
  }
  const bool ragDollNull = mRagDoll.get() == nullptr;
  if (ragDollNull || !mRagDoll->IsPrimed()) {
    if (IsAlive() && !GetBodyCtrl()->IsFrozen() && !GetBodyCtrl()->IsElectrocuting() && x6a0_4_ &&
        !IsAquaPirate() && !mPrevInCineCam && mRagDoll.get() == nullptr) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCAdditiveAimCmdMP1());
      const CTransform4f& xf = GetTransform();
      const CVector3f delta = GetTargetPos(mgr) - xf.GetTranslation();
      const CVector3f aim = xf.TransposeRotate(delta);
      BodyCtrl()->CommandMgr().DeliverAdditiveTargetVector(aim);
    } else {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_AdditiveIdle));
    }
    if (x870_.MagSquared() > 0.f) {
      const float mag = x870_.Magnitude();
      const CVector3f direction = (1.f / mag) * x870_;
      float damping = 0.2f;
      if (x87c_.MagSquared() == 0.f) {
        damping *= 3.f;
      }
      const float speed = -(dt * (mag * (damping * mag)) - mag);
      x870_ = speed * direction;
    }
    if (IsAlive() && GetBodyCtrl()->GetCurrentStateId() != pas::kAS_LoopReaction &&
        GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Hurled &&
        GetBodyCtrl()->GetCurrentStateId() != pas::kAS_LieOnGround &&
        GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Getup) {
      ApplyImpulseWR(mgr, GetMass(mgr) * x870_, CAxisAngle::ZeroRotation());
    } else {
      x870_ = CVector3f::skZeroVector;
      x87c_ = CVector3f::skZeroVector;
    }
    CAudioHandle handle = GetTrackedEmitterHandle();
    if (handle.IsValid()) {
      x898_ = CMath::Clamp(1.f, x898_, 1.999f);
      float change = x898_ - mPitchBend;
      change = CMath::Clamp(-dt, change, dt);
      mPitchBend += change;
      handle.SetPitchBend(mPitchBend - 1.f);
    }
    x87c_ = CVector3f::skZeroVector;
    x898_ = 1.f;
    CPatternedMP1::Think(dt, mgr);
    CVector3f movement = x87c_;
    if (movement.IsNormalizable()) {
      movement.Normalize();
    }
    const CVector3f& offset = CMath::FastMin(0.333f * x87c_.Magnitude(), 0.333f) * movement;
    const CVector3f targetUp = (CVector3f::skUpVector + offset).AsNormalized();
    const CVector3f& currentUp = GetTransform().GetColumn(1);
    const float angle = __builtin_fabsf(CVector3f::GetAngleDiff(currentUp, targetUp));
    if (angle > 0.f) {
      const float maxStep = 30.f * ((CMath::skPi * dt) / 180.f);
      const float step = CMath::FastMin(angle, maxStep);
      const CVector3f up = (step * targetUp + (angle - step) * currentUp).AsNormalized();
      CVector3f right = CVector3f::Cross(GetTransform().GetColumn(2), up);
      const CVector3f forward = CVector3f::Cross(up, right).AsNormalized();
      right = CVector3f::Cross(forward, up);
      SetTransform(CTransform4f::FromColumns(-right, up, forward, GetTranslation()));
    }
    if (!GetBodyCtrl()->IsFrozen()) {
      mLookTracking.UpdateLookTracking(mgr, dt);
    }
  } else {
    UpdateAlphaDelta(mgr, dt);
    UpdateShadow();
    UpdateHitDamageTime(dt);
    if (mSoundHandle.IsValid()) {
      if (mSoundHandle.IsPlaying()) {
        mSoundHandle.SetTransform(GetAudioEmitterTransform());
      } else {
        mSoundHandle.SetNull();
      }
    }
  }
  if (!ragDollNull) {
    if (!mRagDoll->IsPrimed()) {
      StopLoopedSounds();
      mRagDoll->Prime(mgr, GetTransform(), *ModelData());
      const CVector3f pos = GetTranslation();
      SetTransform(CTransform4f::skIdentity);
      SetTranslation(pos);
      BodyCtrl()->SetPlaybackRate(0.f);
    } else {
      float waterTop = -FLT_MAX;
      if (InFluidId() != kInvalidUniqueId) {
        if (const CScriptWaterMP1* water =
                TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(InFluidId()))) {
          waterTop = water->GetTriggerBoundsWR().GetMaxPoint().GetY();
        }
      }
      mRagDoll->Update(mgr, dt * GetDeathTimeScale(), waterTop);
      AnimationData()->AdvanceEffects(dt);
    }
    if (mRagDoll->IsOver() && !GetFadeToDeath()) {
      SetFadeToDeath(true);
      mAlphaDelta = -1.f / 3.f;
      SetVelocityWR(mgr, CVector3f::skZeroVector);
      SetConstantForceWR(mgr, CVector3f::skZeroVector);
      x870_ = CVector3f::skZeroVector;
    }
    if (mRagDoll.get() != nullptr) {
      const bool wasPositive = mRagDollTimer > 0.f;
      mRagDollTimer -= dt;
      if (mRagDollTimer < 2.f) {
        if (static_cast< int >(mRagDoll->GetImpactCount()) > 2) {
          mRagDollTimer = CMath::FastMin(0.1f, mRagDollTimer);
        }
        if (wasPositive && mRagDollTimer <= 0.f) {
          mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Explode"));
        }
      }
    }
  }
}

void CFlyingPirateMP1::AddToRenderer(const CFrustumPlanes& frustum,
                                     const CStateManager& mgr) const {
  for (int i = 0; i < mParticleGens.size(); ++i) {
    CElementGen* gen = mParticleGens[i].get();
    if (!frustum.HasPlanes() ||
        (gen->GetRenderBounds().valid() && frustum.BoxInFrustumPlanes(*gen->GetRenderBounds()))) {
      GameLogicMP1(mgr).AddParticleGen(*gen, 0.f);
    }
  }
  CPatternedMP1::AddToRenderer(frustum, mgr);
}

void CFlyingPirateMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  if (mRagDoll.get() != nullptr && mRagDoll->IsPrimed()) {
    mRagDoll->PreRender(GetTranslation(), *ModelData());
  }
  CPatternedMP1::PreRender(mgr, frustum);
}

void CFlyingPirateMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

EWeaponCollisionResponseTypes CFlyingPirateMP1::GetCollisionResponseType(CStateManager& mgr,
                                                                         const CVector3f& pos,
                                                                         const CVector3f& dir,
                                                                         const CWeaponModeMP1& mode,
                                                                         int attributes) const {
  return kWCR_FlyingPirate;
}

bool CFlyingPirateMP1::ShouldStep() const { return false; }

float CFlyingPirateMP1::GetGravityConstant() const {
  return mIsAquaPirate ? skScubaGravityConstant : skGravityConstant;
}

bool CFlyingPirateMP1::IsListening() const { return true; }

CPathFindSearchAdapterMP1* CFlyingPirateMP1::GetSearchPath() { return &mPathFindSearch; }
