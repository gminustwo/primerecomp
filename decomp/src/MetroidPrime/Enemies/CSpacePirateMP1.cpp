#include "MetroidPrime/Enemies/CSpacePirateMP1.hpp"
#include "Reprimed.hpp"

#include "Kyoto/Animation/CSpacePirateGridAim.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/Components/CMaterialVariableDriverMP1GOC.hpp"
#include "MetroidPrime/Components/CSpacePirateMP1GOC.hpp"
#include "MetroidPrime/Enemies/CMetroidMP1.hpp"


#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorModelParticlesMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/EListenNoiseType.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpacePirateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptAiJumpPointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCoverPointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTargetingPointMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CSpacePirateHeadAim.hpp"
#include "Kyoto/Animation/CSysAnimResourcesRef.hpp"
#include "MetroidPrime/CSpacePirateRagdoll.hpp"
#include "MetroidPrime/Enemies/CPirateRagDollMP1.hpp"
#include "MetroidPrime/Enemies/CScriptTeamAiMgrMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "rstl/vector.hpp"

static const rstl::string skParts[] = {
    rstl::string_l("Collar"),  rstl::string_l("Neck_1"),  rstl::string_l("R_shoulder"),
    rstl::string_l("R_elbow"), rstl::string_l("R_wrist"), rstl::string_l("L_shoulder"),
    rstl::string_l("L_elbow"), rstl::string_l("L_wrist"), rstl::string_l("R_hip"),
    rstl::string_l("R_knee"),  rstl::string_l("R_ankle"), rstl::string_l("L_hip"),
    rstl::string_l("L_knee"),  rstl::string_l("L_ankle")};
static const float skRadii[] = {0.45f, 0.52f, 0.35f, 0.1f,  0.15f, 0.35f, 0.1f,
                                0.15f, 0.15f, 0.15f, 0.15f, 0.15f, 0.15f, 0.15f};

