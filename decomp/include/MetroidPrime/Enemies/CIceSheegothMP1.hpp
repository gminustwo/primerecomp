#pragma once
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CElectricDescription;
class CGenDescription;
class CWeaponDescription;
class CCollisionActorMP1;
class CGameProjectileMP1;
struct SJointCollisionDescriptionMP1;
struct SLdrIceSheegothMP1;

// The names are Prime 1's; fields without one there are named by their places in it.
class CIceSheegothDataMP1 {
public:
  explicit CIceSheegothDataMP1(const SLdrIceSheegothMP1& properties);

  inline float GetX0() const { return x0_; }
  inline float GetX4() const { return x4_; }
  inline const CVector3f& GetX8() const { return x8_; }
  inline float GetX14() const { return x14_; }
  inline const CDamageVulnerabilityMP1& GetX18() const { return x18_; }
  inline const CDamageVulnerabilityMP1& GetX80() const { return x80_; }
  inline const CDamageVulnerabilityMP1& GetXe8() const { return xe8_; }
  inline CObjectId GetX150() const { return x150_; }
  inline const CDamageInfoMP1& GetX154() const { return x154_; }
  inline float GetX170() const { return x170_; }
  inline float GetX174() const { return x174_; }
  inline CObjectId GetX178() const { return x178_; }
  inline CObjectId GetFireBreathResId() const { return mFireBreathResId; }
  inline CObjectId GetX33c() const { return x33c_; }
  inline CObjectId GetX34c() const { return x34c_; }
  inline const CDamageInfoMP1& GetFireBreathDamage() const { return mFireBreathDamage; }
  inline CObjectId GetX19c() const { return x19c_; }
  inline CObjectId GetX1a0() const { return x1a0_; }
  inline CObjectId GetX1a4() const { return x1a4_; }
  inline CObjectId GetX1a8() const { return x1a8_; }
  inline CObjectId GetX1ac() const { return x1ac_; }
  inline float GetX1b0() const { return x1b0_; }
  inline float GetX1b4() const { return x1b4_; }
  inline const CDamageInfoMP1& GetX1b8() const { return x1b8_; }
  inline const CObjectId& GetX1d4() const { return x1d4_; }
  inline float GetX1d8() const { return x1d8_; }
  inline float GetX1dc() const { return x1dc_; }
  inline float GetMaxInterestTime() const { return mMaxInterestTime; }
  inline const SPlayerFrozenStateDataShip1& GetFrozenState() const { return mFrozenState; }
  inline bool GetX1f0_24() const { return x1f0_24_; }
  inline bool GetX1f0_25() const { return x1f0_25_; }
  inline bool GetX2ec_2() const { return x2ec_2_; }

private:
  float x0_;
  float x4_;
  CVector3f x8_;
  float x14_;
  CDamageVulnerabilityMP1 x18_;
  CDamageVulnerabilityMP1 x80_;
  CDamageVulnerabilityMP1 xe8_;
  CObjectId x150_;
  CDamageInfoMP1 x154_;
  float x170_;
  float x174_;
  CObjectId x178_;
  CObjectId mFireBreathResId;
  CObjectId x33c_; // from here on, names without a place in Prime 1 are the properties'
  CObjectId x34c_;
  CDamageInfoMP1 mFireBreathDamage;
  CObjectId x19c_;
  CObjectId x1a0_;
  CObjectId x1a4_;
  CObjectId x1a8_;
  CObjectId x1ac_;
  float x1b0_;
  float x1b4_;
  CDamageInfoMP1 x1b8_;
  CObjectId x1d4_;
  float x1d8_;
  float x1dc_;
  float mMaxInterestTime;
  SPlayerFrozenStateDataShip1 mFrozenState;
  bool x1f0_24_ : 1;
  bool x1f0_25_ : 1;
  bool x2ec_2_ : 1;

  friend struct SIceSheegothDataMP1Layout;
};
CHECK_SIZEOF(CIceSheegothDataMP1, 0x2f0);

