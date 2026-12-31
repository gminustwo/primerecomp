#pragma once
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/functional.hpp"
#include "rstl/map.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SJointCollisionDescriptionMP1;
struct SLdrBabygothMP1;

// The names are Prime 1's; fields without one there are named by their places in it.
class CBabygothDataMP1 {
public:
  explicit CBabygothDataMP1(const SLdrBabygothMP1& properties);

  inline float GetFireballAttackTime() const { return mFireballAttackTime; }
  inline float GetFireballAttackVariance() const { return mFireballAttackTimeVariance; }
  inline CObjectId GetFireballResID() const { return mFireballWeapon; }
  inline const CDamageInfoMP1& GetFireballDamage() const { return mFireballDamage; }
  inline const CDamageInfoMP1& GetAttackContactDamage() const { return mAttackContactDamage; }
  inline CObjectId GetFireBreathWeapon() const { return mFireBreathWeapon; }
  inline CObjectId GetFireBreathResId() const { return mFireBreathRes; }
  inline CObjectId GetX98() const { return x98_; }
  inline CObjectId GetXa8() const { return xa8_; }
  inline const CDamageInfoMP1& GetFireBreathDamage() const { return mFireBreathDamage; }
  inline const CDamageVulnerabilityMP1& GetMouthVulnerabilities() const {
    return mMouthVulnerabilities;
  }
  inline const CDamageVulnerabilityMP1& GetShellDamageVulnerability() const {
    return mShellVulnerabilities;
  }
  inline CObjectId GetNoShellModel() const { return mNoShellModel; }
  inline CObjectId GetCrackOneModel() const { return mCrackOneModel; }
  inline CObjectId GetCrackTwoModel() const { return mCrackTwoModel; }
  inline float GetShellHitPoints() const { return mShellHitPoints; }
  inline CObjectId GetShellCrackSfx() const { return mShellCrackSfx; }
  inline CObjectId GetIntermediateCrackParticle() const { return mIntermediateCrackParticle; }
  inline CObjectId GetCrackOneParticle() const { return mCrackOneParticle; }
  inline CObjectId GetCrackTwoParticle() const { return mCrackTwoParticle; }
  inline CObjectId GetDestroyShellParticle() const { return mDestroyShellParticle; }
  inline CObjectId GetCrackOneSfx() const { return mCrackOneSfx; }
  inline CObjectId GetCrackTwoSfx() const { return mCrackTwoSfx; }
  inline CObjectId GetDestroyShellSfx() const { return mDestroyShellSfx; }
  inline float GetTimeUntilAttack() const { return mTimeUntilAttack; }
  inline float GetAttackCooldownTime() const { return mAttackCooldownTime; }
  inline float GetInterestTime() const { return mInterestTime; }
  inline const SPlayerFrozenStateDataShip1& GetFrozenState() const { return mFrozenState; }

private:
  float mFireballAttackTime;
  float mFireballAttackTimeVariance;
  CObjectId mFireballWeapon;
  CDamageInfoMP1 mFireballDamage;
  CDamageInfoMP1 mAttackContactDamage;
  CObjectId mFireBreathWeapon;
  CObjectId mFireBreathRes;
  CObjectId x98_; // new, as the next one and x1b8_
  CObjectId xa8_;
  CDamageInfoMP1 mFireBreathDamage;
  CDamageVulnerabilityMP1 mMouthVulnerabilities;
  CDamageVulnerabilityMP1 mShellVulnerabilities;
  CObjectId x1b8_; // the same as mDestroyShellParticle; nothing uses it
  CObjectId mNoShellModel;
  CObjectId mCrackOneModel; // the two in place of Prime 1's shader sets
  CObjectId mCrackTwoModel;
  float mShellHitPoints;
  CObjectId mShellCrackSfx;
  CObjectId mIntermediateCrackParticle;
  CObjectId mCrackOneParticle;
  CObjectId mCrackTwoParticle;
  CObjectId mDestroyShellParticle;
  CObjectId mCrackOneSfx;
  CObjectId mCrackTwoSfx;
  CObjectId mDestroyShellSfx;
  float mTimeUntilAttack;
  float mAttackCooldownTime;
  float mInterestTime;
  SPlayerFrozenStateDataShip1 mFrozenState;

  friend struct SBabygothDataMP1Layout;
};
CHECK_SIZEOF(CBabygothDataMP1, 0x2c8);