const SBurst CSpacePirateMP1::skBurstsQuick[] = {
    {20, {3, 4, 5, -1, 0, 0, 0, 0}, 0.1f, 0.05f}, {20, {2, 3, 4, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {20, {6, 5, 4, -1, 0, 0, 0, 0}, 0.1f, 0.05f}, {20, {1, 2, 3, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {20, {7, 6, 5, -1, 0, 0, 0, 0}, 0.1f, 0.05f}, {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsStandard[] = {
    {15, {5, 3, 2, 1, -1, 0, 0, 0}, 0.1f, 0.05f}, {20, {1, 2, 3, 4, -1, 0, 0, 0}, 0.1f, 0.05f},
    {20, {7, 6, 5, 4, -1, 0, 0, 0}, 0.1f, 0.05f}, {15, {3, 4, 5, 6, -1, 0, 0, 0}, 0.1f, 0.05f},
    {15, {6, 5, 4, 3, -1, 0, 0, 0}, 0.1f, 0.05f}, {15, {2, 3, 4, 5, -1, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsFrenzied[] = {
    {40, {1, 2, 3, 4, 5, 6, -1, 0}, 0.1f, 0.05f}, {40, {7, 6, 5, 4, 3, 2, -1, 0}, 0.1f, 0.05f},
    {10, {2, 3, 4, 5, 4, 3, -1, 0}, 0.1f, 0.05f}, {10, {6, 5, 4, 3, 4, 5, -1, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsJumping[] = {
    {20, {16, 4, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {40, {5, 7, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {40, {1, 10, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsInjured[] = {
    {15, {16, 1, 3, -1, 0, 0, 0, 0}, 0.1f, 0.05f}, {20, {3, 4, 6, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {25, {7, 5, 4, -1, 0, 0, 0, 0}, 0.1f, 0.05f},  {25, {2, 6, 4, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {15, {7, 5, 3, -1, 0, 0, 0, 0}, 0.1f, 0.05f},  {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsSeated[] = {
    {35, {7, 13, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {35, {9, 1, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {30, {16, 12, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsQuickOOV[] = {
    {10, {16, 15, 13, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {20, {13, 12, 10, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {30, {9, 11, 12, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {30, {14, 10, 12, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {10, {9, 11, 13, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsStandardOOV[] = {
    {26, {16, 8, 11, 14, -1, 0, 0, 0}, 0.1f, 0.05f},
    {26, {16, 13, 11, 12, -1, 0, 0, 0}, 0.1f, 0.05f},
    {16, {9, 11, 13, 10, -1, 0, 0, 0}, 0.1f, 0.05f},
    {16, {14, 13, 12, 11, -1, 0, 0, 0}, 0.1f, 0.05f},
    {8, {10, 11, 12, 13, -1, 0, 0, 0}, 0.1f, 0.05f},
    {8, {6, 8, 11, 13, -1, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsFrenziedOOV[] = {
    {40, {1, 16, 14, 12, 10, 11, -1, 0}, 0.1f, 0.05f},
    {40, {9, 11, 12, 13, 11, 7, -1, 0}, 0.1f, 0.05f},
    {10, {8, 10, 11, 12, 13, 12, -1, 0}, 0.1f, 0.05f},
    {10, {15, 13, 12, 10, 12, 9, -1, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsJumpingOOV[] = {
    {40, {7, 13, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {40, {9, 1, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {20, {16, 12, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsInjuredOOV[] = {
    {30, {9, 11, 13, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {10, {13, 12, 10, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {15, {9, 11, 12, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {15, {14, 10, 12, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {30, {16, 15, 13, -1, 0, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CSpacePirateMP1::skBurstsSeatedOOV[] = {
    {35, {7, 13, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {35, {9, 1, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {30, {16, 12, -1, 0, 0, 0, 0, 0}, 0.1f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst* CSpacePirateMP1::skBursts[] = {skBurstsQuick,
                                             skBurstsStandard,
                                             skBurstsFrenzied,
                                             skBurstsJumping,
                                             skBurstsInjured,
                                             skBurstsSeated,
                                             skBurstsQuickOOV,
                                             skBurstsStandardOOV,
                                             skBurstsFrenziedOOV,
                                             skBurstsJumpingOOV,
                                             skBurstsInjuredOOV,
                                             skBurstsSeatedOOV,
                                             nullptr};

rstl::list< TUniqueId > CSpacePirateMP1::mChargePlayerList;

const rstl::string CSpacePirateMP1::skOneEyeName = rstl::string_l("OneEye");
const rstl::string CSpacePirateMP1::skTwoEyesName = rstl::string_l("TwoEyes");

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

static void EraseId(rstl::list< TUniqueId >& ids, const TUniqueId& id) {
  for (rstl::list< TUniqueId >::iterator it = ids.begin(); it != ids.end();) {
    if (*it == id) {
      it = ids.erase(it);
    } else {
      ++it;
    }
  }
}

CPirateDataMP1::CPirateDataMP1(const SLdrSpacePirateMP1& properties, const CObjectId& assets)
: mAggressionCheck(properties.mAggressionCheck)
, mCoverCheck(properties.mCoverCheck)
, mSearchRadius(properties.mSearchRadius)
, mFallBackCheck(properties.mFallBackCheck)
, mFallBackRadius(properties.mFallBackRadius)
, mHearingRadius(properties.mHearingRadius)
, mFlags(properties.mFlags)
, x1c_(properties.x434_)
, mProjectile(properties.mProjectile, assets,
              NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage))
, mSound_Projectile(properties.mSoundProjectile)
, mBladeDamage(NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mBladeDamage))
, mKneelAttackChance(properties.mKneelAttackChance)
, mKneelAttackShot(properties.mKneelAttackShot, assets,
                   NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(
                       properties.mKneelAttackDamage))
, mDodgeCheck(properties.mDodgeCheck)
, mSound_Impact(properties.mSoundImpact)
, mAverageNextShotTime(properties.mAverageNextShotTime)
, mNextShotTimeVariation(properties.mNextShotTimeVariation)
, mSound_Alert(properties.mSoundAlert)
, mGunTrackDelay(properties.mGunTrackDelay)
, mFirstBurstCount(properties.mFirstBurstCount)
, mCloakOpacity(properties.mCloakOpacity)
, mMaxCloakOpacity(properties.mMaxCloakOpacity)
, mDodgeDelayTimeMin(properties.mDodgeDelayTimeMin)
, mDodgeDelayTimeMax(properties.mDodgeDelayTimeMax)
, mSound_Hurled(properties.mSoundHurled)
, mSound_Death(properties.mSoundDeath)
, x15c_(properties.x42c_)
, mAvoidDistance(properties.mAvoidDistance) {
  mProjectile.Token().Lock();
}

CSpacePirateMP1::CSpacePirateMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                 const CModelDataMP1& mData, const CActorParametersMP1& aParams,
                                 const CPatternedInfoMP1& pInfo, const SLdrSpacePirateMP1& p6)
: CPatternedMP1(kPA_SpacePirate, kFT_Zero, info, xf, mData, pInfo, kMT_Ground, kCT_One,
                CBodyStateInfoMP1::kBT_BiPedal, aParams, CKnockBackMgrMP1::kCS_Medium)
, mPirateData(p6, GetOwnerGOC()->EntityGOC()->GetAreaAssetId())
, mPendingAmbush(mPirateData.mFlags & 0x1)
, mCeilingAmbush(mPirateData.mFlags & 0x2)
, mNonAggressive(mPirateData.mFlags & 0x4)
, mMelee(mPirateData.mFlags & 0x8)
, mNoShuffleCloseCheck(mPirateData.mFlags & 0x10)
, mOnlyAttackInRange(mPirateData.mFlags & 0x20)
, x634_6_(mPirateData.mFlags & 0x40)
, mNoKnockbackImpulseReset(mPirateData.mFlags & 0x80)
, mNoMeleeAttack(mPirateData.mFlags & 0x200)
, mBreakAttack(mPirateData.mFlags & 0x400)
, mSeated(mPirateData.mFlags & 0x1000)
, mShadowPirate(mPirateData.mFlags & 0x2000)
, mAlertBeforeCloak(mPirateData.mFlags & 0x4000)
, mNoBreakDodge(mPirateData.mFlags & 0x8000)
, mFloatingCorpse(mPirateData.mFlags & 0x10000)
, mRagdollNoAiCollision(mPirateData.mFlags & 0x20000)
, mTrooper(mPirateData.mFlags & 0x40000)
, mHearNoise(false)
, mEnableMeleeAttack(false)
, x636_3_(false)
, x636_4_(false)
, mEnableRetreat(false)
, mShuffleClose(false)
, mInAttackState(false)
, mEnablePatrol(false)
, mEnableAim(false)
, mHearPlayerFire(false)
, mInProjectilePath(false)
, mNoPlayerLos(false)
, mInWallHang(false)
, mJumpVelSet(false)
, mPrevInCineCam(false)
, mPendingFrenzyChance(false)
, mAppliedBladeDamage(false)
, mAlwaysAggressive(false)
, mCoverCheck(false)
, mEnableDodge(false)
, mNoPlayerDodge(false)
, mAllEnergyDrained(false)
, mMayStartAttack(false)
, x639_0_(false)
, mUseJumpBackJump(false)
, mStarted(false)
, mInRange(false)
, mSatUp(false)
, mEnableBreakDodge(false)
, mCloseMelee(false)
, mSentAttackMsg(false)
, mNormalDodge(false)
, mHoldAim(false)
, mFrenzyFrames(0)
, mCoverPoint(kInvalidUniqueId)
, mPreviousCoverPoint(kInvalidUniqueId)
, mSteeringSpeed(1.f)
, mTargetDelta(CVector3f::skForwardVector)
, mCoverPointRearDir(CVector3f::skZeroVector)
, mPathFindSearch(nullptr, 1, pInfo.GetPathfindingIndex(), 1.f, 1.f)
, mUnkTimer(0.f)
, mSteeringDelayTimer(0.f)
, xa98_(0)
, mInitialHP(pInfo.GetHealthInfo().GetHP())
, mCoverRange(0.f)
, mHeadSeg(CSegId())
, xaa8_(0)
, mTaunt(pas::kTT_Invalid)
, mAimTracking()
, mCoverDir(pas::kCD_Invalid)
, mIntoJumpDist(1.f)
, mEyeHeight(2.f)
, mTimeNoPlayerLos(0.f)
, mCantSeePlayerCycleCounter(0)
, mAttachedActor(kInvalidUniqueId)
, mGunSeg(CSegId())
, mElbowSeg(CSegId())
, mWristSeg(CSegId())
, mSwooshSeg(CSegId())
, mAttackRemTime(1.f)
, mTargetId(kInvalidUniqueId)
, mBurstFire(skBursts, mPirateData.mFirstBurstCount)
, mJumpHeight(3.f)
, mPatrolDestPos(CVector3f::skZeroVector)
, mSkidDir(pas::kSD_Invalid)
, mStrafeDelayTimer(0.f)
, mMeleeSeverity(pas::kS_Invalid)
, mJumpPoint(kInvalidUniqueId)
, mDodgeDir(pas::kSD_Invalid)
, mDodgeDist(3.f)
, mBreakDodgeDist(3.f)
, mTimeSinceHitByPlayer(3.4028235e+38f)
, mLowHealthFrenzyTimer(3.4028235e+38f)
, mRagdollDelayTimer(0.f)
, mRagDoll(nullptr)
, mCloakDelayTimer(0.f)
, mElectricParticleTimer(0.f)
, mShadowPirateAlpha(0.5f)
, mMinCloakAlpha(mPirateData.mCloakOpacity)
, mMaxCloakAlpha(mPirateData.mMaxCloakOpacity)
, mDodgeDelayTimer(mPirateData.mDodgeDelayTimeMin)
, mAimDelayTimer(mPirateData.mGunTrackDelay)
, mGridAim()
, mTeamAiMgrId(kInvalidUniqueId)
, mHeldPosition(CVector2f(0.f, 0.f))
, mHoldPositionTime(0.f)
, mLeashTimer(0.f)
, xc24_(0xfe)
, mAudioEmitterId(kInvalidUniqueId)
, xc2c_(true)
, xc2d_(p6.x435_)
, mSavedMaterialFilter(CMaterialListMP1(0xffffffff), CMaterialListMP1(), CMaterialFilterMP1::kFT_Always)
, mSoundHandle() {
  CAnimDataMP1* animData = AnimationData();
  mHeadSeg = animData->GetLocatorSegId(rstl::string_l("Head_1"));
  mGunSeg = animData->GetLocatorSegId(rstl::string_l("R_gun_LCTR"));
  mElbowSeg = animData->GetLocatorSegId(rstl::string_l("R_elbow"));
  mWristSeg = animData->GetLocatorSegId(rstl::string_l("R_wrist"));
  mSwooshSeg = animData->GetLocatorSegId(rstl::string_l("Swoosh_LCTR"));

  if (mAimTracking.Init(*animData, CSpacePirateHeadAim::skStaticName)) {
    animData->SetDelaysEffects(true);
  }
  if (!mOnlyAttackInRange) {
    const CPASAnimParmData jump(pas::kAS_Jump, CPASAnimParm::FromEnum(0),
                                CPASAnimParm::FromEnum(0));
    const CVector3f& scale = CVector3f(GetModelData()->GetScale());
    mIntoJumpDist = scale.GetX() * GetAnimationDistance(jump);
    const CPASAnimParmData dodge(pas::kAS_Step, CPASAnimParm::FromEnum(3),
                                 CPASAnimParm::FromEnum(1));
    mDodgeDist = GetModelData()->GetScale().GetX() * GetAnimationDistance(dodge);
    const CPASAnimParmData breakDodge(pas::kAS_Step, CPASAnimParm::FromEnum(3),
                                      CPASAnimParm::FromEnum(2));
    mBreakDodgeDist = GetModelData()->GetScale().GetX() * GetAnimationDistance(breakDodge);
  } else if (mSeated) {
    BodyCtrl()->BodyStateInfo().SetLocoAnimChangeAtEndOfAnimOnly(true);
  }

  const CAABox& baseAABB = GetBaseBoundingBox();
  mEyeHeight = (baseAABB.GetMaxPoint().GetY() - baseAABB.GetMinPoint().GetY()) * 0.6f;

  KnockBackCtrl().ClampKnockBackDistance(CKnockBackMgrMP1::kAR_Hurled, 3.f, 3.4028235e+38f);
  KnockBackCtrl().SetLocomotionDuringElectrocution(true);

  if (mOnlyAttackInRange) {
    KnockBackCtrl().SetCreatureSize(CKnockBackMgrMP1::kCS_Small);
  } else if (mTrooper &&
             static_cast< const CSpacePirateMP1* >(this)->GetDamageVulnerability()->WeaponHurts(
                 CWeaponModeMP1(kWT_Plasma), CDamageVulnerabilityMP1::kRD_No)) {
    KnockBackCtrl().SetCreatureSize(CKnockBackMgrMP1::kCS_Large);
  }

  if (!GetBodyCtrl()->HasBodyState(pas::kAS_AdditiveAim)) {
    mMelee = true;
  }

  if (mFloatingCorpse) {
    SetDrawShadow(false);
  }
}

CSpacePirateMP1::~CSpacePirateMP1() {}

void* CSpacePirateMP1::TypesMatch(int type) const {
  if (type == kTI_CSpacePirateMP1) {
    return const_cast< CSpacePirateMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CSpacePirateMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                      CStateManager& mgr) {
  if (mInWallHang || mCeilingAmbush) {
    switch (msg) {
    case kSM_Falling:
      if ((mInWallHang && GetBodyCtrl()->GetCurrentStateId() == pas::kAS_WallHang &&
           !GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->ApplyGravity()) ||
          (mCeilingAmbush && (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Locomotion ||
                              (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Jump &&
                               !GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->IsInAir(*GetBodyCtrl()))))) {
        Stop(mgr);
        SetConstantForceWR(mgr, CVector3f::skZeroVector);
        return;
      }
      break;
    case kSM_OnFloor:
      mTimeSinceHitByPlayer = 3.4028235e+38f;
      break;
    default:
      break;
    }
  }
  switch (msg) {
  case kSM_Alert:
  case kSM_Activate:
    if (GetActive()) {
      if (mOnlyAttackInRange) {
        mMayStartAttack = true;
      } else {
        mHitByPlayerProjectile = true;
      }
      SquadAdd(mgr);
    } else if (mCeilingAmbush) {
      RemoveMaterial(kMT_GroundCollider, mgr);
      mOnGround = false;
    }
    break;
  default:
    break;
  }
  CPatternedMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_InitializedInArea: {
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (IsMP1Connection(mgr, *it, kSS_Retreat, kSM_Next, true)) {
        TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
        if (CScriptCoverPointMP1* cp =
                TCastToPtr< CScriptCoverPointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
          cp->Reserve(GetUniqueId());
        }
      } else if (IsMP1Connection(mgr, *it, kSS_Patrol, kSM_Follow, true)) {
        mEnablePatrol = true;
      }
    }
    if (!xc2d_) {
      SetupCollisionManager(mgr);
    }
    mSavedMaterialFilter = GetMaterialFilter();
    if (mCeilingAmbush) {
      if (CPhysicsObject* object = PhysicsObject(mgr)) {
        object->State().SetCollisionFilter(
            rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(4)));
      }
    }
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
    mPathFindSearch.SetArea(area->GetPathArea());
    TrySetupModernPathFindSearch(mgr);
    if (mFloatingCorpse) {
      mRagdollDelayTimer = 0.01f;
      RemoveMaterial(kMT_Character, kMT_Solid, kMT_Target, kMT_Orbit, mgr);
      mAlive = false;
      HealthInfo(mgr)->SetHP(-1.f);
    } else {
      SetEyeState(mgr, true);
    }
    break;
  }
  case kSM_Decrement:
    if (mRagDoll.get()) {
      mRagDoll->SetNoOverTimer(false);
      mRagDoll->SetContinueSmallMovements(false);
    }
    break;
  case kSM_Registered: {
    if (!GetBodyCtrl()->GetIsActive()) {
      BodyCtrl()->Activate(mgr);
    }
    if (mCeilingAmbush) {
      mPendingAmbush = true;
      if (mShadowPirate) {
        mColor.SetAlpha(mPirateData.mCloakOpacity);
        mAlphaDelta = -1.f;
      }
    }
    xaa8_ = Area()->Random().Next() % 6;
    CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    CMaterialListMP1 passthrough(kMT_AIPassthrough);
    include.Remove(passthrough);
    exclude.Add(passthrough);
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
    mAudioEmitterId = mgr.ObjectManager().AllocateUniqueId();
    CAudioManager::RegisterLeafEmitter(NAudioManager::kEC_Unknown1, mAudioEmitterId.GetRaw(),
                                       GetOwnerGOC()->EntityGOC()->GetAreaAssetId(),
                                       GetCharacter()->GetTransform(mGunSeg.GetId()).AsOrthonormalized(), 0.5f);
    break;
  }
  case kSM_SetToZero:
    if (GetActive()) {
      mEnableRetreat = true;
    }
    break;
  case kSM_Falling:
    if (!GetBodyCtrl()->IsFrozen()) {
      float momentum = GetGravityConstant() * GetMass(mgr);
      if (mCeilingAmbush) {
        momentum *= 3.f;
      }
      SetConstantForceWR(mgr, CVector3f(-0.f, -momentum, 0.f));
    }
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Step) {
      SetVelocityWR(mgr, CVector3f(-0.f, GetVelocityWR(mgr).GetY(), 0.f));
    }
    mBurstFire.SetBurstType(3);
    break;
  case kSM_Jumped:
    CPatternedMP1::AcceptScriptMsg(kSM_Falling, sender, mgr);
    SetConstantForceWR(mgr, CVector3f(-0.f, -GetGravityConstant() * GetMass(mgr), 0.f));
    SetVelocityForJump(mgr);
    break;
  case kSM_OnFloor:
    if (!mOnlyAttackInRange) {
      mBurstFire.SetBurstType(1);
    } else {
      mBurstFire.SetBurstType(4);
    }
    mJumpVelSet = false;
    if (mShadowPirate && GetVelocityWR(mgr).GetY() < -1.f) {
      mAlphaDelta = 1.f;
      mCloakDelayTimer += -0.05f * GetVelocityWR(mgr).GetY();
      mCloakDelayTimer = CMath::Clamp(0.f, mCloakDelayTimer, 1.f);
      mMaxCloakAlpha = 0.5f;
      if (mAlive) {
        GameLogicMP1(mgr).GetActorModelParticles()->StartElectric(*this);
        mElectricParticleTimer = 1.f + mCloakDelayTimer;
      }
    }
    break;
  case kSM_Action:
    if (CScriptTargetingPointMP1* point =
            TCastToPtr< CScriptTargetingPointMP1 >(GameLogicMP1(mgr).ObjectById(sender))) {
      if (point->GetActive()) {
        mAimTracking.SetTarget(sender);
        mTargetId = sender;
        mHitByPlayerProjectile = true;
      } else {
        mAimTracking.SetTarget(GameLogicMP1(mgr).GetPlayer()->GetUniqueId());
        mTargetId = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
      }
      mAttackRemTime = 0.f;
    }
    break;
  case kSM_Deleted:
    CAudioManager::UnregisterLeafEmitter(mAudioEmitterId.GetRaw(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
    mgr.ObjectManager().DeallocateUniqueId(mAudioEmitterId);
    if (mSoundHandle.IsValid()) {
      mSoundHandle.Stop();
      mSoundHandle.SetNull();
    }
    // fall through
  case kSM_Deactivate:
    SquadRemove(mgr);
    EraseId(mChargePlayerList, GetUniqueId());
    break;
  case kSM_Start:
    mStarted = false;
    break;
  case kSM_Stop:
    mStarted = true;
    break;
  default:
    break;
  }
}

void CSpacePirateMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  CPatternedMP1::Touch(actor, mgr);
  if (mRagDoll.get() && mRagDoll->IsPrimed()) {
    if (const CScriptTriggerMP1* trigger = TCastToConstPtr< CScriptTriggerMP1 >(actor)) {
      if (trigger->GetActive() && (trigger->GetTriggerFlags() & CScriptTriggerMP1::kTFL_DetectAI) &&
          trigger->GetForceMagnitude() > 0.f) {
        CVector3f& impulse = mRagDoll->TorsoImpulse();
        impulse += trigger->GetForceField();
      }
    }
  }
}

bool CSpacePirateMP1::Listen(const CVector3f& pos, EListenNoiseType type) {
  bool heard = false;
  if (IsAlive()) {
    CVector3f delta = pos - GetTranslation();
    if (delta.MagSquared() < mPirateData.mHearingRadius * mPirateData.mHearingRadius &&
        (mDetectionHeightRange == 0.f ||
         delta.GetY() * delta.GetY() < mDetectionHeightRange * mDetectionHeightRange)) {
      heard = true;
      mHearNoise = true;
    }
    if (type == kLNT_PlayerFire) {
      mHearPlayerFire = true;
    }
  }
  const bool result = heard;
  return result;
}

void CSpacePirateMP1::SetEyeState(CStateManager& mgr, const bool active) {
  if (!mTrooper) {
    CAnimDataMP1* animData = AnimationData();
    if (!mOnlyAttackInRange || mSeated) {
      if (!mShadowPirate) {
        animData->SetEffectState(skTwoEyesName, active, mgr);
      }
    } else {
      animData->SetEffectState(skOneEyeName, active, mgr);
    }
  }
}

void CSpacePirateMP1::SetVelocityForJump(CStateManager& mgr) {
  if (!mJumpVelSet) {
    const CVector3f position = GetTranslation();
    const CVector3f delta = mPatrolDestPos - position;
    const float gravity = GetGravityConstant();
    const float jumpY = mJumpHeight + CMath::FastMax(mPatrolDestPos.GetY(), position.GetY());
    const float speedY = CMath::SqrtF(2.f * gravity * (jumpY - position.GetY()));
    float riseTime = speedY / gravity;
    riseTime += CMath::SqrtF(2.f * (jumpY - mPatrolDestPos.GetY()) / gravity);
    const float invTime = 1.f / riseTime;
    SetVelocityWR(mgr, CVector3f(invTime * delta.GetX(), speedY, invTime * delta.GetZ()));
    mJumpVelSet = true;
  }
}

void CSpacePirateMP1::SetAttackTarget(TUniqueId id) {
  mTargetId = id;
  mBurstFire.SetBurstType(1);
  mAttackRemTime = 0.f;
}

void CSpacePirateMP1::DetachActorFromPirate() { mAttachedActor = kInvalidUniqueId; }

bool CSpacePirateMP1::AttachActorToPirate(TUniqueId id) {
  if (mAttachedActor == kInvalidUniqueId) {
    mAttachedActor = id;
    return true;
  }
  return false;
}

CVector3f CSpacePirateMP1::UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                                     const CVector3f& aimPos) {
  return GetTranslation();
}

void CSpacePirateMP1::SquadAdd(CStateManager& mgr) {
  if (mTeamAiMgrId == kInvalidUniqueId) {
    mTeamAiMgrId = CScriptTeamAiMgrMP1::GetAssociatedTeamId(*this, mgr);
  }
  if (mTeamAiMgrId != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* teamMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiMgrId))) {
      teamMgr->JoinTeam(
          *this, mMelee ? CTeamAiRoleMP1::kTAR_Melee : CTeamAiRoleMP1::kTAR_Projectile,
          CTeamAiRoleMP1::kTAR_Unknown, CTeamAiRoleMP1::kTAR_Invalid);
    }
  }
}

void CSpacePirateMP1::SquadRemove(CStateManager& mgr) {
  if (mTeamAiMgrId != kInvalidUniqueId) {
    if (CScriptTeamAiMgrMP1* teamMgr =
            TCastToPtr< CScriptTeamAiMgrMP1 >(GameLogicMP1(mgr).ObjectById(mTeamAiMgrId))) {
      if (teamMgr->IsPartOfTeam(GetUniqueId())) {
        teamMgr->QuitTeam(GetUniqueId());
        mTeamAiMgrId = kInvalidUniqueId;
      }
    }
  }
}

void CSpacePirateMP1::SquadEndAttack(CStateManager& mgr) {
  CScriptTeamAiMgrMP1::EndAttack(mMelee ? CScriptTeamAiMgrMP1::kAT_Melee : CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgrId, GetUniqueId(),
                              true);
}

void CSpacePirateMP1::CheckForProjectiles(CStateManager& mgr) {
  if (mHearPlayerFire) {
    CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    CVector3f extent(5.f, 5.f, 5.f);
    CAABox bounds(aimPos - extent, aimPos + extent);
    mInProjectilePath = false;
    TEntityList nearList;
    GameLogicMP1(mgr).BuildNearList(
        nearList, bounds, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Projectile)),
        nullptr);
    for (int i = 0; i < nearList.size(); ++i) {
      const CGameProjectileMP1* const projectile =
          TCastToConstPtr< CGameProjectileMP1 >(GameLogicMP1(mgr).GetObjectById(nearList[i]));
      if (projectile) {
        CVector3f delta = GetBoundingBox().GetCenterPoint() - projectile->GetTranslation();
        if (delta.IsNormalizable()) {
          if (CVector3f::Dot(GetTransform().GetColumn(2), delta) < 0.f) {
            delta.Normalize();
            CVector3f projDelta = projectile->GetVelocity();
            if (projDelta.IsNormalizable()) {
              projDelta.Normalize();
              if (CVector3f::Dot(projDelta, delta) > 0.939f) {
                mInProjectilePath = true;
              }
            }
          }
        } else {
          mInProjectilePath = true;
        }
        if (mInProjectilePath) {
          break;
        }
      }
    }
    mHearPlayerFire = false;
  }
}

bool CSpacePirateMP1::LineOfSightTest(CStateManager& mgr, const CVector3f& eyePos,
                                      const CVector3f& targetPos,
                                      const CMaterialListMP1& excludeList) {
  CMaterialFilterMP1 filter =
      CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), excludeList);
  return GameLogicMP1(mgr).LineOfSightTest(eyePos, targetPos, filter, this);
}

void CSpacePirateMP1::TryCover(CStateManager& mgr, int arg) {
  CBodyStateCmdMgrMP1& cmdMgr = BodyCtrl()->CommandMgr();
  if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mDestObj)) {
    cmdMgr.DeliverCmd(CBCCoverCmdMP1(static_cast< pas::ECoverDirection >(arg), cp->GetTranslation(),
                                     -cp->GetTransform().GetColumn(2)));
  }
}

void CSpacePirateMP1::TryWallHang(CStateManager&, int) {
  CBodyStateCmdMgrMP1& cmdMgr = BodyCtrl()->CommandMgr();
  cmdMgr.DeliverCmd(CBCWallHangCmdMP1(mDestObj));
}

void CSpacePirateMP1::UpdateCantSeePlayer(CStateManager& mgr) {
  if (++mCantSeePlayerCycleCounter % 7 == 0) {
    CVector3f eyePos = GetTranslation() + CVector3f(-0.f, mEyeHeight, 0.f);
    CVector3f aimPos = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
    if (GetCoverPoint(mgr, mCoverPoint)) {
      switch (mCoverDir) {
      case pas::kCD_Left:
        eyePos += 2.f * GetTransform().GetColumn(0) /*-R*/;
        break;
      case pas::kCD_Right:
        eyePos -= 2.f * GetTransform().GetColumn(0) /*-R*/;
        break;
      default:
        break;
      }
    } else {
      CVector3f toPlayer = (aimPos - eyePos).AsNormalized();
      eyePos += 1.1f * CVector3f::Cross(toPlayer, CVector3f::skUpVector);
    }
    mNoPlayerLos =
        !LineOfSightTest(mgr, eyePos, GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f),
                         CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough));
  }
}

static inline const CVector3f& GetEnd(const rstl::reserved_vector< CVector3f, 16 >& path) {
  return path[path.size() - 1];
}

static CVector3f Random2f(CActorMP1& self, float min, float max) {
  CVector3f result(-(self.Area()->Random().Float() - 0.5f), 0.f, self.Area()->Random().Float() - 0.5f);
  if (__builtin_fabsf(result.GetX()) < 0.001f) {
    result.SetX(0.001f);
  }
  result.Normalize();
  result *= (max - min) * self.Area()->Random().Float() + min;
  return result;
}

void CSpacePirateMP1::UpdatePlayerHasntMoved(CStateManager& mgr, float dt) {
  const CVector3f& player = GameLogicMP1(mgr).GetPlayer()->GetTranslation();
  const CVector2f pos(player.GetX(), player.GetY());
  if (CVector2f(pos.GetX() - mHeldPosition.GetX(), pos.GetY() - mHeldPosition.GetY()).MagSquared() < 3.f) {
    mHoldPositionTime += dt;
  } else {
    mHeldPosition = pos;
    mHoldPositionTime = 0.f;
  }
}

void CSpacePirateMP1::AvoidActors(CStateManager& mgr) {
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_ListeningAi));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (const CPatternedMP1* ai = TCastToConstPtr< CPatternedMP1 >(*object->EntityMP1())) {
      if (ai != this && ai->GetAreaId() == GetAreaId()) {
        float avoidDistance = mPirateData.mAvoidDistance;
        CVector3f separation =
            mSteeringBehaviors.Separation(*this, ai->GetTranslation(), avoidDistance);
        if (separation.IsNonZero()) {
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(separation, CVector3f::skZeroVector, 1.f));
          if (!mSteeringDelayTimer) {
            if (CSpacePirateMP1* pirate =
                    TCastToPtr< CSpacePirateMP1 >(const_cast< CPatternedMP1* >(ai))) {
              if (!pirate->mSteeringDelayTimer) {
                CVector3f delta = pirate->GetTranslation() - GetTranslation();
                if (CVector3f::Dot(GetTransform().GetColumn(2), delta) > 0.f &&
                    CVector3f::Dot(pirate->GetVelocityWR(mgr),
                                   pirate->GetTransform().GetColumn(2)) > 0.f) {
                  mSteeringDelayTimer = 1.f;
                }
              }
            }
          }
        }
      }
    }
  }
}

bool CSpacePirateMP1::MovementTest(CStateManager& mgr, const CVector3f& dir, float dist) {
  CVector3f center = GetBoundingBox().GetCenterPoint();
  bool clear = true;
  if (!LineOfSightTest(mgr, center, center + dist * dir, CMaterialListMP1()) ||
      LineOfSightTest(mgr, center + (0.5f * dist) * dir,
                      center + (0.5f * dist) * dir + CVector3f::skDownVector * 5.f,
                      CMaterialListMP1()) ||
      LineOfSightTest(mgr, center + dist * dir, center + dist * dir + CVector3f::skDownVector * 5.f,
                      CMaterialListMP1())) {
    clear = false;
  }
  const bool result = clear;
  return result;
}

pas::EStepDirection CSpacePirateMP1::GetDodgeDirection(CStateManager& mgr, float dist) {
  float distSq = dist * dist;
  pas::EStepDirection result = pas::kSD_Invalid;
  bool right = true;
  bool left = true;
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_ListeningAi));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (CSpacePirateMP1* pirate =
            TCastToPtr< CSpacePirateMP1 >(*object->EntityMP1())) {
      if (pirate != this && pirate->GetAreaId() == GetAreaId()) {
        CVector3f delta = pirate->GetTranslation() - GetTranslation();
        float deltaSq = delta.MagSquared();
        if (deltaSq < distSq) {
          float dot = CVector3f::Dot(delta, -GetTransform().GetColumn(0));
          if (dot > 0.866f * deltaSq || (dot > 0.f && deltaSq < 3.f)) {
            right = false;
          } else if (dot < -deltaSq * 0.866f || (dot < 0.f && deltaSq < 3.f)) {
            left = false;
          }
        }
      }
    }
  }
  if (right) {
    right = MovementTest(mgr, -GetTransform().GetColumn(0), dist);
  }
  if (left) {
    left = MovementTest(mgr, GetTransform().GetColumn(0), dist);
  }
  if (left && right) {
    if ((Area()->Random().Next() & 0x4000) != 0) {
      left = false;
    } else {
      right = false;
    }
  }
  if (left) {
    result = pas::kSD_Left;
  } else if (right) {
    result = pas::kSD_Right;
  }
  return result;
}

void CSpacePirateMP1::CheckBlade(CStateManager& mgr) {
  if (!mAppliedBladeDamage && mSwooshSeg != CSegId()) {
    if (CPhysicsActorMP1* actor =
            TCastToPtr< CPhysicsActorMP1 >(GameLogicMP1(mgr).ObjectById(mTargetId))) {
      CTransform4f swoosh = GetCharacter()->GetTransform(mSwooshSeg.GetId()).AsOrthonormalized();
      const float half = GetModelData()->GetScale().GetX() * 0.5f;
      const CVector3f extent(half, half, half);
      CAABox bounds(swoosh.GetTranslation() - extent, swoosh.GetTranslation() + extent);
      if (bounds.DoBoundsOverlap(actor->GetBoundingBox())) {
        GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), actor->GetUniqueId(), GetUniqueId(),
                                      mPirateData.mBladeDamage,
                                      NStateManagerLogicDefaults::default_damage_filter(),
                                      NStateManagerLogicDefaults::default_knockback_dir(),
                                      rstl::optional_object< CVector3f >(), true);
        mAppliedBladeDamage = true;
      }
    }
  }
}

CVector3f CSpacePirateMP1::GetTargetPos(CStateManager& mgr,
                                        CSpacePirateMP1::EPlayerTargetingOption p2) {
  if (mTargetId != GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mTargetId))) {
      if (actor->GetActive()) {
        return actor->GetTranslation();
      }
    }
    mAimTracking.SetTarget(GameLogicMP1(mgr).GetPlayer()->GetUniqueId());
    mTargetId = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
  }
  if (p2 == kPTO_Predicted) {
    return GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f);
  }
  return GameLogicMP1(mgr).GetPlayer()->GetTranslation();
}

void CSpacePirateMP1::IgnoreDockCollision(CStateManager& mgr) {
  RemoveMaterial(kMT_AIBlock, mgr);
  CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
  include.Remove(kMT_AIBlock);
  SetMaterialFilter(
      mgr, CMaterialFilterMP1::MakeIncludeExclude(include, GetMaterialFilter().GetExcludeList()));
}

void CSpacePirateMP1::ObserveDockCollision(CStateManager& mgr) {
  AddMaterial(kMT_AIBlock, mgr);
  SetMaterialFilter(mgr,
                    CMaterialFilterMP1::MakeIncludeExclude(
                        GetMaterialFilter().GetIncludeList().Union(CMaterialListMP1(kMT_AIBlock)),
                        GetMaterialFilter().GetExcludeList()));
}

void CSpacePirateMP1::KnockBack(const CVector3f& dir, CStateManager& mgr,
                                const CDamageInfoMP1& info, float magnitude, bool direct,
                                bool inDeferred) {
  if (!mCeilingAmbush || !mAlive || inDeferred) {
    KnockBackCtrl().EnableKnockBackPhysics(!mNoKnockbackImpulseReset);
    KnockBackCtrl().EnableAnimReaction(CKnockBackMgrMP1::kAR_KnockBack, IsOnGround());
    bool enableFreeze = true;
    if ((mTrooper || mShadowPirate) && !info.GetWeaponMode().IsCharged() &&
        !info.GetWeaponMode().IsComboed()) {
      enableFreeze = false;
    }
    KnockBackCtrl().SetEnableFreeze(enableFreeze);
    CPatternedMP1::KnockBack(dir, mgr, info, magnitude, direct, inDeferred);
    if (mShadowPirate) {
      if (mAlive) {
        if (magnitude >= 4.f && !GetBodyCtrl()->IsFrozen()) {
          mAlphaDelta = 1.f;
          mCloakDelayTimer += 0.1f * magnitude;
          mCloakDelayTimer = CMath::Clamp(0.f, mCloakDelayTimer, 1.f);
          mMaxCloakAlpha = 0.5f;
          GameLogicMP1(mgr).GetActorModelParticles()->StartElectric(*this);
          mElectricParticleTimer = mCloakDelayTimer + 1.f;
        }
      } else {
        mMaxCloakAlpha = mAlphaDelta = 1.f;
        mMinCloakAlpha = 0.f;
        GameLogicMP1(mgr).GetActorModelParticles()->StartElectric(*this);
        mElectricParticleTimer = 2.f;
      }
    }
    if (mFloatingCorpse && mRagDoll.get()) {
      mRagDoll->TorsoImpulse() += (20.f * magnitude) * dir;
    }
    if (mAlive) {
      switch (KnockBackCtrl().GetActiveParms().mAnimReaction) {
      case CKnockBackMgrMP1::kAR_Hurled: {
        mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("GetUpNow"));
        NMP1AudioUtils::CSfxManager::AddEmitter(mPirateData.mSound_Hurled, *GetOwnerGOC(),
                                                GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                                127, true, false, 0x7f, 0);
        break;
      }
      default:
        break;
      }
    } else {
      const CKnockBackMgrMP1::SEffectInfo& parms = KnockBackCtrl().GetActiveParms();
      switch (parms.mAnimReaction) {
      case CKnockBackMgrMP1::kAR_Hurled:
        if (parms.mFollowUp != CKnockBackMgrMP1::kFU_LaggedBurnDeath &&
            parms.mFollowUp != CKnockBackMgrMP1::kFU_BurnDeath) {
          mSoundHandle = NMP1AudioUtils::CSfxManager::AddEmitter(mPirateData.mSound_Death, *GetOwnerGOC(),
                                                  GetAudioEmitterTransform(),
                                                  CVector3f::skZeroVector, 127, true, false, 0x7f, 0);
        }
        break;
      default:
        break;
      }
    }
  }
}

void CSpacePirateMP1::Death(CStateManager& mgr, const CVector3f& dir, EScriptObjectState state) {
  if (IsAlive()) {
    CPatternedMP1::Death(mgr, dir, state);
    if (mAttachedActor != kInvalidUniqueId) {
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCKnockDownCmdMP1(GetTransform().GetColumn(2), pas::kS_Two));
    }
  }
}

bool CSpacePirateMP1::Stuck(CStateManager& mgr, float arg) {
  if (GetStateMachineTime() > 0.5f) {
    return CPatternedMP1::Stuck(mgr, arg) || CPatternedMP1::PathShagged(mgr, arg);
  }
  return false;
}

bool CSpacePirateMP1::PatternShagged(CStateManager& mgr, float arg) {
  return CPatternedMP1::Stuck(mgr, arg) || CPatternedMP1::PatternShagged(mgr, arg);
}

void CSpacePirateMP1::Generate(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mEnableAim = true;
    if (!mSentAttackMsg) {
      mSentAttackMsg = true;
      SendScriptMsgs(kSS_Attack, mgr, kSM_None);
      if (mCeilingAmbush) {
        SetMaterialFilter(mgr, mSavedMaterialFilter);
      }
    }
    mAnimState = kAS_Ready;
    if (mCeilingAmbush) {
      mDestPos = GetTranslation() + CVector3f::skDownVector;
      mPatrolDestPos = mDestPos;
      mJumpHeight = 0.f;
    } else {
      TUniqueId wpId = GetConnectedObject(mgr, kSS_Attack, kSM_Follow);
      if (const CActorMP1* actor =
              TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(wpId))) {
        mDestPos = actor->GetTranslation();
        mPatrolDestPos = mDestPos;
        mJumpHeight = 3.f;
      }
      BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    }
    break;
  case kStateMsg_Update: {
    int jumpType = 0;
    if (mCeilingAmbush) {
      jumpType = 2;
    }
    TryCommand(mgr, pas::kAS_Jump, &CPatternedMP1::TryJump, jumpType);
    if (mAnimState == kAS_Repeat) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    }
    CVector3f target = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    target.SetY(0.f);
    BodyCtrl()->CommandMgr().DeliverTargetVector(target);
    break;
  }
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    mJumpHeight = 3.f;
    mCeilingAmbush = false;
    mAimTracking.SetActive(true);
    mAimTracking.SetTarget(GameLogicMP1(mgr).GetPlayer()->GetUniqueId());
    break;
  }
}

void CSpacePirateMP1::Patrol(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    {
      const float walk = GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Walk);
      const float run = GetBodyCtrl()->GetBodyStateInfo().GetLocomotionSpeed(pas::kLA_Run);
      mSteeringSpeed = run > 0.f ? walk / run : 1.f;
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    if (!mSentAttackMsg) {
      mSentAttackMsg = true;
      SendScriptMsgs(kSS_Attack, mgr, kSM_None);
    }
    break;
  }
  if (mEnablePatrol) {
    CPatternedMP1::Patrol(mgr, msg, dt);
    switch (msg) {
    case kStateMsg_Activate:
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
      BodyCtrl()->SetTurnSpeed(GetBodyCtrl()->GetTurnSpeed() / 1.25f);
      break;
    case kStateMsg_Update:
      AvoidActors(mgr);
      mPatrolDestPos = mDestPos;
      break;
    case kStateMsg_Deactivate:
      BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
      BodyCtrl()->SetTurnSpeed(GetBodyCtrl()->GetTurnSpeed() * 1.25f);
      break;
    }
  }
}

void CSpacePirateMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::Patrol(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate:
    mSteeringSpeed = 1.f;
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
    mDestObj = GetConnectedObject(mgr, kSS_Attack, kSM_Follow);
    break;
  case kStateMsg_Update:
    if (CScriptWaypointMP1* wp =
            TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(mDestObj))) {
      const uint jump = (wp->GetBehaviorModifiers() >> 1) & 1;
      const uint drop = (wp->GetBehaviorModifiers() >> 2) & 1;
      if (jump || drop) {
        float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
        const CVector3f& scale = CVector3f(GetModelData()->GetScale());
        float distance = maxSpeed * ((1.5f * dt + 0.1f) * scale.GetX()) + mIntoJumpDist;
        if ((GetTranslation() - wp->GetTranslation()).MagSquared() < distance * distance) {
          mInPosition = true;
          mJumpHeight = jump ? 3.f : 0.f;
        }
      }
    }
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Jump) {
      bool targetPlayer = true;
      if (CScriptWaypointMP1* wp =
              TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(mDestObj))) {
        for (auto conn = (wp->GetConnectionList().begin()); conn != wp->GetConnectionList().end();
             ++conn) {
          if (wp->IsMP1Connection(mgr, *conn, kSS_Arrived, kSM_Next, true)) {
            targetPlayer = false;
          }
        }
      }
      if (targetPlayer) {
        BodyCtrl()->CommandMgr().DeliverTargetVector(
            GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation());
      }
    }
    mPatrolDestPos = mDestPos;
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    break;
  }
}

bool CSpacePirateMP1::PatternOver(CStateManager& mgr, float arg) {
  return GetDestObj() == kInvalidUniqueId;
}

bool CSpacePirateMP1::HearShot(CStateManager& mgr, float arg) {
  const bool heard = mHearNoise;
  mHearNoise = false;
  return heard;
}

bool CSpacePirateMP1::HearPlayer(CStateManager& mgr, float arg) {
  bool heard = false;
  if (GameLogicMP1(mgr).GetPlayer()->GetVelocityWR(mgr).MagSquared() > 0.1f) {
    CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    if (delta.MagSquared() < mPirateData.mHearingRadius * mPirateData.mHearingRadius) {
      heard = true;
    }
  }
  return heard;
}

void CSpacePirateMP1::Halt(CStateManager& mgr, EStateMsg msg, float dt) { mSteeringSpeed = 0.f; }

void CSpacePirateMP1::Run(CStateManager& mgr, EStateMsg msg, float dt) { mSteeringSpeed = 1.f; }

void CSpacePirateMP1::Taunt(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mEnableAim = true;
    mHoldAim = true;
    mAimTracking.SetActive(true);
    mAimTracking.SetTarget(GameLogicMP1(mgr).GetPlayer()->GetUniqueId());
    if (mTargetId == kInvalidUniqueId) {
      mTargetId = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
    }
    if (GetBodyCtrl()->HasBodyState(pas::kAS_Taunt)) {
      if (!mShadowPirate) {
        bool findOtherPirate = true;
        if (mMelee) {
          const CPASAnimParmData parms(pas::kAS_Taunt, CPASAnimParm::FromEnum(2));
          const rstl::pair< float, int > anim =
              GetBodyCtrl()->FindBestAnimation(parms, Area()->Random());
          if (anim.first > 0.f) {
            findOtherPirate = false;
            mTaunt = pas::kTT_Two;
          }
        }
        if (findOtherPirate) {
          bool withOtherPirate = false;
          for (TMP1ObjectIterator< TListeningAiMP1List > it(
                   GameLogicMP1(mgr).GameObjectSmallList(kGOL_ListeningAi));
               IMP1EntityBaseGOC* object = it.Next();) {
            if (CSpacePirateMP1* pirate =
                    TCastToPtr< CSpacePirateMP1 >(*object->EntityMP1())) {
              if (pirate != this && !pirate->mEnableAim && pirate->IsAlive() &&
                  pirate->GetAreaId() == GetAreaId()) {
                if ((pirate->GetTranslation() - GetTranslation()).MagSquared() <
                    mPirateData.mHearingRadius * mPirateData.mHearingRadius) {
                  withOtherPirate = true;
                }
              }
            }
          }
          mTaunt = withOtherPirate ? pas::kTT_Zero : pas::kTT_One;
        }
      } else {
        mTaunt = mAlertBeforeCloak ? pas::kTT_One : pas::kTT_Zero;
      }
      mAnimState = kAS_Ready;
    } else {
      NMP1AudioUtils::CSfxManager::AddEmitter(mPirateData.mSound_Alert, *GetOwnerGOC(),
                                              GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                              true, false, 0x7f, 0);
    }
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Taunt, &CPatternedMP1::TryTaunt, mTaunt);
    break;
  case kStateMsg_Deactivate:
    if (mTaunt == pas::kTT_Zero) {
      GameLogicMP1(mgr).InformListeners(GetTranslation(), kLNT_PlayerFire);
    }
    mAnimState = kAS_NotReady;
    mHoldAim = false;
    break;
  }
}

void CSpacePirateMP1::GetUp(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    SquadEndAttack(mgr);
    mLeashTimer = 0.f;
    mHoldAim = true;
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_LieOnGround &&
        mPathFindSearch.Search(GetTranslation(), GetTranslation()) ==
            CPathFindSearchMP1::kR_NoSourcePoint) {
      mPendingDeath = true;
    } else {
      TryCommand(mgr, pas::kAS_Getup, &CPatternedMP1::TryGetUp, 0);
    }
    UpdateLeash(dt);
    break;
  case kStateMsg_Deactivate:
    mHoldAim = false;
    mAnimState = kAS_NotReady;
    if (!mAlive) {
      MassiveDeath(mgr, kPS_Yes);
    }
    break;
  }
}

void CSpacePirateMP1::Lurk(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    ReleaseCoverPoint(mgr, mCoverPoint);
    mSteeringSpeed = 0.f;
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    mNoPlayerLos = true;
    mTimeNoPlayerLos = 0.f;
    float aggression = mPirateData.mAggressionCheck;
    mAlwaysAggressive = Area()->Random().RangeF(0.f, 100.f) < aggression;
    float cover = mPirateData.mCoverCheck;
    mCoverCheck = Area()->Random().RangeF(0.f, 100.f) < cover;
    float dodge = mPirateData.mDodgeCheck;
    mEnableDodge = Area()->Random().RangeF(0.f, 100.f) < dodge;
    mEnableAim = true;
    mAimTracking.SetActive(true);
    mAimTracking.SetTarget(GameLogicMP1(mgr).GetPlayer()->GetUniqueId());
    if (mOnlyAttackInRange) {
      mBurstFire.SetBurstType(4);
      BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    }
    mNormalDodge = false;
    break;
  }
  case kStateMsg_Update:
    if (GetBodyCtrl()->HasBodyState(pas::kAS_Turn)) {
      if (mAnimState != kAS_NotReady) {
        TryCommand(mgr, pas::kAS_Turn, &CPatternedMP1::TryTurn, 0);
      }
      if (mAnimState != kAS_Repeat) {
        mDestPos = GetTargetPos(mgr, kPTO_Player);
        CVector3f delta = mDestPos - GetTranslation();
        delta.SetY(0.f);
        if (CVector3f::Dot(GetTransform().GetColumn(2), delta.AsNormalized()) < 0.9f) {
          mAnimState = kAS_Ready;
        }
      }
    }
    if (mSeated && mSatUp) {
      if (mAttackRemTime > mAverageAttackTime &&
          GetBodyCtrl()->GetLocomotionType() == pas::kLT_Combat) {
        BodyCtrl()->SetLocomotionType(pas::kLT_Internal5);
      } else if (mAttackRemTime < 0.5f * mAverageAttackTime &&
                 GetBodyCtrl()->GetLocomotionType() == pas::kLT_Internal5) {
        BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
      }
    }
    UpdateCantSeePlayer(mgr);
    UpdatePlayerHasntMoved(mgr, dt);
    break;
  case kStateMsg_Deactivate:
    mAlwaysAggressive = false;
    mNoPlayerDodge = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

bool CSpacePirateMP1::AggressionCheck(CStateManager& mgr, float arg) {
  bool result = false;
  if (!mNonAggressive) {
    if (mAlwaysAggressive) {
      result = true;
    } else if (mChargePlayerList.empty() && mTimeNoPlayerLos > 10.f) {
      result = true;
    }
    if (result) {
      mBehaviorOrient = kBO_MoveDir;
      if (rstl::find(
              mChargePlayerList.begin(), mChargePlayerList.end(), GetUniqueId()) ==
          mChargePlayerList.end()) {
        mChargePlayerList.push_back(GetUniqueId());
      }
    }
  }
  return result;
}

bool CSpacePirateMP1::CoverCheck(CStateManager& mgr, float arg) { return mCoverCheck; }

bool CSpacePirateMP1::CoverFind(CStateManager& mgr, float arg) {
  bool result = false;
  float minDistSq = mPirateData.mSearchRadius * mPirateData.mSearchRadius;
  const CScriptCoverPointMP1* closest = nullptr;
  for (TMP1ObjectIterator< TAiWaypointMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_AiWaypoint));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (const CScriptCoverPointMP1* cp =
            TCastToConstPtr< CScriptCoverPointMP1 >(*object->EntityMP1())) {
      if (cp->GetActive() && !cp->ShouldLandHere() && !cp->GetInUse(GetUniqueId()) &&
          cp->GetAreaId() == GetAreaId() && cp->GetUniqueId() != mPreviousCoverPoint) {
        float distSq = (GetTranslation() - cp->GetTranslation()).MagSquared();
        if (distSq < minDistSq && !cp->Blown(GameLogicMP1(mgr).GetPlayer()->GetTranslation())) {
          minDistSq = distSq;
          closest = cp;
        }
      }
    }
  }
  if (closest) {
    ReleaseCoverPoint(mgr, mCoverPoint);
    if (CScriptCoverPointMP1* cp = TCastToPtr< CScriptCoverPointMP1 >(
            GameLogicMP1(mgr).ObjectById(closest->GetUniqueId()))) {
      SetCoverPoint(cp, mCoverPoint);
      result = true;
      mPreviousCoverPoint = mCoverPoint;
      mCoverPointRearDir = -closest->GetTransform().GetColumn(2);
      mBehaviorOrient = kBO_MoveDir;
    }
  }
  return result;
}

bool CSpacePirateMP1::CoverBlown(CStateManager& mgr, float arg) {
  bool result = true;
  CVector3f toPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  if (toPlayer.MagSquared() > mMinAttackRange * mMinAttackRange) {
    if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
      result = cp->Blown(GameLogicMP1(mgr).GetPlayer()->GetTranslation());
      if (!result && mSteeringSpeed == 0.f && GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
        CVector3f toCover = cp->GetTranslation() - GetTranslation();
        if (toCover.MagSquared() > 3.f * GetModelData()->GetScale().GetX()) {
          result = true;
        }
      }
    }
  }
  return result;
}

bool CSpacePirateMP1::CoverNearlyBlown(CStateManager& mgr, float arg) {
  bool result = true;
  if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
    CVector3f pos = GameLogicMP1(mgr).GetPlayer()->GetTranslation() +
                    1.f * GameLogicMP1(mgr).GetPlayer()->GetVelocityWR(mgr);
    result = cp->Blown(pos);
  }
  return result;
}

bool CSpacePirateMP1::CoveringFire(CStateManager& mgr, float arg) {
  bool result = false;
  for (TMP1ObjectIterator< TListeningAiMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_ListeningAi));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (CSpacePirateMP1* pirate =
            TCastToPtr< CSpacePirateMP1 >(*object->EntityMP1())) {
      if (pirate != this && pirate->mInAttackState && pirate->GetAreaId() == GetAreaId()) {
        result = true;
      }
    }
  }
  return result;
}

bool CSpacePirateMP1::ShouldAttack(CStateManager& mgr, float arg) {
  bool result = true;
  if (mTargetId == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
    CVector3f target = GetTargetPos(mgr, kPTO_Player);
    int numCloserPirates = 0;
    float distSq = (GetTranslation() - target).MagSquared();
    for (TMP1ObjectIterator< TListeningAiMP1List > it(
             GameLogicMP1(mgr).GameObjectSmallList(kGOL_ListeningAi));
         IMP1EntityBaseGOC* object = it.Next();) {
      if (CSpacePirateMP1* pirate =
              TCastToPtr< CSpacePirateMP1 >(*object->EntityMP1())) {
        if (pirate != this && pirate->mInAttackState && pirate->mAlive &&
            pirate->GetAreaId() == GetAreaId()) {
          if ((pirate->GetTranslation() - target).MagSquared() < distSq) {
            ++numCloserPirates;
            if (numCloserPirates > 3) {
              result = false;
            }
          }
        }
      }
    }
  }
  return result;
}

void CSpacePirateMP1::Cover(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Cover) {
      if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
        mCoverDir = static_cast< pas::ECoverDirection >(
            (static_cast< uint >(cp->GetAttackDirection()) >> 1) & 1);
        mAnimState = kAS_Ready;
        mDestPos = cp->GetTranslation();
        TryCommand(mgr, pas::kAS_Cover, static_cast< FTryCommand >(&CSpacePirateMP1::TryCover), mCoverDir);
      }
    }
    mHoldAim = true;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Cover, static_cast< FTryCommand >(&CSpacePirateMP1::TryCover), mCoverDir);
    if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
      BodyCtrl()->CommandMgr().DeliverTargetVector(-cp->GetTransform().GetColumn(2));
    }
    UpdateCantSeePlayer(mgr);
    break;
  case kStateMsg_Deactivate:
    mHoldAim = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

void CSpacePirateMP1::CoverAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_LeanFromCover));
    mInAttackState = true;
    break;
  case kStateMsg_Update:
    UpdateCantSeePlayer(mgr);
    break;
  case kStateMsg_Deactivate:
    mInAttackState = false;
    break;
  }
}

void CSpacePirateMP1::Enraged(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    break;
  }
}

void CSpacePirateMP1::Attack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    BodyCtrl()->SetLocomotionType(pas::kLT_Combat);
    mDestPos = GetTargetPos(mgr, kPTO_Player);
    mTargetDelta = mDestPos - GetBoundingBox().GetCenterPoint();
    mSteeringSpeed = 0.f;
    mEnableMeleeAttack = false;
    if (!mNoMeleeAttack && mTargetDelta.MagSquared() < mMinAttackRange * mMinAttackRange &&
        mTargetDelta.GetY() * mTargetDelta.GetY() < 4.f) {
      mEnableMeleeAttack = true;
      mAppliedBladeDamage = false;
    } else {
      if (CVector3f::Dot(GetTransform().GetColumn(2), mTargetDelta.AsNormalized()) < 0.8f) {
        BodyCtrl()->CommandMgr().DeliverCmd(
            CBCLocomotionCmdMP1(CVector3f::skZeroVector, mTargetDelta, 1.f));
      }
    }
    mInAttackState = true;
    mMaxCloakAlpha = 0.75f;
    break;
  case kStateMsg_Update:
    if (mEnableMeleeAttack) {
      TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, 1);
      BodyCtrl()->CommandMgr().DeliverTargetVector(mTargetDelta);
      CheckBlade(mgr);
      if (mShadowPirate) {
        if (mAnimState == kAS_Over) {
          mAlphaDelta = -0.4f;
        } else {
          mAlphaDelta = 1.f;
          mMaxCloakAlpha = 0.75f;
        }
      }
    }
    UpdateCantSeePlayer(mgr);
    UpdatePlayerHasntMoved(mgr, dt);
    break;
  case kStateMsg_Deactivate:
    mEnableMeleeAttack = false;
    mInAttackState = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

void CSpacePirateMP1::DoubleSnap(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (!mNoMeleeAttack) {
      mAnimState = kAS_Ready;
    }
    mDestPos = GetTargetPos(mgr, kPTO_Player);
    mTargetDelta = mDestPos - GetTranslation();
    mSteeringSpeed = 0.f;
    mEnableMeleeAttack = true;
    mMeleeSeverity = pas::kS_One;
    mAppliedBladeDamage = false;
    mInAttackState = true;
    mCloseMelee = false;
    EraseId(mChargePlayerList, GetUniqueId());
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_MeleeAttack, &CPatternedMP1::TryMeleeAttack, mMeleeSeverity);
    if (mMeleeSeverity == pas::kS_One && mAnimState == kAS_Over) {
      CVector3f delta = GetTargetPos(mgr, kPTO_Player) - GetTranslation();
      if (delta.MagSquared() < mMinAttackRange * mMinAttackRange &&
          CVector3f::Dot(delta.AsNormalized(), GetTransform().GetColumn(2)) > -0.123f) {
        mAnimState = kAS_Ready;
        mMeleeSeverity = pas::kS_Two;
        mAppliedBladeDamage = false;
        mTargetDelta = delta;
        mCloseMelee = true;
      }
    }
    if (mCloseMelee) {
      mTargetDelta = GetTargetPos(mgr, kPTO_Player) - GetTranslation();
    }
    BodyCtrl()->CommandMgr().DeliverTargetVector(mTargetDelta);
    if (mShadowPirate) {
      if (mAnimState == kAS_Over) {
        mAlphaDelta = -0.4f;
      } else {
        mAlphaDelta = 1.f;
        mMaxCloakAlpha = 0.75f;
      }
    }
    UpdateCantSeePlayer(mgr);
    UpdatePlayerHasntMoved(mgr, dt);
    CheckBlade(mgr);
    break;
  case kStateMsg_Deactivate:
    mEnableMeleeAttack = false;
    mInAttackState = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

bool CSpacePirateMP1::ShouldCrouch(CStateManager& mgr, float arg) {
  bool result = false;
  if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
    result = cp->ShouldCrouch();
  }
  return result;
}

void CSpacePirateMP1::Crouch(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
      mTargetDelta = cp->GetTransform().GetColumn(2);
    }
    mSteeringSpeed = 0.f;
    TargetPlayer(mgr, msg, dt);
    mCoverDir = pas::kCD_Invalid;
    break;
  case kStateMsg_Update:
    BodyCtrl()->CommandMgr().DeliverTargetVector(mTargetDelta);
    UpdateCantSeePlayer(mgr);
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

bool CSpacePirateMP1::ShouldStrafe(CStateManager& mgr, float arg) {
  bool result = false;
  bool noPlayerStrafe = false;
  mSkidDir = pas::kSD_Invalid;
  if (!mNonAggressive) {
    CVector3f toTarget = GetTargetPos(mgr, kPTO_Player) - GetTranslation();
    if (CVector3f::Dot(toTarget, GetTransform().GetColumn(2)) > 0.f) {
      if ((mLowHealthFrenzyTimer < 0.66f || mTimeSinceHitByPlayer < 0.66f) &&
          mStrafeDelayTimer == 0.f) {
        CVector3f center = GetBoundingBox().GetCenterPoint();
        const CVector3f& delta = (GetTargetPos(mgr, kPTO_Player) - center).AsNormalized();
        if (CVector3f::Dot(delta, GetTransform().GetColumn(2)) > 0.707f) {
          mSkidDir = GetDodgeDirection(mgr, 10.f);
          if (mSkidDir != pas::kSD_Invalid) {
            result = true;
          } else {
            noPlayerStrafe = true;
          }
        }
      }
      if (!noPlayerStrafe && !result && mTargetId == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() &&
          mTimeNoPlayerLos > 1.f) {
        if ((GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).Magnitude() <
                15.f &&
            mSkidDir == pas::kSD_Invalid) {
          mSkidDir = GetDodgeDirection(mgr, 5.f);
          if (mSkidDir != pas::kSD_Invalid) {
            result = true;
          }
        }
      }
    }
  }
  return result;
}

void CSpacePirateMP1::Skid(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mStrafeDelayTimer = 4.f;
    mInAttackState = true;
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() != pas::kAS_Step) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(mSkidDir, pas::kStep_Normal));
    }
    break;
  case kStateMsg_Deactivate:
    mInAttackState = false;
    break;
  }
}

void CSpacePirateMP1::Flee(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    CVector3f delta = GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation();
    SetDestPos(GetTranslation() + delta.AsNormalized() * 15.f);
    mBehaviorOrient = kBO_MoveDir;
    mSteeringSpeed = 1.f;
    mHoldAim = true;
    break;
  }
  case kStateMsg_Update:
    AvoidActors(mgr);
    break;
  case kStateMsg_Deactivate:
    mHoldAim = false;
    break;
  }
}

void CSpacePirateMP1::Approach(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    mBehaviorOrient = kBO_MoveDir;
    mSteeringSpeed = 1.f;
    break;
  case kStateMsg_Update:
    AvoidActors(mgr);
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

bool CSpacePirateMP1::SpotPlayer(CStateManager& mgr, float arg) {
  CVector3f toPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  float distance = toPlayer.Magnitude();
  float angle = mDetectionAngle;
  return CVector3f::Dot(toPlayer, GetTransform().GetColumn(2)) > distance * angle;
}

bool CSpacePirateMP1::LineOfSight(CStateManager& mgr, float arg) { return !mNoPlayerLos; }

void CSpacePirateMP1::PathFind(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mJumpPoint = kInvalidUniqueId;
    if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
      mReflectedDestPos = GetTranslation();
      mInPosition = false;
      mDestObj = cp->GetUniqueId();
      mDestPos = cp->GetTranslation();
    }
    if (GetSearchPath()->Search(GetTranslation(), mDestPos) == CPathFindSearchMP1::kR_Success) {
      mReflectedDestPos = GetTranslation();
      mDestPos = GetSearchPath()->GetPoint();
      mInPosition = false;
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(mDestPos - GetTranslation(), CVector3f::skZeroVector, 1.f));
    } else {
      CScriptAiJumpPointMP1* best = nullptr;
      float minDistSq = 3.4028235e+38f;
      for (TMP1ObjectIterator< TAiWaypointMP1List > it(
               GameLogicMP1(mgr).GameObjectSmallList(kGOL_AiWaypoint));
           IMP1EntityBaseGOC* object = it.Next();) {
        if (CScriptAiJumpPointMP1* jp = TCastToPtr< CScriptAiJumpPointMP1 >(*object->EntityMP1())) {
          if (jp->GetActive() && !jp->GetInUse(GetUniqueId()) &&
              jp->GetJumpTarget() == kInvalidUniqueId && jp->GetAreaId() == GetAreaId()) {
            CVector3f toJump = jp->GetTranslation() - GetTranslation();
            float distSq = toJump.MagSquared();
            if (distSq > 25.f && CVector3f::Dot(jp->GetTransform().GetColumn(2), toJump) > 0.f) {
              if (const CScriptWaypointMP1* wp = TCastToConstPtr< CScriptWaypointMP1 >(
                      GameLogicMP1(mgr).GetObjectById(jp->GetJumpPoint()))) {
                if ((mDestPos.GetY() - GetTranslation().GetY()) *
                        (wp->GetTranslation().GetY() - jp->GetTranslation().GetY()) >
                    0.f) {
                  CVector3f toDest = mDestPos - wp->GetTranslation();
                  distSq += 4.f * toJump.GetY() * toJump.GetY();
                  distSq += toDest.MagSquared() + 9.f * toDest.GetY() * toDest.GetY();
                  if (distSq < minDistSq &&
                      GetSearchPath()->PathExists(GetTranslation(), jp->GetTranslation()) ==
                          CPathFindSearchMP1::kR_Success) {
                    bool good = false;
                    bool noPath = GetSearchPath()->PathExists(wp->GetTranslation(), mDestPos) !=
                                  CPathFindSearchMP1::kR_Success;
                    if (noPath) {
                      distSq += 1000.f;
                    }
                    if (!noPath) {
                      good = true;
                    }
                    if (distSq < minDistSq) {
                      minDistSq = distSq;
                      best = jp;
                      if (good) {
                        break;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      if (best) {
        mDestPos = best->GetTranslation();
        if (GetSearchPath()->Search(GetTranslation(), mDestPos) == CPathFindSearchMP1::kR_Success) {
          mReflectedDestPos = GetTranslation();
          mDestPos = GetSearchPath()->GetPoint();
          mInPosition = false;
          mJumpPoint = best->GetUniqueId();
          mJumpHeight = best->GetJumpApex();
          if (const CScriptWaypointMP1* wp = TCastToConstPtr< CScriptWaypointMP1 >(
                  GameLogicMP1(mgr).GetObjectById(best->GetJumpPoint()))) {
            mPatrolDestPos = wp->GetTranslation();
            BodyCtrl()->CommandMgr().DeliverCmd(
                CBCLocomotionCmdMP1(mDestPos, CVector3f::skZeroVector, 1.f));
            mBehaviorOrient = kBO_MoveDir;
          }
        }
      }
    }
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
    if (mEnableAim) {
      mSteeringSpeed = 1.f;
    }
    mInRange = false;
    mNormalDodge = true;
    break;
  case kStateMsg_Update:
    CPatternedMP1::PathFind(mgr, msg, dt);
    if (mJumpPoint != kInvalidUniqueId) {
      if (CScriptAiJumpPointMP1* jp =
              TCastToPtr< CScriptAiJumpPointMP1 >(GameLogicMP1(mgr).ObjectById(mJumpPoint))) {
        float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
        const CVector3f& scale = CVector3f(GetModelData()->GetScale());
        float jumpDistance = maxSpeed * ((1.5f * dt + 0.1f) * scale.GetX()) + mIntoJumpDist;
        if ((GetTranslation() - jp->GetTranslation()).MagSquared() < jumpDistance * jumpDistance) {
          mAnimState = kAS_Ready;
          TryCommand(mgr, pas::kAS_Jump, &CPatternedMP1::TryJump, 0);
        }
      }
    }
    AvoidActors(mgr);
    if (!mInRange) {
      if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
        float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
        const CVector3f& scale = CVector3f(GetModelData()->GetScale());
        mCoverRange = maxSpeed * ((1.5f * dt + 0.1f) * scale.GetX());
        if (cp->ShouldWallHang()) {
          mCoverRange += mIntoJumpDist;
        }
        mInRange =
            (GetTranslation() - cp->GetTranslation()).MagSquared() < mCoverRange * mCoverRange;
      }
    }
    UpdateCantSeePlayer(mgr);
    UpdatePlayerHasntMoved(mgr, dt);
    break;
  case kStateMsg_Deactivate:
    CPatternedMP1::PathFind(mgr, msg, dt);
    mAnimState = kAS_NotReady;
    mJumpPoint = kInvalidUniqueId;
    mBehaviorOrient = kBO_Constant;
    mInRange = false;
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    break;
  }
}

bool CSpacePirateMP1::InRange(CStateManager& mgr, float arg) { return mInRange; }

void CSpacePirateMP1::Shuffle(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_Normal);
    if (!mNoShuffleCloseCheck && TooClose(mgr, 0.f)) {
      SetDestPos(
          GetTranslation() +
          mMinAttackRange *
              (GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation()).AsNormalized() +
          Random2f(*this, 0.f, 5.f));
      mDestObj = kInvalidUniqueId;
      mBehaviorOrient = kBO_Constant;
      mShuffleClose = true;
    } else {
      CVector3f fromPlayer = GetTranslation() - GameLogicMP1(mgr).GetPlayer()->GetTranslation();
      CVector3f side = CVector3f::Cross(CVector3f::skUpVector, fromPlayer);
      float range = mMaxAttackRange;
      float distance = range * Area()->Random().Float() + range;
      float sideDistance = 2.f * mMaxAttackRange * (Area()->Random().Float() - 0.5f);
      SetDestPos(GameLogicMP1(mgr).GetPlayer()->GetTranslation() +
                 distance * fromPlayer.AsNormalized() + sideDistance * side.AsNormalized());
      mDestObj = kInvalidUniqueId;
      mBehaviorOrient = kBO_MoveDir;
      mShuffleClose = false;
    }
    mSteeringSpeed = 1.f;
    break;
  }
  CPatternedMP1::PathFind(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Update:
    AvoidActors(mgr);
    break;
  case kStateMsg_Deactivate:
    mShuffleClose = false;
    break;
  }
}

void CSpacePirateMP1::TurnAround(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate: {
    mHoldAim = true;
    SetDestPos(GetTargetPos(mgr, kPTO_Player));
    CVector3f delta = mDestPos - GetTranslation();
    delta.SetY(0.f);
    if (CVector3f::Dot(GetTransform().GetColumn(2), delta.AsNormalized()) < 0.8f) {
      mAnimState = kAS_Ready;
    }
    break;
  }
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Turn, &CPatternedMP1::TryTurn, 0);
    UpdateCantSeePlayer(mgr);
    break;
  case kStateMsg_Deactivate:
    mHoldAim = false;
    mAnimState = kAS_NotReady;
    break;
  }
}

bool CSpacePirateMP1::ShouldDodge(CStateManager& mgr, float arg) {
  bool result = false;
  if (mEnableDodge) {
    if (!mNonAggressive && !mNoPlayerDodge) {
      CVector3f toTarget = GetTargetPos(mgr, kPTO_Player) - GetTranslation();
      if (CVector3f::Dot(toTarget, GetTransform().GetColumn(2)) > 0.f &&
          (mTimeSinceHitByPlayer < 0.33f || mLowHealthFrenzyTimer < 0.33f) &&
          mTimeNoPlayerLos < 0.5f) {
        result = true;
      }
    }
    if (!result) {
      if (const CMetroidMP1* metroid = TCastToPtr< CMetroidMP1 >(
              const_cast< CEntityMP1* >(GameLogicMP1(mgr).GetObjectById(mTargetId)))) {
        if (metroid->IsAttacking()) {
          CVector3f delta = GetTranslation() - metroid->GetTranslation();
          if (CVector3f::Dot(delta, metroid->GetTransform().GetColumn(2)) > 0.f) {
            result = true;
          }
        }
      }
    }
  }
  return result;
}

void CSpacePirateMP1::TryRoll(CStateManager&, int arg) {
  CBodyStateCmdMgrMP1& cmdMgr = BodyCtrl()->CommandMgr();
  cmdMgr.DeliverCmd(CBCStepCmdMP1(static_cast< pas::EStepDirection >(arg), pas::kStep_RollDodge));
}

void CSpacePirateMP1::Dodge(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mHoldAim = true;
    mEnableBreakDodge = false;
    if (!mNormalDodge && !mNoBreakDodge && mDodgeDelayTimer <= 0.f) {
      float chance = 0.15f * (1.f + (4.f * (mInitialHP - HealthInfo(mgr)->GetHP())) / mInitialHP);
      if (Area()->Random().Float() < chance) {
        mEnableBreakDodge = true;
      }
      float delayMin = mPirateData.mDodgeDelayTimeMin;
      float delayMax = mPirateData.mDodgeDelayTimeMax;
      mDodgeDelayTimer = Area()->Random().RangeF(delayMin, delayMax);
    }
    mDodgeDir = GetDodgeDirection(mgr, mEnableBreakDodge ? mBreakDodgeDist : mDodgeDist);
    if (mDodgeDir != pas::kSD_Invalid) {
      mAnimState = kAS_Ready;
    }
    break;
  case kStateMsg_Update:
    if (!mEnableBreakDodge) {
      if (mNormalDodge || Area()->Random().Float() < 0.5f) {
        TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryDodge, mDodgeDir);
      } else {
        TryCommand(mgr, pas::kAS_Step, static_cast< FTryCommand >(&CSpacePirateMP1::TryRoll), mDodgeDir);
      }
    } else {
      TryCommand(mgr, pas::kAS_Step, &CPatternedMP1::TryCombatStep, mDodgeDir);
      if (GetMaterialList().HasMaterial(kMT_Orbit) && mStateMachineState.GetTime() > 0.5f) {
        RemoveMaterial(kMT_Orbit, mgr);
        GameLogicMP1(mgr).GetPlayer()->TryToBreakOrbit(GetUniqueId(),
                                                       CPlayerMP1::kOB_ActivateOrbitSource, mgr);
      }
    }
    break;
  case kStateMsg_Deactivate:
    mHoldAim = false;
    mAnimState = kAS_NotReady;
    mNoPlayerDodge = true;
    if (!GetMaterialList().HasMaterial(kMT_Orbit)) {
      AddMaterial(kMT_Orbit, mgr);
    }
    break;
  }
}

bool CSpacePirateMP1::ShouldRetreat(CStateManager& mgr, float arg) {
  bool result = false;
  if (mEnableRetreat) {
    TUniqueId wpId = GetConnectedObject(mgr, kSS_Patrol, kSM_Follow);
    const CScriptWaypointMP1* wp =
        TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(wpId));
    if (!wp) {
      wpId = GetConnectedObject(mgr, kSS_Retreat, kSM_Follow);
      wp = TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(wpId));
    }
    if (wp) {
      mDestObj = wpId;
      SetDestPos(wp->GetTranslation());
    } else {
      mDestObj = kInvalidUniqueId;
      SetDestPos(GetTranslation());
    }
    mEnableRetreat = false;
    mReflectedDestPos = GetTranslation();
    mInPosition = false;
    result = true;
    ReleaseCoverPoint(mgr, mCoverPoint);
    mHearNoise = false;
    mEnableAim = false;
    mHitByPlayerProjectile = false;
  }
  return result;
}

bool CSpacePirateMP1::ShouldMove(CStateManager& mgr, float arg) {
  CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint);
  return cp && !cp->ShouldStay();
}

bool CSpacePirateMP1::ShotAt(CStateManager& mgr, float arg) {
  return mLowHealthFrenzyTimer < (arg ? arg : 0.5f);
}

bool CSpacePirateMP1::Attacked(CStateManager& mgr, float arg) {
  return mTimeSinceHitByPlayer < (arg ? arg : 0.5f);
}

bool CSpacePirateMP1::HasTargetingPoint(CStateManager& mgr, float arg) {
  bool result = true;
  CActorMP1* actor = TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mTargetId));
  if (mTargetId == GameLogicMP1(mgr).GetPlayer()->GetUniqueId() || !actor || !actor->GetActive()) {
    result = false;
    mAimTracking.SetTarget(GameLogicMP1(mgr).GetPlayer()->GetUniqueId());
    mTargetId = GameLogicMP1(mgr).GetPlayer()->GetUniqueId();
    float scale = 1.f;
    float margin = mPirateData.mSearchRadius * scale;
    CVector3f extent(margin, margin, margin);
    CAABox bounds(GetTranslation() - extent, GetTranslation() + extent);
    TEntityList nearList;
    GameLogicMP1(mgr).BuildNearList(
        nearList, bounds, CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_Solid)), nullptr);
    for (int i = 0; i < nearList.size(); ++i) {
      const CScriptTargetingPointMP1* const point =
          TCastToConstPtr< CScriptTargetingPointMP1 >(GameLogicMP1(mgr).GetObjectById(nearList[i]));
      if (point) {
        if (point->GetActive() && point->GetAreaId() == GetAreaId() && !point->GetLocked()) {
          result = true;
          mAimTracking.SetTarget(point->GetUniqueId());
          mTargetId = point->GetUniqueId();
          break;
        }
      }
    }
  }
  return result;
}

