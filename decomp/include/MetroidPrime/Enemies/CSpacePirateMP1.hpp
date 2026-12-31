#pragma once
#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAimTrackingMP1.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CBurstFireMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/list.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CPirateRagDollMP1;
struct SLdrSpacePirateMP1;

class CPirateDataMP1 {
  friend class CSpacePirateMP1;

public:
  CPirateDataMP1(const SLdrSpacePirateMP1& properties, const CObjectId& assets);

  static const int skMinProperties;
  static const int skNumProperties;

private:
  float mAggressionCheck;
  float mCoverCheck;
  float mSearchRadius;
  float mFallBackCheck;
  float mFallBackRadius;
  float mHearingRadius;
  uint mFlags; // the first bits of CSpacePirateMP1, without 0x100 and 0x800
  bool x1c_;
  CProjectileInfoMP1 mProjectile;
  CObjectId mSound_Projectile;
  CDamageInfoMP1 mBladeDamage;
  float mKneelAttackChance;
  CProjectileInfoMP1 mKneelAttackShot;
  float mDodgeCheck;
  CObjectId mSound_Impact;
  float mAverageNextShotTime;
  float mNextShotTimeVariation;
  CObjectId mSound_Alert;
  float mGunTrackDelay;
  int mFirstBurstCount;
  float mCloakOpacity;
  float mMaxCloakOpacity;
  float mDodgeDelayTimeMin;
  float mDodgeDelayTimeMax;
  CObjectId mSound_Hurled;
  CObjectId mSound_Death;
  float x15c_;
  float mAvoidDistance;
};
CHECK_SIZEOF(CPirateDataMP1, 0x168);

class CSpacePirateMP1 : public CPatternedMP1 {
public:
  enum EPlayerTargetingOption { kPTO_Player, kPTO_Predicted }; // the names are guesses

  CSpacePirateMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                  const CActorParametersMP1& aParams, const CPatternedInfoMP1& pInfo,
                  const SLdrSpacePirateMP1& p6);
  ~CSpacePirateMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  bool ShouldUseCollisionActorOwnerForResponseType() const override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& dir, EScriptObjectState state) override;
  void KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  bool IsListening() const override;
  bool Listen(const CVector3f& pos, EListenNoiseType type) override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetCover(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Halt(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Run(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void JumpBack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void DoubleSnap(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Shuffle(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Skid(CStateManager& mgr, EStateMsg msg, float dt) override;
  void CoverAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float dt) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Flee(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Jump(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Approach(CStateManager& mgr, EStateMsg msg, float dt) override;
  void WallHang(CStateManager& mgr, EStateMsg msg, float dt) override;
  void WallDetach(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Bounce(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Ambushing(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool OffLine(CStateManager& mgr, float arg) override;
  bool Attacked(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool PatternOver(CStateManager& mgr, float arg) override;
  bool PatternShagged(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldJumpBack(CStateManager& mgr, float arg) override;
  bool Stuck(CStateManager& mgr, float arg) override;
  bool Landed(CStateManager& mgr, float arg) override;
  bool HearShot(CStateManager& mgr, float arg) override;
  bool HearPlayer(CStateManager& mgr, float arg) override;
  bool CoverCheck(CStateManager& mgr, float arg) override;
  bool CoverFind(CStateManager& mgr, float arg) override;
  bool CoverBlown(CStateManager& mgr, float arg) override;
  bool CoverNearlyBlown(CStateManager& mgr, float arg) override;
  bool CoveringFire(CStateManager& mgr, float arg) override;
  bool LineOfSight(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool ShouldDodge(CStateManager& mgr, float arg) override;
  bool ShouldRetreat(CStateManager& mgr, float arg) override;
  bool ShouldCrouch(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  bool HasTargetingPoint(CStateManager& mgr, float arg) override;
  bool ShouldWallHang(CStateManager& mgr, float arg) override;
  bool StartAttack(CStateManager& mgr, float arg) override;
  bool BreakAttack(CStateManager& mgr, float arg) override;
  bool ShouldStrafe(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;
  bool LostInterest(CStateManager& mgr, float arg) override;
  bool BounceFind(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  uchar GetModelAlphau8(const CStateManager& mgr) const override;
  float GetGravityConstant() const override;
  CProjectileInfoMP1* ProjectileInfo() override;
  void CollisionActorDamaged(CStateManager& mgr, uchar set, CCollisionActorMP1& actor,
                             EScriptObjectMessage msg, TUniqueId sender, float magnitude,
                             const CDamageInfoMP1& info, bool p8) override;
  void CollisionActorResistedOrReflectedDamage(CStateManager& mgr, uchar set,
                                               CCollisionActorMP1& actor, EScriptObjectMessage msg,
                                               TUniqueId sender) override;

  void SetFunctorsActive(CStateManager& mgr, bool p2);
  void SquadAdd(CStateManager& mgr);
  void SetupCollisionManager(CStateManager& mgr);
  void SetEyeState(CStateManager& mgr, bool p2);
  void SetVelocityForJump(CStateManager& mgr);
  void SquadRemove(CStateManager& mgr);
  bool IsVisible(const CStateManager& mgr) const;
  void SetAttackTarget(TUniqueId id);
  bool AttachActorToPirate(TUniqueId id);
  void DetachActorFromPirate();
  void SquadEndAttack(CStateManager& mgr);
  void CheckForProjectiles(CStateManager& mgr);
  bool LineOfSightTest(CStateManager& mgr, const CVector3f& eyePos, const CVector3f& targetPos,
                       const CMaterialListMP1& excludeList);
  void UpdateCantSeePlayer(CStateManager& mgr);
  void UpdatePlayerHasntMoved(CStateManager& mgr, float p2);
  void AvoidActors(CStateManager& mgr);
  bool MovementTest(CStateManager& mgr, const CVector3f& p2, float p3);
  pas::EStepDirection GetDodgeDirection(CStateManager& mgr, float p2);
  void CheckBlade(CStateManager& mgr);
  CVector3f GetTargetPos(CStateManager& mgr, CSpacePirateMP1::EPlayerTargetingOption p2);
  void IgnoreDockCollision(CStateManager& mgr);
  void ObserveDockCollision(CStateManager& mgr);
  void TryCover(CStateManager& mgr, int p2);
  void TryWallHang(CStateManager& mgr, int p2);
  void UpdateLeash(float p1);
  void TryRoll(CStateManager& mgr, int p2);
  void TryFall(CStateManager& mgr, int p2);
  bool FireProjectile(CStateManager& mgr, float dt);
  bool ShouldFrenzy(CStateManager& mgr);
  void UpdateCloak(CStateManager& mgr, float dt);
  void ThinkShoot(CStateManager& mgr, float p2);
  void GunTrack(CStateManager& mgr, float p2);
  void TouchedByOmegaPirate(CStateManager& mgr);

  friend class CPirateRagDollMP1;

public:
  float GetFloatingGravityConstant() const { return skFluidGravityConstant; }
  bool GetEnableAim() const { return mEnableAim; }
  bool AllEnergyDrained() const { return mAllEnergyDrained; }
  TUniqueId GetAttachedActor() const { return mAttachedActor; }
  bool IsTrooper() const { return mTrooper; }

private:
  static const float skGravityConstant;
  static const float skFluidGravityConstant;
  static const float skShotErrorCompensationRange;
  static const float skCloakMaxOpacityImpact;
  static const float skCloakMaxOpacityAttack;
  static const rstl::string skOneEyeName;
  static const rstl::string skTwoEyesName;
  static const SBurst skBurstsQuick[];
  static const SBurst skBurstsStandard[];
  static const SBurst skBurstsFrenzied[];
  static const SBurst skBurstsJumping[];
  static const SBurst skBurstsInjured[];
  static const SBurst skBurstsSeated[];
  static const SBurst skBurstsQuickOOV[];
  static const SBurst skBurstsStandardOOV[];
  static const SBurst skBurstsFrenziedOOV[];
  static const SBurst skBurstsJumpingOOV[];
  static const SBurst skBurstsInjuredOOV[];
  static const SBurst skBurstsSeatedOOV[];
  static const SBurst* skBursts[];
  static rstl::list< TUniqueId > mChargePlayerList;

  CPirateDataMP1 mPirateData;

  bool mPendingAmbush : 1;
  bool mCeilingAmbush : 1;
  bool mNonAggressive : 1;
  bool mMelee : 1;
  bool mNoShuffleCloseCheck : 1;
  bool mOnlyAttackInRange : 1;
  bool x634_6_ : 1;
  bool mNoKnockbackImpulseReset : 1;
  bool mNoMeleeAttack : 1;
  bool mBreakAttack : 1;
  bool mSeated : 1;
  bool mShadowPirate : 1;
  bool mAlertBeforeCloak : 1;
  bool mNoBreakDodge : 1;
  bool mFloatingCorpse : 1;
  bool mRagdollNoAiCollision : 1;
  bool mTrooper : 1;
  bool mHearNoise : 1;
  bool mEnableMeleeAttack : 1;
  bool x636_3_ : 1;
  bool x636_4_ : 1;
  bool mEnableRetreat : 1;
  bool mShuffleClose : 1;
  bool mInAttackState : 1;
  bool mEnablePatrol : 1;
  bool mEnableAim : 1;
  bool mHearPlayerFire : 1;
  bool mInProjectilePath : 1;
  bool mNoPlayerLos : 1;
  bool mInWallHang : 1;
  bool mJumpVelSet : 1;
  bool mPrevInCineCam : 1;
  bool mPendingFrenzyChance : 1;
  bool mAppliedBladeDamage : 1;
  bool mAlwaysAggressive : 1;
  bool mCoverCheck : 1;
  bool mEnableDodge : 1;
  bool mNoPlayerDodge : 1;
  bool mAllEnergyDrained : 1;
  bool mMayStartAttack : 1;
  bool x639_0_ : 1;
  bool mUseJumpBackJump : 1;
  bool mStarted : 1;
  bool mInRange : 1;
  bool mSatUp : 1;
  bool mEnableBreakDodge : 1;
  bool mCloseMelee : 1;
  bool mSentAttackMsg : 1;
  bool mNormalDodge : 1;
  bool mHoldAim : 1; // in the states in which the gun isn't aimed; the name is a guess

  int mFrenzyFrames;
  TUniqueId mCoverPoint;
  TUniqueId mPreviousCoverPoint;
  float mSteeringSpeed;
  CVector3f mTargetDelta;
  CVector3f mCoverPointRearDir;
  CPathFindSearchAdapterMP1 mPathFindSearch;
  float mUnkTimer;
  float mSteeringDelayTimer;
  int xa98_;
  float mInitialHP;
  float mCoverRange;
  CSegId mHeadSeg;
  int xaa8_; // 0 to 5, by chance
  pas::ETauntType mTaunt;
  CAimTrackingMP1 mAimTracking;
  pas::ECoverDirection mCoverDir;
  int xacc_;
  float mIntoJumpDist;
  float mEyeHeight;
  float mTimeNoPlayerLos;
  int mCantSeePlayerCycleCounter;
  TUniqueId mAttachedActor;
  CSegId mGunSeg;
  CSegId mElbowSeg;
  CSegId mWristSeg;
  CSegId mSwooshSeg;
  float mAttackRemTime;
  TUniqueId mTargetId;
  CBurstFireMP1 mBurstFire;
  float mJumpHeight;
  CVector3f mPatrolDestPos;
  pas::EStepDirection mSkidDir;
  float mStrafeDelayTimer;
  pas::ESeverity mMeleeSeverity;
  TUniqueId mJumpPoint;
  pas::EStepDirection mDodgeDir;
  float mDodgeDist;
  float mBreakDodgeDist;
  float mTimeSinceHitByPlayer;
  float mLowHealthFrenzyTimer;
  float mRagdollDelayTimer;
  rstl::single_ptr< CPirateRagDollMP1 > mRagDoll;
  float mCloakDelayTimer;
  float mElectricParticleTimer;
  float mShadowPirateAlpha;
  float mMinCloakAlpha;
  float mMaxCloakAlpha;
  float mDodgeDelayTimer;
  float mAimDelayTimer;
  rstl::intrusive_ptr< CCharSolver > mGridAim;
  TUniqueId mTeamAiMgrId;
  CVector2f mHeldPosition;
  float mHoldPositionTime;
  float mLeashTimer;
  uchar xc24_;
  TUniqueId mAudioEmitterId;
  bool xc2c_;
  bool xc2d_;
  CMaterialFilterMP1 mSavedMaterialFilter; // what it was at the start; the name is a guess
  CAudioHandle mSoundHandle;

  friend struct SSpacePirateMP1Layout;
};
CHECK_SIZEOF(CSpacePirateMP1, 0xc80);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SSpacePirateMP1Layout {
  CHECK_OFFSETOF(CSpacePirateMP1, mPirateData, 0x7f0);
  CHECK_OFFSETOF(CSpacePirateMP1, mFrenzyFrames, 0x960);
  CHECK_OFFSETOF(CSpacePirateMP1, mPathFindSearch, 0x988);
  CHECK_OFFSETOF(CSpacePirateMP1, mHeadSeg, 0xaa4);
  CHECK_OFFSETOF(CSpacePirateMP1, mAimTracking, 0xab0);
  CHECK_OFFSETOF(CSpacePirateMP1, mAttachedActor, 0xae0);
  CHECK_OFFSETOF(CSpacePirateMP1, mBurstFire, 0xb00);
  CHECK_OFFSETOF(CSpacePirateMP1, mJumpPoint, 0xbc4);
  CHECK_OFFSETOF(CSpacePirateMP1, mRagDoll, 0xbe0);
  CHECK_OFFSETOF(CSpacePirateMP1, mGridAim, 0xc08);
  CHECK_OFFSETOF(CSpacePirateMP1, mAudioEmitterId, 0xc28);
  CHECK_OFFSETOF(CSpacePirateMP1, mSoundHandle, 0xc48);
};
#pragma clang diagnostic pop
