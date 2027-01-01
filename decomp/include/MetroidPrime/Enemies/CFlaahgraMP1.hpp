#pragma once
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCollisionActorManagerMP1;
class CGenDescription;
class CPatternedInfoMP1;
class SJointCollisionDescriptionMP1;
struct SLdrFlaahgraMP1;

class CFlaahgraDataMP1 {
public:
  explicit CFlaahgraDataMP1(const SLdrFlaahgraMP1& properties);

  // The game inlines these; the names are Prime 1's.
  inline float GetSmallScale() const { return mSmallScale; }
  inline float GetLargeScale() const { return mLargeScale; }
  inline float GetRetreatTime() const { return mRetreatTime; }
  inline float GetDizzyDuration() const { return mDizzyDuration; }
  inline float GetCoverCooldown() const { return mCoverCooldown; }
  inline float GetRetreatHP() const { return mRetreatHP; }
  inline const CActorParametersMP1& GetActorParameters() const { return mActor; }
  inline float GetFaintToSmallHP() const { return mFaintToSmallHP; }
  inline const CDamageVulnerabilityMP1& GetSnakeVulnerability() const {
    return mSnakeVulnerability;
  }
  inline CObjectId GetProjectileRes() const { return mProjectileRes; }
  inline const CDamageInfoMP1& GetProjectileDamage() const { return mProjectileDamage; }
  inline CObjectId GetChargedProjectileRes() const { return mChargedProjectileRes; }
  inline const CDamageInfoMP1& GetChargedProjectileDamage() const {
    return mChargedProjectileDamage;
  }
  inline const CObjectId& GetGrowingPlantsRes() const { return mGrowingPlantsRes; }
  inline const CDamageInfoMP1& GetBombSlotDamage() const { return mBombSlotDamage; }
  inline const CAnimationParametersMP1& GetAnimationParameters() const { return mAnimation; }

private:
  float mSmallScale;
  float mLargeScale;
  float mRetreatTime;
  float mFaintToSmallHP;
  CDamageVulnerabilityMP1 mSnakeVulnerability;
  CObjectId mProjectileRes;
  CDamageInfoMP1 mProjectileDamage;
  CObjectId mChargedProjectileRes;
  CDamageInfoMP1 mChargedProjectileDamage;
  CObjectId mGrowingPlantsRes;
  CDamageInfoMP1 mBombSlotDamage;
  CActorParametersMP1 mActor;
  float mRetreatHP;
  float mDizzyDuration;
  float mCoverCooldown;
  CAnimationParametersMP1 mAnimation;
  CObjectId mDependencyGroup;

  friend struct SFlaahgraDataMP1Layout;
};

struct SFlaahgraDataMP1Layout {
  CHECK_OFFSETOF(CFlaahgraDataMP1, mProjectileDamage, 0x88);
  CHECK_OFFSETOF(CFlaahgraDataMP1, mGrowingPlantsRes, 0xf8);
  CHECK_OFFSETOF(CFlaahgraDataMP1, mActor, 0x138);
  CHECK_OFFSETOF(CFlaahgraDataMP1, mRetreatHP, 0x1e8);
  CHECK_OFFSETOF(CFlaahgraDataMP1, mAnimation, 0x1f8);
};
CHECK_SIZEOF(CFlaahgraDataMP1, 0x248);

// Chozo Ruins' boss, the plant.
class CFlaahgraMP1 : public CPatternedMP1 {
public:
  struct SJointInfo {
    const char* from;
    const char* to;
    float radius;
    float separation;
  };
  struct SSphereJointInfo {
    const char* name;
    float radius;
  };

  CFlaahgraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CAnimResMPT& animRes,
               const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
               const CFlaahgraDataMP1& data, CStateManager& mgr);
  ~CFlaahgraMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  float GetScanObjectIndicatorOffset(const CStateManager& mgr) const override;
  CVector3f GetTranslationForScanRange(const CStateManager& mgr) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float arg) override;
  void FadeIn(CStateManager& mgr, EStateMsg msg, float arg) override;
  void FadeOut(CStateManager& mgr, EStateMsg msg, float arg) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Suck(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float arg) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Growth(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Faint(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dizzy(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool OffLine(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool HitSomething(CStateManager& mgr, float arg) override;
  bool CoverCheck(CStateManager& mgr, float arg) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;
  bool AIStage(CStateManager& mgr, float arg) override;
  bool BreakAttack(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;
  bool IsDizzy(CStateManager& mgr, float arg) override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void InitializeTokens(CStateManager& mgr);

private:
  static const CColor4f skFaintDamageColor;
  static const CColor4f skBombDamageColor;
  static const SJointInfo skLeftArmJointList[];
  static const SJointInfo skRightArmJointList[];
  static const SSphereJointInfo skSphereJointList[];
  static const pas::ESeverity skpAttackTypeLookup[];
  static const int skpComboChain[];
  static const pas::ESeverity skpFaintLookup[];
  static const pas::ESeverity skpResetMirrorLookup[];

  void SetTheModelData(CStateManager& mgr);
  void InitMirrorStatusInfo(const CStateManager& mgr);
  void SetupCollisionManager(CStateManager& mgr);
  void AddCollisionList(const SJointInfo* list, int count,
                        rstl::vector< SJointCollisionDescriptionMP1 >& out);
  void AddSphereCollisionList(const SSphereJointInfo* list, int count,
                              rstl::vector< SJointCollisionDescriptionMP1 >& out);
  void UpdateCollisionManagers(float dt, CStateManager& mgr);
  void UpdateAILogicTimers(float dt);
  void UpdateHealthInfo(CStateManager& mgr);
  void UpdateAimPosition(CStateManager& mgr, float dt);
  void SetMaterialProperties(rstl::single_ptr< CCollisionActorManagerMP1 >& colMgr,
                             CStateManager& mgr);
  void ExtendTouchBounds(CStateManager& mgr,
                         const rstl::single_ptr< CCollisionActorManagerMP1 >& colMgr,
                         const CVector3f& extension);
  void UpdateScale(float t, float minScale, float maxScale);
  void SetupHealthInfo(CStateManager& mgr);
  CVector3f GetAttackTargetPos(CStateManager& mgr) const;
  void ProcessStompGround(CStateManager& mgr, const CVector3f& pos);
  void ComputeFaintAdjustVect();
  void UpdateHeadDamageVulnerability(CStateManager& mgr, bool vulnerable);
  void ApplyBombSlotDamage(CStateManager& mgr);
  CVector3f GetAttackTargetVector(CStateManager& mgr) const;
  uint FindBestMeleeAttackType(CStateManager& mgr) const;
  bool IsSwipeAttack() const;
  bool IsPlantStrikeAttack() const;
  float GetGrowthTimeLeft() const;
  bool IsFiringProjectile() const;
  bool IsDamageableCollisionActor(TUniqueId id) const;
  bool UseHeadColActor() const;
  TUniqueId FindBestMirrorToReset(const CStateManager& mgr);
  void LaunchFlaahgraProjectile(const CTransform4f& xf, CStateManager& mgr);

  int mState;
  CFlaahgraDataMP1 mData;
  rstl::single_ptr< CLookTrackingMP1 > mLookTracking;
  TUniqueId mRendererId;
  TToken< CGenDescription > mPlantsParticleGenDesc;
  CProjectileInfoMP1 mNormalProjectileInfo;
  CProjectileInfoMP1 mBigStrikeProjectileInfo;
  int mProjectilesCreated;
  rstl::reserved_vector< CVector3f, 5 > mProjectileDirs;
  rstl::reserved_vector< TUniqueId, 4 > mMirrorWaypoints;
  TUniqueId mTargetMirrorWaypointId;
  int x780_; // Prime 1's offset, as below
  int x784_;
  int mStage;
  CVector3f x78c_;
  int mMeleeInitialAnimState;
  rstl::single_ptr< CCollisionActorManagerMP1 > mLeftArmCollision;
  rstl::single_ptr< CCollisionActorManagerMP1 > mRightArmCollision;
  rstl::single_ptr< CCollisionActorManagerMP1 > mSphereCollision;
  int x7a8_;
  int x7ac_;
  uint x7b0_;
  int x7b4_;
  float x7b8_;
  float x7bc_;
  float x7c0_;
  float mActionDuration;
  float mActionTimeLeft; // the name is a guess
  float x7c8_;
  float mGenerateEndCooldown;
  float mHitSomethingTime;
  float mFaintTime;
  float mBombDamageTime; // the name is a guess
  CDamageInfoMP1 mHalfContactDamage;
  int x7f8_;
  int mProjectileAttacks; // since the last special attack; the name is a guess
  rstl::reserved_vector< TUniqueId, 5 > mSphereColliders;
  TUniqueId mHeadActor;
  float x810_;
  float mCurHp;
  float x81c_;
  CVector3f mAimPosition;
  rstl::reserved_vector< CVector3f, 4 > x82c_;
  rstl::reserved_vector< CVector3f, 4 > x860_;
  CVector3f mFallDirection;
  CVector3f x8a0_;
  CAnimResMPT mAnimRes;
  bool x8e4_24_loaded : 1;
  bool x8e4_25_loading : 1;
  bool x8e4_26_ : 1;
  bool x8e4_27_ : 1;
  bool x8e4_28_ : 1;
  bool x8e4_29_getup : 1;
  bool x8e4_30_bigStrike : 1;
  bool x8e4_31_ : 1;
  bool x8e5_24_ : 1;
  bool x8e5_26_ : 1;
  bool x8e5_27_ : 1;
  bool x8e5_28_ : 1;
  bool x8e5_29_ : 1;
  char xd14_[0x2c];

  friend struct SFlaahgraMP1Layout;
};

struct SFlaahgraMP1Layout {
  CHECK_OFFSETOF(CFlaahgraMP1, mState, 0x7f0);
  CHECK_OFFSETOF(CFlaahgraMP1, mData, 0x7f8);
  CHECK_OFFSETOF(CFlaahgraMP1, mLookTracking, 0xa40);
  CHECK_OFFSETOF(CFlaahgraMP1, mPlantsParticleGenDesc, 0xa50);
  CHECK_OFFSETOF(CFlaahgraMP1, mBigStrikeProjectileInfo, 0xaa8);
  CHECK_OFFSETOF(CFlaahgraMP1, mProjectilesCreated, 0xaf0);
  CHECK_OFFSETOF(CFlaahgraMP1, mMirrorWaypoints, 0xb34);
  CHECK_OFFSETOF(CFlaahgraMP1, mStage, 0xb54);
  CHECK_OFFSETOF(CFlaahgraMP1, mLeftArmCollision, 0xb68);
  CHECK_OFFSETOF(CFlaahgraMP1, mGenerateEndCooldown, 0xba8);
  CHECK_OFFSETOF(CFlaahgraMP1, mHalfContactDamage, 0xbb8);
  CHECK_OFFSETOF(CFlaahgraMP1, mSphereColliders, 0xbf0);
  CHECK_OFFSETOF(CFlaahgraMP1, mHeadActor, 0xc08);
  CHECK_OFFSETOF(CFlaahgraMP1, mAimPosition, 0xc18);
  CHECK_OFFSETOF(CFlaahgraMP1, mFallDirection, 0xc8c);
  CHECK_OFFSETOF(CFlaahgraMP1, mAnimRes, 0xca8);
};
CHECK_SIZEOF(CFlaahgraMP1, 0xd40);