void CSpacePirateMP1::TargetCover(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
      mDestObj = mCoverPoint;
      mDestPos = cp->GetTranslation();
    }
    mReflectedDestPos = GetTranslation();
    mInPosition = false;
    break;
  }
}

bool CSpacePirateMP1::ShouldWallHang(CStateManager& mgr, float arg) {
  CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint);
  return cp && cp->ShouldWallHang();
}

void CSpacePirateMP1::WallHang(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mInWallHang = true;
    if (CScriptCoverPointMP1* cp = GetCoverPoint(mgr, mCoverPoint)) {
      for (auto it = cp->GetConnectionList().begin(); it != cp->GetConnectionList().end(); ++it) {
        if (cp->IsMP1Connection(mgr, *it, kSS_Arrived, kSM_Next, true)) {
          TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->mTarget);
          if (CScriptWaypointMP1* wp =
                  TCastToPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).ObjectById(id))) {
            mDestObj = id;
            mDestPos = wp->GetTranslation();
            mReflectedDestPos = GetTranslation();
            mInPosition = false;
            break;
          }
        }
      }
    }
    mInAttackState = true;
    break;
  case kStateMsg_Update: {
    TryCommand(mgr, pas::kAS_WallHang, static_cast< FTryCommand >(&CSpacePirateMP1::TryWallHang), 0);
    CVector3f toPlayer = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    toPlayer.SetY(0.f);
    BodyCtrl()->CommandMgr().DeliverTargetVector(toPlayer);
    mBurstFire.SetBurstType(1);
    break;
  }
  case kStateMsg_Deactivate:
    mInWallHang = false;
    mAnimState = kAS_NotReady;
    mInAttackState = false;
    break;
  }
}