struct SBabygothDataMP1Layout {
  CHECK_OFFSETOF(CBabygothDataMP1, mFireBreathDamage, 0xb8);
  CHECK_OFFSETOF(CBabygothDataMP1, x1b8_, 0x1b8);
  CHECK_OFFSETOF(CBabygothDataMP1, mShellCrackSfx, 0x1fc);
  CHECK_OFFSETOF(CBabygothDataMP1, mTimeUntilAttack, 0x27c);
};

// The small sheegoth of Phendrana. Its shell cracks and breaks; before, only its mouth can be hurt.
class CBabygothMP1 : public CPatternedMP1 {
public:
  enum EPathFindMode {
    kPFM_Normal,
    kPFM_Approach,
  };
  enum EShellCrackState {
    kSCS_Default,
    kSCS_CrackOne,
    kSCS_CrackTwo,
    kSCS_Destroyed,
  };

  CBabygothMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
               const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
               const CBabygothDataMP1& data);
  ~CBabygothMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId id, const CVector3f& pos,
                                                        const CVector3f& dir,
                                                        const CDamageInfoMP1& info) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void KnockBack(const CVector3f& direction, CStateManager& mgr, const CDamageInfoMP1& damage,
                 float magnitude, bool direct, bool deferred) override;
  void TakeDamage(const CVector3f& direction, float magnitude) override;
  bool IsListening() const override;
  bool Listen(const CVector3f& origin, EListenNoiseType noiseType) override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void Shock(CStateManager& mgr, float duration, float damage) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  float GetGravityConstant() const override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void FollowPattern(CStateManager& mgr, EStateMsg msg, float arg) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Approach(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float arg) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool OffLine(CStateManager& mgr, float arg) override;
  bool TooClose(CStateManager& mgr, float arg) override;
  bool InMaxRange(CStateManager& mgr, float arg) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool LineOfSight(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;
  bool LostInterest(CStateManager& mgr, float arg) override;

private:
  struct SSphereJointInfo {
    const char* name;
    float radius;
  };
  struct SJointInfo {
    const char* from;
    const char* to;
    float radius;
    float separation;
  };
  // The explosions it has made, the oldest first; the names are guesses.
  class CEffectQueue {
  public:
    inline CEffectQueue()
    : mIn(0)
    , mOut(0) {}
    inline ~CEffectQueue() {
      while (!empty()) {
        pop();
      }
    }

    inline bool empty() const { return mOut == mIn; }
    inline bool full() const { return ((mIn + 1) & 3) == mOut; }
    inline TUniqueId front() const { return reinterpret_cast< const TUniqueId* >(mItems)[mOut]; }
    inline void push(TUniqueId id) {
      reinterpret_cast< TUniqueId* >(mItems)[mIn] = id;
      mIn = (mIn + 1) & 3;
    }
    inline void pop() { mOut = (mOut + 1) & 3; }

  private:
    alignas(TUniqueId) char mItems[4 * sizeof(TUniqueId)]; // three at most
    volatile uint mIn;
    volatile uint mOut;
  };
  typedef rstl::fixed_allocator< 10, 40 > TSoundAllocator;
  typedef rstl::map< TUniqueId, CAudioHandle, rstl::less< TUniqueId >, TSoundAllocator > TSounds;

  static const SSphereJointInfo skSphereJointList[];
  static const CVector3f skChargingBounds;
  static const char* const skpMouthDamageJoint;
  static const char* const skpShellDamageJoint1;
  static const char* const skpShellDamageJoint2;

  void UpdateAttackPosition(CStateManager& mgr, CVector3f& attackPos) const;
  void ApplyContactDamage(TUniqueId uid, CStateManager& mgr);
  void SetupCollisionManager(CStateManager& mgr);
  void AddSphereCollisionList(const SSphereJointInfo* joints, int count,
                              rstl::vector< SJointCollisionDescriptionMP1 >& list) const;
  bool FindJointName(const rstl::string& name, const SJointInfo* joints, int count) const;
  bool IsMouthCollisionActor(const TUniqueId& uid) const;
  bool IsShellCollisionActor(const TUniqueId& uid) const;
  void ExtendTouchBounds(CStateManager& mgr, const CVector3f& bounds) const;
  void PreventPlayerInterpenetration(CStateManager& mgr, float dt);
  void SetupHealthInfo(CStateManager& mgr);
  void SetupShellDestroyedHealthInfo(CStateManager& mgr);
  void UpdateHealthInfo(CStateManager& mgr);
  void UpdateShellHealthInfo(CStateManager& mgr);
  void UpdateAttackTimeLeft(CStateManager& mgr);
  void UpdateAILogicTimers(float dt);
  void CreateFlameThrower(CStateManager& mgr);
  void UpdateParticleEffects(float dt, CStateManager& mgr) const;
  bool IsOtherCharacterNearPathDest(CStateManager& mgr);
  void ApplySeparationBehavior(CStateManager& mgr);
  void ProcessCharge(CStateManager& mgr, float dt);
  void CheckShouldGetUp(CStateManager& mgr);
  void ReDirectDamage(CStateManager& mgr, TUniqueId uid);
  void SetShootThrough(CStateManager& mgr) const;
  void RemoveFromTeam(CStateManager& mgr) const;
  void AddToTeam(CStateManager& mgr) const;
  float GetShellStateHP(EShellCrackState state) const;
  // Returns the sound; `id` becomes the explosion's.
  CAudioHandle StartCrackShellEffect(CStateManager& mgr,
                                     const TLockedToken< CGenDescription >& particle,
                                     const CTransform4f& xf, CObjectId sfx, bool nonEmitter,
                                     TUniqueId& id);
  void SwapSkinnedModel(CStateManager& mgr);
  bool CheckShouldWakeUp(CStateManager& mgr, float dt);
  void UpdateTouchBounds(CStateManager& mgr);
  void SetPathFindMode(EPathFindMode mode);
  bool TargetRecentlyInFluid() const;

  int mStateProg;
  EShellCrackState mShellState;
  CBabygothDataMP1 mData;
  TUniqueId mTeamMgr;
  CPathFindSearchAdapterMP1 mPathSearch;
  CPathFindSearchAdapterMP1 mApproachPathSearch;
  EPathFindMode mPathFindMode;
  CVector3f mBackupDestPos;
  CVector3f mInitialFaceDir;
  float mInitialSpeed;
  float mStepBackwardDist;
  float mAttackTimeLeft;
  float mAttackTimer;
  float mAttackCooldownTimeLeft;
  float mFireballAttackTimeLeft;
  float mInterestTimer;
  float mBodyHP;
  float mTimeSinceTargetInFluid; // the name is a guess
  CLookTrackingMP1 mLookTracking;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorManager;
  CProjectileInfoMP1 mIceProjectile;
  TUniqueId mFlameThrower;
  TToken< CWeaponDescription > mFlameThrowerDesc;
  CDamageVulnerabilityMP1 mBodyVulnerability;
  CSegId mMouthLocator;
  TUniqueId mMouthCollisionActor;
  rstl::reserved_vector< TUniqueId, 2 > mShellIds;
  float mShellHitPoints;
  TLockedToken< CGenDescription > mCrackOneParticle;
  TLockedToken< CGenDescription > mCrackTwoParticle;
  TLockedToken< CGenDescription > mDestroyShellParticle;
  rstl::optional_object< TLockedToken< CGenDescription > > mIntermediateCrackParticle;
  TSounds mCrackSounds; // those still playing, by who hit the shell
  TSoundAllocator::memory mCrackSoundMemory;
  CEffectQueue mCrackEffects;
  bool mIsAlert : 1;
  bool xa48_1_ : 1;
  bool mInProjectileAttack : 1;
  bool xa48_3_ : 1;
  bool mPendingAttackContactDamage : 1;
  bool mHasBeenEnraged : 1;
  bool mHeardPlayerFire : 1;
  bool mApproachNeedsPathSearch : 1;
  bool mGettingUp : 1;
  bool mShouldStepBackwards : 1;
  bool mReadyForTeam : 1;
  bool mLocomotionValid : 1;
  bool mOnApproachPath : 1;
  bool mObjectSpaceCollision : 1;

  friend struct SBabygothMP1Layout;
};
CHECK_SIZEOF(CBabygothMP1, 0x1100);

struct SBabygothMP1Layout {
  CHECK_OFFSETOF(CBabygothMP1, mData, 0x7f8);
  CHECK_OFFSETOF(CBabygothMP1, mPathSearch, 0xac8);
  CHECK_OFFSETOF(CBabygothMP1, mPathFindMode, 0xcd8);
  CHECK_OFFSETOF(CBabygothMP1, mTimeSinceTargetInFluid, 0xd14);
  CHECK_OFFSETOF(CBabygothMP1, mCollisionActorManager, 0xd70);
  CHECK_OFFSETOF(CBabygothMP1, mBodyVulnerability, 0xdd8);
  CHECK_OFFSETOF(CBabygothMP1, mShellHitPoints, 0xe54);
  CHECK_OFFSETOF(CBabygothMP1, mIntermediateCrackParticle, 0xea0);
  CHECK_OFFSETOF(CBabygothMP1, mCrackSoundMemory, 0xef0);
  CHECK_OFFSETOF(CBabygothMP1, mCrackEffects, 0x10d0);
};