struct SIceSheegothDataMP1Layout {
  CHECK_OFFSETOF(CIceSheegothDataMP1, x150_, 0x150);
  CHECK_OFFSETOF(CIceSheegothDataMP1, x178_, 0x198);
  CHECK_OFFSETOF(CIceSheegothDataMP1, mFireBreathDamage, 0x1d8);
  CHECK_OFFSETOF(CIceSheegothDataMP1, x1b0_, 0x258);
  CHECK_OFFSETOF(CIceSheegothDataMP1, mFrozenState, 0x2ac);
};

// The large sheegoth of Phendrana. It charges, breathes frost and takes in the shots of charged
// beams.
class CIceSheegothMP1 : public CPatternedMP1 {
public:
  enum EPathFindMode {
    kPFM_Normal,
    kPFM_Approach,
  };

  CIceSheegothMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                  const CModelDataMP1& model, const CPatternedInfoMP1& pInfo,
                  const CActorParametersMP1& actParms, const SLdrIceSheegothMP1& properties);
  ~CIceSheegothMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId id, const CVector3f& pos,
                                                        const CVector3f& dir,
                                                        const CDamageInfoMP1& info) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  CProjectileInfoMP1* ProjectileInfo() override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  float GetGravityConstant() const override;

  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Approach(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool InMaxRange(CStateManager& mgr, float arg) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  bool TooClose(CStateManager& mgr, float arg) override;
  bool OffLine(CStateManager& mgr, float arg) override;
  bool LostInterest(CStateManager& mgr, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;
  bool ShouldDoubleSnap(CStateManager& mgr, float arg) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool ShouldFlinch(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;

private:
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

  static const SJointInfo skLeftLegJointList[];
  static const SJointInfo skRightLegJointList[];
  static const SSphereJointInfo skSphereJointList[];
  static const CVector3f skChargingBounds;
  static const char* const skpIceShardsLCTR;
  static const char* const skpMouthDamageJoint;
  static const char* const skpLowerJawLCTR;
  static const char* const skpLeftGillLCTR;
  static const char* const skpRightGillLCTR;

  bool AllowSpecialAttackByChance() const;
  void SetPathFindMode(EPathFindMode mode);
  bool IsGillCollisionActor(const CCollisionActorMP1& actor) const;
  bool IsMouthCollisionActor(const CCollisionActorMP1& actor) const;
  bool IsEnraged(CStateManager& mgr) const;
  void AttractProjectiles(CStateManager& mgr);
  CVector3f GetEnergyAttractionPos(CStateManager& mgr) const;
  bool ShouldAttractProjectile(const CGameProjectileMP1& projectile,
                               const CStateManager& mgr) const;
  bool IsClosestSheegoth(CStateManager& mgr,
                         const rstl::reserved_vector< TUniqueId, 1024 >& nearList,
                         const CVector3f& pos) const;
  void UpdateAILogicTimers(float dt);
  void UpdateAimTarget(const CStateManager& mgr);
  void UpdateTouchBounds(CStateManager& mgr);
  void SetShootThrough(CStateManager& mgr);
  void EnableMouthDamage(CStateManager& mgr, bool enabled);
  void EnableGillDamage(CStateManager& mgr, bool enabled);
  void ReDirectDamage(CStateManager& mgr, TUniqueId id);
  void ApplyContactDamage(TUniqueId id, CStateManager& mgr);
  void ProcessStompGround(CStateManager& mgr);
  void AbsorbEnergy(float damage, CStateManager& mgr);
  void StartAbsorbEffect(CStateManager& mgr);
  void UpdateAttackPosition(CStateManager& mgr, CVector3f& pos);
  bool PredictShouldTurn(const CStateManager& mgr, float minAngle) const;
  void SetupHealthInfo(CStateManager& mgr);
  void SetupCollisionManager(CStateManager& mgr);
  void CreateFlameThrower(CStateManager& mgr);
  void ExtendTouchBounds(CStateManager& mgr, const CVector3f& bounds);
  void AddSphereCollisionList(const SSphereJointInfo* joints, int count,
                              rstl::vector< SJointCollisionDescriptionMP1 >& out);
  void AddCollisionList(const SJointInfo* joints, int count,
                        rstl::vector< SJointCollisionDescriptionMP1 >& out);
  bool FindJointName(const rstl::string& name, const SJointInfo* joints, int count) const;
  void PreventPlayerInterpenetration(CStateManager& mgr, float dt);
  void UpdateHealthInfo(CStateManager& mgr);
  void UpdateSteeringBlendSpeed(float dt);
  void UpdateParticleEffects(float dt, CStateManager& mgr);
  void UpdateHeadTracking(float dt, CStateManager& mgr);
  void StartHeadTracking();
  void StopHeadTracking();

  NEffectUtils::SExternalDataHelper mExternalData;
  int mState;
  CIceSheegothDataMP1 mData;
  CPathFindSearchAdapterMP1 mPathSearch;
  CPathFindSearchAdapterMP1 mApproachSearch;
  EPathFindMode mPathFindMode;
  CVector3f mLastDest;
  CVector3f x938_;
  float x944_;
  float x948_;
  float x94c_;
  float x950_;
  float mAttackTimeLeft;
  float x958_;
  float x95c_;
  float x960_;
  float x964_;
  float mInterestTimer;
  float x96c_;
  float mMaxHp;
  float x974_;
  float x978_;
  float x97c_;
  CVector3f x980_;
  CDamageVulnerabilityMP1 mMouthVulnerability;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorManager;
  CProjectileInfoMP1 mProjectileInfo;
  TUniqueId mFlameThrowerId;
  TToken< CWeaponDescription > xa84_;
  TLockedToken< CGenDescription > xa8c_;
  rstl::auto_ptr< CElementGen > xa98_;
  TLockedToken< CGenDescription > xaa0_;
  rstl::auto_ptr< CElementGen > xaac_;
  TLockedToken< CGenDescription > xab4_;
  rstl::auto_ptr< CElementGen > xabc_;
  TLockedToken< CElectricDescription > xac8_;
  rstl::auto_ptr< CParticleElectric > xad4_;
  TLockedToken< CGenDescription > xadc_;
  rstl::auto_ptr< CElementGen > xae8_;
  CAudioHandle mCrackleSfx;
  CSegId mMouthLocator;
  TUniqueId mIceShardsCollider;
  TUniqueId mMouthCollider;
  rstl::reserved_vector< TUniqueId, 2 > mGillColliders;
  rstl::reserved_vector< TUniqueId, 10 > xb04_;
  rstl::reserved_vector< CSegId, 7 > xb1c_;
  int mHeadAimAnim; // from here to the bools, the head's turning by an animation; the names are
                    // guesses
  int mHeadAimX;
  int mHeadAimY;
  int mNeckNode;
  float mHeadYaw; // in degrees
  float mHeadPitch;
  bool mHeadTracking;
  bool mHeadTrackingStops;
  bool mShotAt : 1;
  bool xb28_1_ : 1;
  bool xb28_2_ : 1;
  bool xb28_3_ : 1;
  bool xb28_4_ : 1;
  bool xb28_5_ : 1;
  bool xb28_6_ : 1;
  bool xb28_7_ : 1;
  bool xb29_0_ : 1;
  bool xb29_1_ : 1;
  bool xb29_2_ : 1;
  bool xb29_3_ : 1;
  bool xb29_4_ : 1;
  bool mScanned : 1;

  friend struct SIceSheegothMP1Layout;
};
CHECK_SIZEOF(CIceSheegothMP1, 0xfc0);

struct SIceSheegothMP1Layout {
  CHECK_OFFSETOF(CIceSheegothMP1, mData, 0x82c);
  CHECK_OFFSETOF(CIceSheegothMP1, mPathSearch, 0xb20);
  CHECK_OFFSETOF(CIceSheegothMP1, mPathFindMode, 0xd30);
  CHECK_OFFSETOF(CIceSheegothMP1, mInterestTimer, 0xd70);
  CHECK_OFFSETOF(CIceSheegothMP1, mMouthVulnerability, 0xd94);
  CHECK_OFFSETOF(CIceSheegothMP1, mProjectileInfo, 0xe08);
  CHECK_OFFSETOF(CIceSheegothMP1, xa8c_, 0xe68);
  CHECK_OFFSETOF(CIceSheegothMP1, xae8_, 0xf20);
  CHECK_OFFSETOF(CIceSheegothMP1, mMouthLocator, 0xf34);
  CHECK_OFFSETOF(CIceSheegothMP1, xb1c_, 0xf78);
  CHECK_OFFSETOF(CIceSheegothMP1, mHeadTracking, 0xfb0);
};