void CSpacePirateMP1::WallDetach(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mInWallHang = true;
    break;
  case kStateMsg_Update:
    BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
    break;
  case kStateMsg_Deactivate:
    mInWallHang = false;
    break;
  }
}

bool CSpacePirateMP1::AnimOver(CStateManager& mgr, float arg) {
  if (mInWallHang) {
    return GetBodyCtrl()->GetCurrentStateId() != pas::kAS_WallHang;
  }
  return CPatternedMP1::AnimOver(mgr, arg);
}

bool CSpacePirateMP1::ShouldJumpBack(CStateManager& mgr, float arg) {
  return !mNoShuffleCloseCheck || mHoldPositionTime > 6.f;
}

void CSpacePirateMP1::JumpBack(CStateManager& mgr, EStateMsg msg, float dt) {
  if (!ShouldJumpBack(mgr, dt)) {
    return;
  }
  switch (msg) {
  case kStateMsg_Activate:
    if (!mOnlyAttackInRange && !MovementTest(mgr, -GetTransform().GetColumn(2), 5.f)) {
      float height = GetSearchPath()->GetHeight();
      mPathFindSearch.SetHeight(5.f + height);
      CVector3f dest = GetTranslation() + 10.f * GetTransform().GetColumn(2);
      if (GetSearchPath()->Search(GetTranslation(), dest) == CPathFindSearchMP1::kR_Success &&
          (GetEnd(GetSearchPath()->GetPath()) - dest).MagSquared() < 3.f) {
        if (__builtin_fabsf(GetSearchPath()->DistanceToGoal(GetTranslation()) - 10.f) <
            4.f) {
          mPatrolDestPos = GetEnd(GetSearchPath()->GetPath());
          mJumpHeight = 5.f;
          mUseJumpBackJump = true;
          mAnimState = kAS_Ready;
        }
      }
      GetSearchPath()->SetHeight(height);
    }
    break;
  case kStateMsg_Update:
    mHoldAim = true;
    if (!mUseJumpBackJump) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBCStepCmdMP1(pas::kSD_Backward, pas::kStep_Normal));
      const CVector3f target = GetTargetPos(mgr, kPTO_Player) - GetTranslation();
      BodyCtrl()->CommandMgr().DeliverTargetVector(target);
    } else {
      TryCommand(mgr, pas::kAS_Jump, &CPatternedMP1::TryJump, 0);
    }
    break;
  case kStateMsg_Deactivate:
    mHoldAim = false;
    if (mUseJumpBackJump) {
      mAnimState = kAS_NotReady;
      mUseJumpBackJump = false;
    }
    mHoldPositionTime = 0.f;
    break;
  }
}

