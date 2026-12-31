#pragma once

#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionManagerMP1.hpp"
#include "MetroidPrime/Enemies/CStateMachineMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCollidableObject;
class CCollisionActorMP1;
class CElectricDescription;
class CEnergyProjectileMP1;
class CGenDescription;
class CPASAnimParmData;
class CPathFindSearchAdapterMP1;
class CPlayerMP1;
class CPatternedInfoMP1;
class CProjectileInfoMP1;
class CScriptCoverPointMP1;
class CScriptWaypointMP1;

// Which class an enemy is. The numbers and names are the GameCube game's.
enum EPatternedAIMP1 {
  kPA_AtomicAlpha = 0,
  kPA_AtomicBeta = 1,
  kPA_Babygoth = 2,
  kPA_Beetle = 3,
  kPA_BloodFlower = 4,
  kPA_Burrower = 5,
  kPA_ChozoGhost = 6,
  kPA_Drone = 7,
  kPA_ElitePirate = 8,
  kPA_EyeBall = 9,
  kPA_FireFlea = 10,
  kPA_Flaahgra = 11,
  kPA_FlaahgraTentacle = 12,
  kPA_FlickerBat = 13,
  kPA_FlyingPirate = 14,
  kPA_IceSheegoth = 15,
  kPA_JellyZap = 16,
  kPA_Magdolite = 17,
  kPA_Metaree = 18,
  kPA_Metroid = 19,
  kPA_MetroidBeta = 20,
  kPA_MetroidPrime = 21,
  kPA_MetroidPrimeStage2 = 22,
  kPA_NewIntroBoss = 23,
  kPA_Parasite = 24,
  kPA_PuddleSpore = 27,
  kPA_PuddleToadGamma = 28,
  kPA_Puffer = 29,
  kPA_Ridley = 30,
  kPA_Ripper = 31,
  kPA_Seedling = 32,
  kPA_SpacePirate = 34,
  kPA_SpankWeed = 35,
  kPA_PhazonHealingNodule = 35, // the same as the one before
  kPA_Thardus = 36,
  kPA_ThardusRockProjectile = 37,
  kPA_Tryclops = 38,
  kPA_WarWasp = 39,
  kPA_EnergyBall = 40
};

// What all enemies share: they follow waypoints, attack patterns or paths, get hurt, burned,
// frozen and shocked, and die.
class CPatternedMP1 : public CAiMP1 {
public:
  // These are the GameCube game's, too.
  enum EFlavorType { kFT_Zero, kFT_One, kFT_Two };
  enum EMovementType { kMT_Ground, kMT_Flyer };
  enum EColliderType { kCT_Zero, kCT_One };
  enum EPatrolState { kPS_Invalid = -1, kPS_Patrol, kPS_Pause, kPS_Done };
  enum EBehavior { kB_Zero };
  enum EBehaviorOrient { kBO_MoveDir, kBO_Constant, kBO_Destination, kBO_Three };
  enum EBehaviorModifiers { kBM_Zero };
  enum EAnimState { kAS_Invalid = -1, kAS_NotReady, kAS_Ready, kAS_Repeat, kAS_Over };
  enum EPatternTranslate {
    kPT_RelativeStart,
    kPT_RelativePlayerStart,
    kPT_RelativePlayer,
    kPT_Absolute
  };
  enum EPatternOrient {
    kPO_StartToPlayer,
    kPO_StartToPlayerStart,
    kPO_ReversePlayerForward,
    kPO_Forward
  };
  enum EPatternFit { kPF_Zero, kPF_One };
  enum EMoveState { kMS_Zero, kMS_One, kMS_Two, kMS_Three, kMS_Four };
  // New: whether dying also plays the death sound.
  enum EPlaySound { kPS_No, kPS_Yes };

  class CPatternNode {
  public:
    inline CPatternNode(const CVector3f& pos, const CVector3f& forward, float speed, uint behavior,
                        uint behaviorOrient, uint behaviorModifiers, uint animation)
    : mPos(pos)
    , mForward(forward)
    , mSpeed(speed)
    , mBehavior(behavior)
    , mBehaviorOrient(behaviorOrient)
    , mBehaviorModifiers(behaviorModifiers)
    , mAnimation(animation) {}