bool CSpacePirateMP1::ShouldSpecialAttack(CStateManager& mgr, float arg) {
  if (mOnlyAttackInRange && !mBurstFire.IsBurstSet() && mAttackRemTime > 2.f) {
    return true;
  }
  return false;
}

bool CSpacePirateMP1::LostInterest(CStateManager& mgr, float arg) {
  if (mOnlyAttackInRange && mAttackRemTime < 1.5f) {
    return true;
  }
  return false;
}

void CSpacePirateMP1::SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mTargetDelta = GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f) - GetGunEyePos();
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_ProjectileAttack, &CPatternedMP1::TryProjectileAttack, pas::kS_One);
    if (mAnimState == kAS_Ready) {
      BodyCtrl()->CommandMgr().DeliverTargetVector(mTargetDelta);
    }
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

bool CSpacePirateMP1::StartAttack(CStateManager& mgr, float arg) {
  if (mMayStartAttack) {
    mMayStartAttack = false;
    return true;
  }
  return false;
}

bool CSpacePirateMP1::BreakAttack(CStateManager& mgr, float arg) { return mBreakAttack; }

bool CSpacePirateMP1::BounceFind(CStateManager& mgr, float arg) {
  bool result = false;
  float minDistSq = 3.4028235e+38f;
  CScriptAiJumpPointMP1* best = nullptr;
  for (TMP1ObjectIterator< TAiWaypointMP1List > it(
           GameLogicMP1(mgr).GameObjectSmallList(kGOL_AiWaypoint));
       IMP1EntityBaseGOC* object = it.Next();) {
    if (CScriptAiJumpPointMP1* jp = TCastToPtr< CScriptAiJumpPointMP1 >(*object->EntityMP1())) {
      if (jp->GetActive() && !jp->GetInUse(GetUniqueId()) &&
          jp->GetJumpTarget() != kInvalidUniqueId && jp->GetAreaId() == GetAreaId()) {
        CVector3f toJump = jp->GetTranslation() - GetTranslation();
        float distSq = toJump.MagSquared();
        if (distSq < minDistSq && CVector3f::Dot(jp->GetTransform().GetColumn(2), toJump) > 0.f) {
          if (const CScriptWaypointMP1* wp = TCastToConstPtr< CScriptWaypointMP1 >(
                  GameLogicMP1(mgr).GetObjectById(jp->GetJumpTarget()))) {
            CVector3f toDest = mDestPos - wp->GetTranslation();
            distSq += toDest.MagSquared() + 9.f * toDest.GetY() * toDest.GetY();
            if (distSq < minDistSq &&
                CVector3f::Dot(wp->GetTransform().GetColumn(2), toDest) > 0.f &&
                GetSearchPath()->PathExists(GetTranslation(), jp->GetTranslation()) ==
                    CPathFindSearchMP1::kR_Success) {
              bool good = false;
              bool noPath = GetSearchPath()->PathExists(wp->GetTranslation(), mDestPos) !=
                            CPathFindSearchMP1::kR_Success;
              if (noPath) {
                distSq += 1000.f;
              }
              if (!noPath) {
                good = true;
              }
              if (distSq < minDistSq) {
                minDistSq = distSq;
                best = jp;
                if (good) {
                  break;
                }
              }
            }
          }
        }
      }
    }
  }
  if (best) {
    if (const CScriptWaypointMP1* wp = TCastToConstPtr< CScriptWaypointMP1 >(
            GameLogicMP1(mgr).GetObjectById(best->GetJumpPoint()))) {
      SetDestPos(best->GetTranslation());
      result = true;
      mJumpPoint = best->GetUniqueId();
      mJumpHeight = best->GetJumpApex();
      mPatrolDestPos = wp->GetTranslation();
    }
  }
  return result;
}

void CSpacePirateMP1::Ambushing(CStateManager& mgr, EStateMsg msg, float) {
  if (msg == kStateMsg_Deactivate && mCeilingAmbush) {
    SetMaterialFilter(mgr, mSavedMaterialFilter);
  }
}

void CSpacePirateMP1::PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::PathFind(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate:
    mInRange = false;
    mBehaviorOrient = kBO_MoveDir;
    break;
  case kStateMsg_Update:
    AvoidActors(mgr);
    if (!mInRange) {
      if (const CScriptAiJumpPointMP1* jp = TCastToConstPtr< CScriptAiJumpPointMP1 >(
              GameLogicMP1(mgr).GetObjectById(mJumpPoint))) {
        float maxSpeed = GetBodyCtrl()->GetBodyStateInfo().GetMaxSpeed();
        const CVector3f& scale = CVector3f(GetModelData()->GetScale());
        mCoverRange = maxSpeed * ((1.5f * dt + 0.1f) * scale.GetX()) + mIntoJumpDist;
        mInRange =
            (GetTranslation() - jp->GetTranslation()).MagSquared() < mCoverRange * mCoverRange;
      }
    }
    break;
  case kStateMsg_Deactivate:
    mInRange = false;
    break;
  }
}

void CSpacePirateMP1::Bounce(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    if (const CScriptAiJumpPointMP1* jp =
            TCastToConstPtr< CScriptAiJumpPointMP1 >(GameLogicMP1(mgr).GetObjectById(mJumpPoint))) {
      TUniqueId target = jp->GetJumpTarget();
      if (const CScriptWaypointMP1* wp =
              TCastToConstPtr< CScriptWaypointMP1 >(GameLogicMP1(mgr).GetObjectById(target))) {
        CBodyStateCmdMgrMP1& cmdMgr = BodyCtrl()->CommandMgr();
        cmdMgr.DeliverCmd(CBCJumpCmdMP1(mPatrolDestPos, wp->GetTranslation(), pas::kJT_Normal));
      }
    }
    mHoldAim = true;
    break;
  case kStateMsg_Update:
    if (mStateMachineState.GetTime() > 0.1f && BodyCtrl()->GetCurrentStateId() != pas::kAS_Jump) {
      mStateMachineState.SetCodeTrigger();
    }
    break;
  case kStateMsg_Deactivate:
    mHoldAim = false;
    break;
  }
}