    inline const CVector3f& GetPos() const { return mPos; }
    inline const CVector3f& GetForward() const { return mForward; }
    inline float GetSpeed() const { return mSpeed; }
    inline uchar GetBehavior() const { return mBehavior; }
    inline uchar GetBehaviorOrient() const { return mBehaviorOrient; }
    inline ushort GetBehaviorModifiers() const { return mBehaviorModifiers; }

  private:
    CVector3f mPos;
    CVector3f mForward;
    float mSpeed;
    uchar mBehavior;
    uchar mBehaviorOrient;
    ushort mBehaviorModifiers;
    uint mAnimation;
  };

  typedef void (CPatternedMP1::*FTryCommand)(CStateManager& mgr, int arg);

  CPatternedMP1(EPatternedAIMP1 character, EFlavorType flavor, const CEntityInfoMP1& info,
                const CTransform4f& xf, const CModelDataMP1& model, const CPatternedInfoMP1& pinfo,
                EMovementType movement, EColliderType collider,
                CBodyStateInfoMP1::EBodyType bodyType, const CActorParametersMP1& params,
                CKnockBackMgrMP1::ECreatureSize size);
  ~CPatternedMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  bool IsFrozen() const override;
  void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                    CStateManager& mgr) override;

  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void KnockBack(const CVector3f& backVec, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void TakeDamage(const CVector3f& direction, float magnitude) override;

  // States.
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void FollowPattern(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Start(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPlayer(CStateManager& mgr, EStateMsg msg, float arg) override;

  // Triggers.
  bool Leash(CStateManager& mgr, float arg) override;
  bool OffLine(CStateManager& mgr, float arg) override;
  bool Attacked(CStateManager& mgr, float arg) override;
  bool PathShagged(CStateManager& mgr, float arg) override;
  bool PathOver(CStateManager& mgr, float arg) override;
  bool PathFound(CStateManager& mgr, float arg) override;
  bool TooClose(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool InMaxRange(CStateManager& mgr, float arg) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool PlayerSpot(CStateManager& mgr, float arg) override;
  bool PatternOver(CStateManager& mgr, float arg) override;
  bool PatternShagged(CStateManager& mgr, float arg) override;
  bool HasAttackPattern(CStateManager& mgr, float arg) override;
  bool HasPatrolPath(CStateManager& mgr, float arg) override;
  bool HasRetreatPattern(CStateManager& mgr, float arg) override;
  bool Delay(CStateManager& mgr, float arg) override;
  bool RandomDelay(CStateManager& mgr, float arg) override;
  bool FixedDelay(CStateManager& mgr, float arg) override;
  bool Default(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool Stuck(CStateManager& mgr, float arg) override;
  bool NoPathNodes(CStateManager& mgr, float arg) override;
  bool Landed(CStateManager& mgr, float arg) override;
  bool PatrolPathOver(CStateManager& mgr, float arg) override;
  bool CodeTrigger(CStateManager& mgr, float arg) override;
  bool Random(CStateManager& mgr, float arg) override;
  bool FixedRandom(CStateManager& mgr, float arg) override;

  virtual bool ShouldStep() const; // knock back, when it is frozen
  virtual void MassiveDeath(CStateManager& mgr, EPlaySound playSound);
  virtual bool ShouldDeleteOnMassiveFrozenDeath() const;
  virtual void MassiveFrozenDeath(CStateManager& mgr);
  virtual CTransform4f GetIceXDamageParticlesTransform() const;
  virtual void Burn(CStateManager& mgr, float duration, float damage);
  virtual void Shock(CStateManager& mgr, float duration, float damage);
  virtual void ThinkAboutMove(CStateManager& mgr, float dt);
  virtual CPathFindSearchAdapterMP1* GetSearchPath();
  virtual CDamageInfoMP1 GetContactDamage() const;
  virtual uchar GetModelAlphau8(const CStateManager& mgr) const;
  virtual bool IsOnGround() const;
  virtual float GetGravityConstant() const;
  virtual CProjectileInfoMP1* ProjectileInfo();
  virtual CVector3f GetContactKnockBackDir(const CStateManager& mgr, const CPlayerMP1& player,
                                           bool) const;
  // What its collision actors (mCollisionManager's) tell it; the number is their set's.
  virtual void CollisionActorDamaged(CStateManager& mgr, uchar set, CCollisionActorMP1& actor,
                                     EScriptObjectMessage msg, TUniqueId sender, float magnitude,
                                     const CDamageInfoMP1& info, bool);
  virtual void CollisionActorCollided(CStateManager& mgr, uchar set, CCollisionActorMP1& actor,
                                      EScriptObjectMessage msg, TUniqueId sender);
  virtual void CollisionActorResistedOrReflectedDamage(CStateManager& mgr, uchar set,
                                                       CCollisionActorMP1& actor,
                                                       EScriptObjectMessage msg, TUniqueId sender);
  virtual void PhazeOut(CStateManager& mgr);
  virtual const rstl::optional_object< TCachedToken< CGenDescription > >& GetGibParticles() const;

  // Commands to the body, for states: each asks for its animation state until it plays, then
  // waits for the end.
  void TryCommand(CStateManager& mgr, int state, FTryCommand command, int arg);
  void TryProjectileAttack(CStateManager& mgr, int arg);
  void TryMeleeAttack(CStateManager& mgr, int arg);
  void TryMeleeAttackAlign(CStateManager& mgr, int arg);
  void TryStep(CStateManager& mgr, int arg);
  void TryDodge(CStateManager& mgr, int arg);
  void TryCombatStep(CStateManager& mgr, int arg);
  void TryGenerate(CStateManager& mgr, int arg);
  void TryGenerateActivate(CStateManager& mgr, int arg);
  void TryJump(CStateManager& mgr, int arg);
  void TrySlide(CStateManager& mgr, int arg);
  void TryTaunt(CStateManager& mgr, int arg);
  void TryFlinch(CStateManager& mgr, int arg);
  void TryHurl(CStateManager& mgr, int arg);
  void TryGetUp(CStateManager& mgr, int arg);
  void TryTurn(CStateManager& mgr, int arg);
  void TryLoopedReaction(CStateManager& mgr, int arg);
  void TryLoopedHitReaction(CStateManager& mgr, int arg);
  void TryKnockBack(CStateManager& mgr, int arg);
  pas::EStepDirection FindBestStepDirection(const CVector3f& dir) const;

  TUniqueId GetConnectedObject(CStateManager& mgr, EScriptObjectState state,
                               EScriptObjectMessage msg); // one of them, by chance
  void UpdateDest(CStateManager& mgr);
  void ApproachDest(CStateManager& mgr);
  void SetupPattern(CStateManager& mgr);
  bool IsPatternObstructed(CStateManager& mgr, const CVector3f& from, const CVector3f& to) const;
  void UpdatePatternDestPos(CStateManager& mgr);
  void UpdateActorKeyframe(CStateManager& mgr) const;
  CVector3f FindPatternDir(CStateManager& mgr);
  CQuaternion FindPatternRotation(const CVector3f& dir) const;
  rstl::pair< CScriptWaypointMP1*, CScriptWaypointMP1* > GetDestWaypoints(CStateManager& mgr) const;
  EScriptObjectState GetDesiredAttackState(CStateManager& mgr) const;

  void SetupBodyController(CBodyStateInfoMP1::EBodyType bodyType);
  void SetShadowStrength(float strength);
  const CBodyControllerMP1* GetBodyCtrl() const;
  CBodyControllerMP1* BodyCtrl() const;
  void SetFunctorsActive(CStateManager& mgr, bool active);
  void UpdateRadarVisibility(CStateManager& mgr);
  void SetDestPos(const CVector3f& pos);
  CVector3f GetGunEyePos() const;
  bool ApplyBoneTracking() const;
  const CColor4f& GetDefaultDamageColor() const;
  const CColor4f& GetDefaultHitsWithoutDamageColor() const;
  float GetAnimationDistance(const CPASAnimParmData& parms) const;
  void SetupPlayerCollision(CStateManager& mgr, bool collide);
  CScriptCoverPointMP1* GetCoverPoint(CStateManager& mgr, TUniqueId id) const;
  void ReleaseCoverPoint(CStateManager& mgr, TUniqueId& id) const;
  void SetCoverPoint(CScriptCoverPointMP1* point, TUniqueId& id) const;
  CTransform4f GetLctrTransform(const CSegId& id) const;
  CTransform4f GetLctrTransform(const CInt32POINodeMP1& node) const;
  CTransform4f GetLctrTransform(const rstl::string& name) const;
  void CreateXDamageParticles(CStateManager& mgr);
  CTransform4f GetXDamageParticlesTransform() const;
  void CreateIceXDamageParticles(CStateManager& mgr);
  void DeathDelete(CStateManager& mgr);
  void Freeze(CStateManager& mgr, const CVector3f& pos, CUnitVector3f dir, float frozenDur);
  void UpdateAlphaDelta(CStateManager& mgr, float dt);
  void UpdateShadow();
  void UpdateHitDamageTime(float dt);
  void SetPatternedHot(bool hot);
  float GetDeathTimeScale() const;
  CEnergyProjectileMP1*
  LaunchProjectile(const CTransform4f& xf, CStateManager& mgr, int maxAllowed, uint attributes,
                   bool playerHoming,
                   const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
                   CObjectId visorSfx, bool sendCollideMsg, const CVector3f& scale, bool);
  void TrySetupModernPathFindSearch(CStateManager& mgr);
  void TrySetupModernPathFindSearch(CStateManager& mgr, CPathFindSearchAdapterMP1& search);
  void EnableDualRenderMode();
  void AcceptCollisionActorDamage(CStateManager& mgr, CCollisionActorMP1& actor, float magnitude,
                                  const CDamageInfoMP1& info) const;

  // The names are the GameCube game's.
  inline EPatrolState GetPatrolState() const { return mPatrolState; }
  inline TUniqueId GetDestObj() const { return mDestObj; }
  inline float GetAverageAttackTime() const { return mAverageAttackTime; }
  inline float GetAttackTimeVariation() const { return mAttackTimeVariation; }
  inline bool GetVerticalMovement() const { return mVerticalMovement; }
  inline void SetVerticalMovement(bool vertical) { mVerticalMovement = vertical; }
  inline bool IsEnergyAttractor() const { return mEnergyAttractor; }
  inline bool IsInCollision() const { return mSolidCollision; }
  inline EAnimState GetAnimationState() const { return mAnimState; }
  inline void SetAnimationState(EAnimState state) { mAnimState = state; }
  inline float GetStateMachineTime() const { return mStateMachineState.GetTime(); }
  inline CStateMachineStateMP1& StateMachineState() { return mStateMachineState; }
  inline const CStateMachineStateMP1& GetStateMachineState() const { return mStateMachineState; }
  inline EPatternedAIMP1 GetCharacterType() const { return mCharacterType; }
  inline float GetDetectionRange() const { return mDetectionRange; }
  inline float GetLeashRadius() const { return mLeashRadius; }
  inline float GetPlayerLeashRadius() const { return mPlayerLeashRadius; }
  inline float GetPlayerLeashTime() const { return mPlayerLeashTime; }
  inline EFlavorType GetFlavorType() const { return mFlavor; }
  inline bool IsAlive() const { return mAlive; }
  inline bool GetWasHit() const { return mHitByPlayerProjectile; }
  inline void SetWasHit(bool hit) { mHitByPlayerProjectile = hit; }
  inline void SetPendingDeath(bool pending) { mPendingDeath = pending; }
  inline bool GetFadeToDeath() const { return mFadeToDeath; }
  inline void SetFadeToDeath(bool fade) { mFadeToDeath = fade; }
  inline bool IsMakingBigStrike() const { return mMakingBigStrike; }
  inline float GetXDamageThreshold() const { return mXDamageThreshold; }
  inline float GetDamageDuration() const { return mDamageDur; }
  inline float GetFreezeDuration() const { return mFreezeDur; }
  inline void SetBaseDamageMag(float magnitude) { mBaseDamageMag = magnitude; }
  inline CKnockBackMgrMP1& KnockBackCtrl() { return mKnockBackMgr; }
  inline const CKnockBackMgrMP1& GetKnockBackCtrl() const { return mKnockBackMgr; }
  inline CPatternedCollisionManagerMP1& CollisionManager() { return mCollisionManager; }
  inline CVector3f& MoveVector() { return mMoveVec; }
  inline const CVector3f& GetMoveVector() const { return mMoveVec; }
  inline void SetMoveVector(const CVector3f& vec) { mMoveVec = vec; }

  static const float skDamageHitTime;
  static const float skActorApproachDistance;
  static const float skPercentFrozenForIceXDamage;
  static const float skBurnOutTime;
  static const float skMinDeathTimeScale;

protected:
  EPatrolState mPatrolState;
  TUniqueId mDestObj;
  CVector3f mDestPos;
  CVector3f mReflectedDestPos;
  float mWaypointPauseRemTime;
  float mMinAttackRange;
  float mMaxAttackRange;
  float mAverageAttackTime;
  float mAttackTimeVariation;
  EBehaviorOrient mBehaviorOrient;
  CVector3f mMoveVec;
  CVector3f mFaceVec;
  bool mInPosition : 1;
  bool mVerticalMovement : 1;
  bool mSolidCollision : 1;
  bool mOnGround : 1;
  bool mPrevOnGround : 1;
  bool mNoPatternShagging : 1;
  bool mLookAtDeathDir : 1;
  bool mEnergyAttractor : 1;
  bool x491_0_ : 1;
  bool x491_1_ : 1; // draws with one more flag
  bool x491_2_ : 1; // for CModelDataMP1::RenderAshy()
  uchar mAshType;   // an NCustomRender::EAshType
  EAnimState mAnimState;
  CStateMachineStateMP1 mStateMachineState;
  EPatternedAIMP1 mCharacterType;
  CVector3f mPatternStartPos;
  CVector3f mPatternStartPlayerPos;
  CVector3f mDestWPDelta;
  EPatternTranslate mPatternTranslate;
  EPatternOrient mPatternOrient;
  EPatternFit mPatternFit;
  EBehavior mBehavior;
  EBehaviorModifiers mBehaviorModifiers;
  int mAnim;
  rstl::vector< CPatternNode > mPatterns;
  int mCurPattern;
  CVector3f mLatestLeashPosition;
  TUniqueId mLastPatrolDest;
  float mMoveSpeed;
  float mSpeed;
  float mTurnSpeed;
  float mDetectionRange;
  float mDetectionHeightRange;
  float mDetectionAngle; // its cosine
  float mLeashRadius;
  float mPlayerLeashRadius;
  float mPlayerLeashTime;
  float mCurPlayerLeashTime;
  float mXDamageThreshold;
  float mFrozenXDamageThreshold;
  float mXDamageDelay;
  float mLastHP;
  float mAlphaDelta;
  float mPendingFireDamage;
  float mPendingShockDamage;
  float mBurnThinkRateTimer;
  EMoveState mMoveState;
  EFlavorType mFlavor;
  uint mHitByPlayerProjectile : 1;
  uint mAlive : 1;
  uint x574_2_ : 1;
  uint mFadeToDeath : 1;
  uint mPendingMassiveDeath : 1;
  uint mPendingMassiveFrozenDeath : 1;
  uint mPatternShagged : 1;
  uint mIsFlyer : 1;
  uint mPathOverCount : 2;
  uint mDisableMove : 1;
  uint mPhazingOut : 1;
  uint mBurning : 1;
  uint mLaggedBurnDeath : 1;
  uint mPendingDeath : 1;
  uint mNextPendingShock : 1;
  uint mPendingShock : 1;
  uint mLostMassiveFrozenHP : 1;
  uint mDieIf80PercFrozen : 1;
  uint mNoXrayModel : 1;
  uint mMakingBigStrike : 1;
  uint mDrawParticles : 1;
  uint mUpdateThermalFrozenState : 1;
  uint mThawed : 1;
  uint mKeepThermalVisorState : 1;
  uint mEnableStateMachine : 1;
  uint mStateControlledMassiveDeath : 1;
  uint mJumpInLoop : 1; // the pattern info's
  uint mUpdateRadarVisibility : 1;
  uint mIgnoreLooping : 1; // for the body controller, when it is activated
  CDamageInfoMP1 mContactDamage;
  float mCurDamageRemTime;
  float mDamageWaitTime;
  float mDamageCooldownTimer;
  CColor4f mColor;
  CColor4f mDamageColor;
  float mShadowStrength;
  CAdvancementDeltas mAnimDeltas;
  rstl::single_ptr< CBodyControllerMP1 > mBodyController;
  CObjectId mDeathSfx;
  CObjectId mIceShatterSfx;
  CSteeringBehaviorsMP1 mSteeringBehaviors;
  CKnockBackMgrMP1 mKnockBackMgr;
  CPatternedCollisionManagerMP1 mCollisionManager;
  CVector3f mLatestPredictedTranslation;
  float mPredictedLeashTime;
  float mIntoFreezeDur;
  float mOutOfFreezeDur;
  float mFreezeDur;
  float mPreThinkDt;
  float mDamageDur;
  EColliderType mColliderType;
  float mBaseDamageMag;
  CVector3f mIceDirection; // these three instead of the GameCube game's vertex morph
  float mIceStartTime;
  int mLastFreezeFrame;
  CVector3f mXDamageParticlesScale;
  rstl::optional_object< TCachedToken< CGenDescription > > mXDamageParticles;
  rstl::optional_object< TCachedToken< CElectricDescription > > mXDamageElectric;
  CVector3f mIceXDamageParticlesScale;
  rstl::optional_object< TCachedToken< CGenDescription > > mIceXDamageParticles;
  CVector3f mMoveScale;
  rstl::ncrc_ptr< CCollidableObject > mCollisionObject; // the pattern info may ask for a capsule
  rstl::optional_object< CTransform4f > mDeathLookAt;
  CSegId mXDamageParticlesLocator;

  friend struct SPatternedMP1Layout;
};
CHECK_SIZEOF(CPatternedMP1, 0x800);
CHECK_SIZEOF(CPatternedMP1::CPatternNode, 0x24);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPatternedMP1Layout {
  CHECK_OFFSETOF(CPatternedMP1, mPatrolState, 0x440);
  CHECK_OFFSETOF(CPatternedMP1, mMoveVec, 0x478);
  CHECK_OFFSETOF(CPatternedMP1, mAshType, 0x492);
  CHECK_OFFSETOF(CPatternedMP1, mStateMachineState, 0x498);
  CHECK_OFFSETOF(CPatternedMP1, mPatternTranslate, 0x4e8);
  CHECK_OFFSETOF(CPatternedMP1, mPatterns, 0x500);
  CHECK_OFFSETOF(CPatternedMP1, mSpeed, 0x528);
  CHECK_OFFSETOF(CPatternedMP1, mAlphaDelta, 0x55c);
  CHECK_OFFSETOF(CPatternedMP1, mFlavor, 0x570);
  CHECK_OFFSETOF(CPatternedMP1, mContactDamage, 0x578);
  CHECK_OFFSETOF(CPatternedMP1, mColor, 0x5b4);
  CHECK_OFFSETOF(CPatternedMP1, mAnimDeltas, 0x5d8);
  CHECK_OFFSETOF(CPatternedMP1, mBodyController, 0x5f8);
  CHECK_OFFSETOF(CPatternedMP1, mSteeringBehaviors, 0x620);
  CHECK_OFFSETOF(CPatternedMP1, mKnockBackMgr, 0x624);
  CHECK_OFFSETOF(CPatternedMP1, mCollisionManager, 0x6a8);
  CHECK_OFFSETOF(CPatternedMP1, mLatestPredictedTranslation, 0x6f0);
  CHECK_OFFSETOF(CPatternedMP1, mColliderType, 0x714);
  CHECK_OFFSETOF(CPatternedMP1, mIceStartTime, 0x728);
  CHECK_OFFSETOF(CPatternedMP1, mXDamageParticles, 0x73c);
  CHECK_OFFSETOF(CPatternedMP1, mIceXDamageParticles, 0x780);
  CHECK_OFFSETOF(CPatternedMP1, mCollisionObject, 0x7a8);
  CHECK_OFFSETOF(CPatternedMP1, mDeathLookAt, 0x7b8);
  CHECK_OFFSETOF(CPatternedMP1, mXDamageParticlesLocator, 0x7ec);
};
#pragma clang diagnostic pop