void CSpacePirateMP1::Dead(CStateManager& mgr, EStateMsg msg, float dt) {
  CPatternedMP1::Dead(mgr, msg, dt);
  switch (msg) {
  case kStateMsg_Activate:
    mAimTracking.SetActive(false);
    SetEyeState(mgr, false);
    SquadEndAttack(mgr);
    break;
  case kStateMsg_Update:
    if (GetBodyCtrl()->GetCurrentStateId() == pas::kAS_Death) {
      RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
      RemoveMaterial(kMT_GroundCollider, kMT_Solid, kMT_AIBlock, mgr);
      AddMaterial(kMT_ProjectilePassthrough, mgr);
      SetConstantForceWR(mgr, CVector3f::skZeroVector);
      Stop(mgr);
    }
    break;
  case kStateMsg_Deactivate:
    break;
  }
}

void CSpacePirateMP1::Deactivate(CStateManager& mgr, EStateMsg msg, float dt) {
  if (msg == kStateMsg_Activate) {
    mPendingDeath = true;
  }
}

bool CSpacePirateMP1::OffLine(CStateManager& mgr, float arg) { return !IsOnGround(); }

bool CSpacePirateMP1::Landed(CStateManager& mgr, float arg) { return IsOnGround(); }

void CSpacePirateMP1::TryFall(CStateManager&, int arg) {
  CBodyStateCmdMgrMP1& cmdMgr = BodyCtrl()->CommandMgr();
  CBCJumpCmdMP1 cmd(mDestPos, static_cast< pas::EJumpType >(arg), false, true);
  cmdMgr.DeliverCmd(cmd);
}

void CSpacePirateMP1::Jump(CStateManager& mgr, EStateMsg msg, float dt) {
  switch (msg) {
  case kStateMsg_Activate:
    mAnimState = kAS_Ready;
    mPatrolDestPos = GetTranslation() + CVector3f::skDownVector;
    mJumpHeight = 0.f;
    mLeashTimer = 0.f;
    break;
  case kStateMsg_Update:
    TryCommand(mgr, pas::kAS_Jump, static_cast< FTryCommand >(&CSpacePirateMP1::TryFall), 0);
    UpdateLeash(dt);
    break;
  case kStateMsg_Deactivate:
    mAnimState = kAS_NotReady;
    break;
  }
}

bool CSpacePirateMP1::Leash(CStateManager& mgr, float arg) { return mLeashTimer > arg; }

void CSpacePirateMP1::UpdateLeash(float dt) {
  if (!GetBodyCtrl()->IsFrozen() && !GetBodyCtrl()->IsElectrocuting()) {
    mLeashTimer += dt;
  }
}

bool CSpacePirateMP1::FireProjectile(CStateManager& mgr, float dt) {
  bool result = false;
  CTransform4f gunXf = GetCharacter()->GetTransform(mGunSeg.GetId()).AsOrthonormalized();
  if (!mAlive) {
    result = LaunchProjectile(gunXf, mgr, 6, CWeaponMP1::kPA_None, false,
                     rstl::optional_object< TLockedToken< CGenDescription > >(),
                     CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f), false) != nullptr;
  } else {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mTargetId))) {
      CVector3f pos = actor->GetTranslation();
      if (mTargetId == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
        pos = ProjectileInfo()->PredictInterceptPos(
            mgr, gunXf.GetTranslation(), GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f),
            *GameLogicMP1(mgr).GetPlayer(), true, dt);
      }
      CVector3f gunToPos = pos - gunXf.GetTranslation();
      float distance = gunToPos.Magnitude();
      gunToPos = gunToPos * (1.f / distance);
      const CVector3f elbow =
          GetCharacter()->GetTransform(mElbowSeg.GetId()).AsOrthonormalized().GetTranslation();
      const CVector3f wrist =
          GetCharacter()->GetTransform(mWristSeg.GetId()).AsOrthonormalized().GetTranslation();
      const float dot = CVector3f::Dot((wrist - elbow).AsNormalized(), gunToPos);
      if ((dot > 0.707f || (distance < 6.f && dot > 0.5f)) &&
          GameLogicMP1(mgr).LineOfSightTest(
              gunXf.GetTranslation(), pos,
              CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid),
                                                     CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough)),
              this) &&
          GameLogicMP1(mgr).LineOfSightTest(
              elbow, gunXf.GetTranslation(),
              CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid),
                                                     CMaterialListMP1(kMT_Player, kMT_ProjectilePassthrough)),
              this)) {
        pos += GetTransform().Rotate(mBurstFire.GetDistanceCompensatedError(distance, 6.f));
        CTransform4f shotXf = CTransform4f::LookAt(gunXf.GetTranslation(), pos,
                                                   CVector3f::skUpVector, 1.9073486e-06f);
        result = LaunchProjectile(shotXf, mgr, 6, CWeaponMP1::kPA_None, false,
                         rstl::optional_object< TLockedToken< CGenDescription > >(),
                         CObjectId::Invalid(), false, CVector3f(1.f, 1.f, 1.f), false) != nullptr;
      }
    }
  }
  if (result) {
    const CPASAnimParmData parms(pas::kAS_AdditiveReaction, CPASAnimParm::FromEnum(2));
    const rstl::pair< float, int > best = GetBodyCtrl()->FindBestAnimation(parms, Area()->Random());
    if (best.first > 0.f) {
      ModelData()->AnimationData()->AddAdditiveAnimation(best.second, 1.f, false, true);
    }
    NMP1AudioUtils::CSfxManager::AddEmitter(mPirateData.mSound_Projectile, *GetOwnerGOC(),
                                            mAudioEmitterId, gunXf, CVector3f::skZeroVector,
                                            true, false, 0x7f, 0);
  }
  const bool fired = result;
  return fired;
}

void CSpacePirateMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                      EUserEventType type, float dt) {
  switch (type) {
  case kUE_DeGenerate:
  case kUE_BecomeRagDoll:
    if (mOnlyAttackInRange || HealthInfo(mgr)->GetHP() <= 0.f) {
      SetFadeToDeath(false);
      mRagdollDelayTimer = Area()->Random().Float() * 0.05f + 0.001f;
    }
    break;
  case kUE_FadeOut:
    if (mShadowPirate) {
      mAlphaDelta = -0.8f;
      GameLogicMP1(mgr).GetActorModelParticles()->StartElectric(*this);
      mElectricParticleTimer = 1.f;
    }
    break;
  case kUE_ScreenShake:
    SendScriptMsgs(kSS_Play, mgr, kSM_None);
    break;
  case kUE_BeginAction:
    RemoveMaterial(kMT_Solid, mgr);
    mAllEnergyDrained = true;
    break;
  case kUE_EndAction:
    mCloseMelee = false;
    break;
  case kUE_IkLock:
    mSatUp = true;
    break;
  case kUE_IkRelease:
    break;
  default:
    CPatternedMP1::DoUserAnimEvent(mgr, node, type, dt);
    break;
  }
}

uchar CSpacePirateMP1::GetModelAlphau8(const CStateManager& mgr) const {
  uchar alpha = 255;
  if ((GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_XRay &&
       GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_Thermal) ||
      !IsAlive()) {
    if (!mShadowPirate) {
      alpha = static_cast< uchar >(int(mColor.GetAlpha() * 255.f));
    } else {
      alpha = static_cast< uchar >(int(mShadowPirateAlpha * 255.f));
    }
  }
  const uchar result = alpha;
  return result;
}

void CSpacePirateMP1::CalculateRenderBounds() {
  if (mRagDoll.get() && mRagDoll->IsPrimed()) {
    CAABox bounds = mRagDoll->GetRenderBounds();
    CVector3f margin = GetModelData()->GetScale() * 0.2f;
    SetRenderBounds(CAABox(bounds.GetMinPoint() - margin, bounds.GetMaxPoint() + margin));
  } else {
    CActorMP1::CalculateRenderBounds();
  }
}

void CSpacePirateMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  if (mRagDoll.get() && mRagDoll->IsPrimed()) {
    mRagDoll->PreRender(GetTranslation(), *ModelData());
  }
  if (!mRagDoll.get() || !mRagDoll->IsPrimed()) {
    const bool track = GetBodyCtrl()->GetBodyStateInfo().ApplyHeadTracking() && ApplyBoneTracking();
    mAimTracking.PreRender(mgr, *AnimationData(), track);
  }
  if (CSpacePirateGridAim* aim = static_cast< CSpacePirateGridAim* >(mGridAim.get())) {
    aim->Update(*Character(), aim->GetUpdateTime());
    aim->SetUpdateTime(0.f);
  }
  CPatternedMP1::PreRender(mgr, frustum);
  CModelFlagsMPT flags = GetModelFlags();
  if (mShadowPirate) {
    flags = flags.SetWriteZBufferBeforeRender(true, false);
  }
  SetModelFlags(flags);
}

void CSpacePirateMP1::Render(const CStateManager& mgr) const { CPatternedMP1::Render(mgr); }

CAABox CSpacePirateMP1::GetSortingBounds(const CStateManager& mgr) const {
  CAABox bounds = GetModelData()->GetBounds(GetTransform());
  CVector3f center = bounds.GetCenterPoint();
  CVector3f radius = (bounds.GetMaxPoint() - bounds.GetMinPoint()) * 0.25f;
  return CAABox(center - radius, center + radius);
}

bool CSpacePirateMP1::ShouldFrenzy(CStateManager& mgr) {
  bool reset = false;
  if (mPendingFrenzyChance) {
    mPendingFrenzyChance = false;
    if (Area()->Random().Next() % 100 < 25) {
      reset = true;
    }
  }
  if (!mChargePlayerList.empty()) {
    reset = true;
  }
  if (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    reset = true;
  }
  if (HealthInfo(mgr)->GetHP() < 0.3f * mInitialHP && Area()->Random().Next() % 100 < 60 &&
      mLowHealthFrenzyTimer < 0.5f) {
    reset = true;
  }
  if (reset) {
    mFrenzyFrames = Area()->Random().RangeI(2, 4);
  }
#ifdef REPRIMED
  if (PORT_SIXTIETHS == 0) {
    return mFrenzyFrames > 0;
  }
#endif
  return --mFrenzyFrames >= 0;
}

void CSpacePirateMP1::UpdateCloak(CStateManager& mgr, float dt) {
  if (mShadowPirate) {
    if (mAlive) {
      if (mCloakDelayTimer > 0.f) {
        mCloakDelayTimer -= dt;
        if (mCloakDelayTimer <= 0.f) {
          mAlphaDelta = -0.4f;
        }
      }
    } else {
      mMinCloakAlpha = 0.f;
      mMaxCloakAlpha = 1.f;
    }
    if (mElectricParticleTimer > 0.f) {
      mElectricParticleTimer -= dt;
      if (mElectricParticleTimer <= 0.f && !GetBodyCtrl()->IsElectrocuting()) {
        GameLogicMP1(mgr).GetActorModelParticles()->StopElectric(*this);
      }
    }
    if (GetBodyCtrl()->IsFrozen()) {
      mAlphaDelta = 2.f;
    }
    if (mAlphaDelta < 0.f && mColor.GetAlpha() < mMinCloakAlpha) {
      mColor.SetAlpha(mMinCloakAlpha);
      mAlphaDelta = 0.f;
      RemoveMaterial(kMT_Target, mgr);
    }
    if (mAlphaDelta > 0.f && mColor.GetAlpha() > mMaxCloakAlpha) {
      mColor.SetAlpha(mMaxCloakAlpha);
      AddMaterial(kMT_Target, mgr);
    }
    mShadowPirateAlpha = mColor.GetAlpha();
    if (xc2c_) {
      const float phase = close_enough(mShadowPirateAlpha, 1.f) ? 0.f : 1.f - mShadowPirateAlpha;
      if (const CSpacePirateMP1GOC* component = CSpacePirateMP1GOC::CastToPtr(GetOwnerGOC())) {
        NGOCIter::CLinkedComponentRange drivers = component->GetLinkedCloakMaterialVariableDrivers(mgr.GetObjectManager());
        for (auto it = drivers.begin(); it != drivers.end(); ++it) {
          if (const CMaterialVariableDriverMP1GOC* driver =
                  CMaterialVariableDriverMP1GOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(*it))) {
            const_cast< CMaterialVariableDriverMP1GOC* >(driver)->CMaterialVariableDriverMP1GOC::SetPhase(mgr, phase);
          }
        }
      }
      if (!mAlive && close_enough(mShadowPirateAlpha, 1.f)) {
        xc2c_ = false;
      }
    }
  }
}

void CSpacePirateMP1::ThinkShoot(CStateManager& mgr, float dt) {
  bool reset = true;
  const bool dead = !mAlive && !mRagDoll.get();
  const bool canShoot = GetBodyCtrl()->GetBodyStateInfo().GetCurrentState()->CanShoot() && mEnableAim && !mMelee &&
                        !mCeilingAmbush && !mStarted && !GetBodyCtrl()->IsElectrocuting();
  if ((dead || canShoot) &&
      mBurstFire.GetBurstType() != -1) {
    if (mAlive) {
      if (!mOnlyAttackInRange ||
          (GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation()).MagSquared() <
              mLeashRadius * mLeashRadius) {
        reset = false;
        mAttackRemTime -= dt;
        if (mAttackRemTime < 0.f) {
          const CTeamAiRoleMP1* role = CScriptTeamAiMgrMP1::GetTeamAiRole(mgr, mTeamAiMgrId, GetUniqueId());
          if (!role || role->GetTeamAiRole() == CTeamAiRoleMP1::kTAR_Projectile) {
            if (mTeamAiMgrId == kInvalidUniqueId ||
                CScriptTeamAiMgrMP1::StartAttack(CScriptTeamAiMgrMP1::kAT_Projectile, mgr, mTeamAiMgrId, GetUniqueId())) {
              if (ShouldFrenzy(mgr)) {
                mBurstFire.SetBurstType(2);
              }
              if (mSeated) {
                mBurstFire.SetBurstType(5);
              }
              if (!PlayerSpot(mgr, 0.f) && mBurstFire.GetBurstType() < 6) {
                mBurstFire.SetBurstType(mBurstFire.GetBurstType() + 6);
              }
              mBurstFire.Start(mgr, *this);
              mAttackRemTime = Area()->Random().Float() * mAttackTimeVariation + mAverageAttackTime;
              const CVector3f& fromPlayer =
                  (GetGunEyePos() - GameLogicMP1(mgr).GetPlayer()->GetAimPosition(mgr, 0.f))
                      .AsNormalized();
              const CVector3f& forward = GameLogicMP1(mgr).GetPlayer()->GetTransform().GetColumn(2);
              if (CVector3f::Dot(fromPlayer, forward) < 0.9f) {
                for (TMP1ObjectIterator< TListeningAiMP1List > it(
                         GameLogicMP1(mgr).GameObjectSmallList(kGOL_ListeningAi));
                     IMP1EntityBaseGOC* object = it.Next();) {
                  if (CSpacePirateMP1* pirate = TCastToPtr< CSpacePirateMP1 >(
                          *object->EntityMP1())) {
                    if (pirate != this && pirate->mEnableAim &&
                        pirate->GetAreaId() == GetAreaId()) {
                      mAttackRemTime += 0.2f;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    mBurstFire.Update(mgr, dt, *this);
    if (mBurstFire.ShouldFire()) {
      if (GameLogicMP1(mgr).GetPlayer()->IsSidewaysDashing() && Area()->Random().Float() < 0.5f) {
        mBurstFire.SetAvoidAccuracy(true);
      }
      FireProjectile(mgr, dt);
      mBurstFire.SetAvoidAccuracy(false);
      float variation = mPirateData.mNextShotTimeVariation;
      float average = mPirateData.mAverageNextShotTime;
      mBurstFire.SetTimeToNextShot(variation * (Area()->Random().Float() - 0.5f) + average);
    } else if (!mBurstFire.IsBurstSet()) {
      reset = true;
    }
  }
  if (reset) {
    SquadEndAttack(mgr);
  }
  SetTargetable(GetModelAlphau8(mgr) > 127);
}

void CSpacePirateMP1::GunTrack(CStateManager& mgr, float dt) {
  rstl::intrusive_ptr< CCharSolver > aim;
  if (mAlive && mEnableAim && !mInWallHang && !GetBodyCtrl()->IsFrozen() && !mMelee && (!mSeated || mSatUp) &&
      !mRagDoll.get() && !GetBodyCtrl()->IsElectrocuting() && !mEnableMeleeAttack && !mPrevInCineCam && !mHoldAim) {
    mAimDelayTimer = CMath::FastMax(0.f, mAimDelayTimer - dt);
    if (mAimDelayTimer == 0.f) {
      CChar* chr = Character();
      aim = chr->GetProcedural(CSpacePirateGridAim::skStaticName);
      if (aim.get() == nullptr) {
        aim = CSpacePirateGridAim::Create(chr);
        if (aim.get() != nullptr) {
          chr->AddProcedural(aim);
          BodyCtrl()->CommandMgr().SetAdditiveAimSolver(aim->GetName().GetHash());
        }
      }
      mGridAim = aim;
      BodyCtrl()->CommandMgr().DeliverCmd(CBCAdditiveAimCmdMP1());
      const CVector3f target = GetTargetPos(mgr, kPTO_Predicted);
      if (aim.get() != nullptr) {
        static_cast< CSpacePirateGridAim* >(aim.get())->SetAimWorldPosition(target);
      }
    }
  } else {
    aim = Character()->GetProcedural(CSpacePirateGridAim::skStaticName);
    if (!mMelee && mEnableAim) {
      BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_AdditiveIdle));
    }
  }
  if (aim.get() != nullptr) {
    static_cast< CSpacePirateGridAim* >(aim.get())->SetUpdateTime(dt);
  }
}

bool CSpacePirateMP1::IsVisible(const CStateManager& mgr) const { return GetModelAlphau8(mgr) > 127; }

void CSpacePirateMP1::SetupCollisionManager(CStateManager& mgr) {
  rstl::vector< SJointCollisionDescriptionMP1 > joints;
  joints.reserve(3);
  const CSegId spine = GetAnimationData()->GetLocatorSegId(rstl::string_l("Spine_2"));
  if (spine != CSegId()) {
    const SJointCollisionDescriptionMP1 joint =
        SJointCollisionDescriptionMP1::SphereCollision(spine, 1.f, rstl::string_l("body"), 100000.f);
    joints.push_back(joint);
  }
  const CSegId leftAnkle = GetAnimationData()->GetLocatorSegId(rstl::string_l("L_ankle"));
  if (leftAnkle != CSegId()) {
    const SJointCollisionDescriptionMP1 joint =
        SJointCollisionDescriptionMP1::SphereCollision(leftAnkle, 0.75f, rstl::string_l("lankle"), 100000.f);
    joints.push_back(joint);
  }
  const CSegId rightAnkle = GetAnimationData()->GetLocatorSegId(rstl::string_l("R_ankle"));
  if (rightAnkle != CSegId()) {
    const SJointCollisionDescriptionMP1 joint =
        SJointCollisionDescriptionMP1::SphereCollision(rightAnkle, 0.75f, rstl::string_l("rankle"), 100000.f);
    joints.push_back(joint);
  }
  const rstl::auto_ptr< CCollisionActorManagerMP1 > manager(
      NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), joints, GetActive()));
  xc24_ = CollisionManager().AddCollisionSet(manager, CCollisionActorManagerMP1::EUpdateOptions(0));
  CollisionManager().SetCollisionSetHealth(mgr, xc24_, *HealthInfo(mgr));
  CollisionManager().SetCollisionSetMaterialFilterExclude(
      mgr, xc24_, CMaterialListMP1(kMT_Player), CPatternedCollisionManagerMP1::EMaterialAdd(0));
  CollisionManager().SetCollisionSetVulnerability(mgr, xc24_, *GetDamageVulnerability());
  CMaterialFilterMP1 filter = GetMaterialFilter();
  filter.ExcludeList().Add(kMT_CollisionActor);
  SetMaterialFilter(mgr, filter);
  MaterialList().Add(kMT_ProjectilePassthrough);
  CollisionManager().SetCollisionSetIgnoreLineOfSightWhenExcludingSelf(mgr, xc24_, true);
}

void CSpacePirateMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (!GetBodyCtrl()->GetIsActive()) {
    BodyCtrl()->Activate(mgr);
  }
  bool inCineCam = GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera();
  if (inCineCam && !mPrevInCineCam) {
    IgnoreDockCollision(mgr);
  } else if (!inCineCam && mPrevInCineCam && !mRagdollNoAiCollision) {
    ObserveDockCollision(mgr);
  }
  mPrevInCineCam = inCineCam;
  float steeringSpeed = mSteeringDelayTimer ? 0.f : mSteeringSpeed;
  BodyCtrl()->CommandMgr().SetSteeringSpeedRange(steeringSpeed, steeringSpeed);
  mUnkTimer = CMath::FastMax(0.f, mUnkTimer - dt);
  if (mAlive) {
    mTimeSinceHitByPlayer += dt;
    mLowHealthFrenzyTimer += dt;
    if (mInProjectilePath) {
      mLowHealthFrenzyTimer = 0.f;
      mInProjectilePath = false;
    }
    if (mHitByPlayerProjectile) {
      mTimeSinceHitByPlayer = 0.f;
      mHitByPlayerProjectile = false;
    }
  }
  UpdateCloak(mgr, dt);
  if (!GetBodyCtrl()->IsFrozen()) {
    if (mAlive) {
      mSteeringDelayTimer = CMath::FastMax(0.f, mSteeringDelayTimer - dt);
      if (mNoPlayerLos) {
        mTimeNoPlayerLos += dt;
      } else {
        mTimeNoPlayerLos = 0.f;
      }
      mStrafeDelayTimer = CMath::FastMax(0.f, mStrafeDelayTimer - dt);
      mDodgeDelayTimer = CMath::FastMax(0.f, mDodgeDelayTimer - dt);
      CheckForProjectiles(mgr);
    }
    ThinkShoot(mgr, dt);
    GunTrack(mgr, dt);
  }
  if (mPendingAmbush) {
    mPendingAmbush = false;
    if (mCeilingAmbush) {
      BodyCtrl()->SetLocomotionType(pas::kLT_Internal6);
    } else {
      BodyCtrl()->SetLocomotionType(pas::kLT_Crouch);
    }
    mStateMachineState.SetState(mgr, *this, GetStateMachine(), rstl::string_l("Ambushing"));
  }
  if (mShadowPirate) {
    mDamageColor = CColor4f(0.f, 0.f, 0.f, 1.f);
  }
  bool noRagDoll = mRagDoll.get() == nullptr;
  if (noRagDoll || !mRagDoll->IsPrimed()) {
    CPatternedMP1::Think(dt, mgr);
    if (!GetBodyCtrl()->IsFrozen()) {
      mAimTracking.Update(dt);
    }
    CAudioManager::UpdateLeafEmitter(mAudioEmitterId.GetRaw(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(),
                                     GetCharacter()->GetTransform(mGunSeg.GetId()).AsOrthonormalized());
  } else {
    UpdateAlphaDelta(mgr, dt);
    UpdateShadow();
    UpdateHitDamageTime(dt);
    CAudioHandle handle = GetTrackedEmitterHandle();
    if (handle.IsValid()) {
      handle.SetTransform(GetAudioEmitterTransform());
    }
    if (mSoundHandle.IsValid()) {
      if (mSoundHandle.IsPlaying()) {
        mSoundHandle.SetTransform(GetAudioEmitterTransform());
      } else {
        mSoundHandle.SetNull();
      }
    }
  }
  if (!noRagDoll) {
    if (!mRagDoll->IsPrimed()) {
      mRagDoll->Prime(mgr, GetTransform(), *ModelData());
      CVector3f translation = GetTranslation();
      SetTransform(CTransform4f::skIdentity);
      SetTranslation(translation);
      BodyCtrl()->SetPlaybackRate(0.f);
      if (mFloatingCorpse) {
        mRagDoll->RS14_ClearVelocity();
        mRagDoll->SetGrowingFriction(true);
        mRagDoll->RS14_SetConstrainMovementToVerticalAxis(true);
      }
    } else {
      float waterTop = -3.4028235e+38f / 2.f;
      if (InFluidId() != kInvalidUniqueId) {
        if (const CScriptWaterMP1* water =
                TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(InFluidId()))) {
          if (water->GetActive()) {
            waterTop = water->GetTriggerBoundsWR().GetMaxPoint().GetY();
          }
        }
      }
      mRagDoll->Update(mgr, dt * GetDeathTimeScale(), waterTop);
      ModelData()->AnimationData()->AdvanceEffects(dt);
    }
    if (mRagDoll->IsOver() && !mRagDoll->WillContinueSmallMovements() && !GetFadeToDeath()) {
      SetFadeToDeath(true);
      mAlphaDelta = -1.f / 3.f;
      AddMaterial(kMT_ProjectilePassthrough, mgr);
      mAllEnergyDrained = true;
      SetPhysicsActive(mgr, false);
    }
  }
  if (mRagdollDelayTimer > 0.f) {
    mRagdollDelayTimer -= dt;
    if (mRagdollDelayTimer <= 0.f) {
      if (mRagDoll.get() == nullptr) {
        const rstl::intrusive_ptr< CCharSolver > solver =
            GetRagdollSolver(*AnimationData(), CSpacePirateRagdoll::skStaticName);
        mRagDoll = rstl::single_ptr< CPirateRagDollMP1 >(NEW CPirateRagDollMP1(
            solver, mgr, this, mPirateData.mSound_Impact,
            (mFloatingCorpse ? 3 : 0) | (mRagdollNoAiCollision ? 4 : 0)));
        RemoveMaterial(kMT_Orbit, kMT_Target, mgr);
      }
      mRagdollDelayTimer = 0.f;
    }
  }
}

const float CSpacePirateMP1::skGravityConstant = 50.f;
const float CSpacePirateMP1::skFluidGravityConstant = -3.f;
const float CSpacePirateMP1::skShotErrorCompensationRange = 6.f;
const float CSpacePirateMP1::skCloakMaxOpacityImpact = 0.5f;
const float CSpacePirateMP1::skCloakMaxOpacityAttack = 0.75f;
const int CPirateDataMP1::skMinProperties = 34;
const int CPirateDataMP1::skNumProperties = 36;

bool CSpacePirateMP1::IsListening() const { return true; }

CPathFindSearchAdapterMP1* CSpacePirateMP1::GetSearchPath() { return &mPathFindSearch; }

float CSpacePirateMP1::GetGravityConstant() const { return skGravityConstant; }

CProjectileInfoMP1* CSpacePirateMP1::ProjectileInfo() { return &mPirateData.mProjectile; }

void CSpacePirateMP1::SetFunctorsActive(CStateManager& mgr, bool p2) {}

bool CSpacePirateMP1::ShouldUseCollisionActorOwnerForResponseType() const { return true; }

EWeaponCollisionResponseTypes CSpacePirateMP1::GetCollisionResponseType(
    CStateManager& mgr, const CVector3f& pos, const CVector3f& dir, const CWeaponModeMP1& mode,
    int attributes) const {
  return static_cast< EWeaponCollisionResponseTypes >(0x18);
}

void CSpacePirateMP1::TouchedByOmegaPirate(CStateManager& mgr) {
  if (GetBodyCtrl()->IsFrozen()) {
    HealthInfo(mgr)->SetHP(mFrozenXDamageThreshold * -2.f);
    Death(mgr, GetTransform().GetColumn(2), kSS_DeathRattle);
  }
}

void CSpacePirateMP1::CollisionActorDamaged(CStateManager& mgr, uchar set, CCollisionActorMP1& actor,
                                            EScriptObjectMessage msg, TUniqueId sender,
                                            float magnitude, const CDamageInfoMP1& info, bool p8) {
  mHitByPlayerProjectile = true;
  if (!p8 && TCastToConstPtr< CPlayerMP1 >(
                 GameLogicMP1(mgr).GetObjectById(actor.Get_x480())) != nullptr) {
    AcceptCollisionActorDamage(mgr, actor, magnitude, info);
  }
  const float health = HealthInfo(mgr)->GetInitialHealth();
  actor.HealthInfo(mgr)->SetHP(health);
}

void CSpacePirateMP1::CollisionActorResistedOrReflectedDamage(CStateManager& mgr, uchar set,
                                                              CCollisionActorMP1& actor,
                                                              EScriptObjectMessage msg,
                                                              TUniqueId sender) {
  mHitByPlayerProjectile = true;
}
