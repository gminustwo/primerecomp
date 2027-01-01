#pragma once
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrMetroidBetaMP1;

class CMetroidBetaDataMP1 {
public:
  explicit CMetroidBetaDataMP1(const SLdrMetroidBetaMP1& properties);

  const CDamageVulnerabilityMP1& GetFrozenVulnerability() const { return mFrozenVulnerability; }
  const CDamageVulnerabilityMP1& GetEnergyDrainVulnerability() const { return mEnergyDrainVulnerability; }
  float GetEnergyDrainPerSec() const { return mEnergyDrainPerSec; }
  float GetMaxEnergyDrainAllowed() const { return mMaxEnergyDrainAllowed; }
  float GetBreakLeashEnergyDrain() const { return mBreakLeashEnergyDrain; }
  float GetTelegraphAttackTime() const { return mTelegraphAttackTime; }
  float GetSpecialAttackTime() const { return mSpecialAttackTime; }
  float GetMaxGrowthScale() const { return mMaxGrowthScale; }
  float GetStage2GrowthEnergy() const { return mStage2GrowthEnergy; }
  float GetStage3GrowthEnergy() const { return mStage3GrowthEnergy; }
  CObjectId GetElectricParticleId() const { return mElectricParticleId; }
  CObjectId GetElectricSwooshEffectId() const { return mElectricSwooshEffectId; }
  CObjectId GetElectricMorphBallHitEffectId() const { return mElectricMorphBallHitEffectId; }
  CObjectId GetElectricGunHitEffectId() const { return mElectricGunHitEffectId; }
  CObjectId GetElectricGunFeedbackId() const { return mElectricGunFeedbackId; }
  bool StartsInWall() const { return mStartsInWall; }

  static const int skMinProperties;
  static const int skNumProperties;

private:
  CDamageVulnerabilityMP1 mFrozenVulnerability;
  CDamageVulnerabilityMP1 mEnergyDrainVulnerability;
  float mEnergyDrainPerSec;
  float mMaxEnergyDrainAllowed;
  float mBreakLeashEnergyDrain;
  float mTelegraphAttackTime;
  float mSpecialAttackTime;
  float xe4_;
  float mMaxGrowthScale;
  float mStage2GrowthEnergy;
  float mStage3GrowthEnergy;
  CObjectId mElectricParticleId;
  CObjectId mElectricSwooshEffectId;
  CObjectId mElectricMorphBallHitEffectId;
  CObjectId mElectricGunHitEffectId;
  CObjectId mElectricGunFeedbackId;
  bool mStartsInWall : 1;
};
CHECK_SIZEOF(CMetroidBetaDataMP1, 0x148);

class CMetroidBetaMP1 : public CPatternedMP1 {
public:
  CMetroidBetaMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                  const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                  const CActorParametersMP1& aParms, const CMetroidBetaDataMP1& metroidData);
  ~CMetroidBetaMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                        const CVector3f& p3,
                                                        const CDamageInfoMP1& p4) const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& mode,
                                                         int p5) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType event,
                       float dt) override;
  void CollidedWith(const TUniqueId& uid, const CCollisionInfoListMP1& list,
                    CStateManager& mgr) override;
  bool IsListening() const override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SelectTarget(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void WallHang(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool InAttackPosition(CStateManager& mgr, float p2) override;
  bool Attacked(CStateManager& mgr, float p2) override;
  bool PathShagged(CStateManager& mgr, float p2) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  bool InPosition(CStateManager& mgr, float p2) override;
  bool ShouldTurn(CStateManager& mgr, float p2) override;
  bool AttackOver(CStateManager& mgr, float p2) override;
  bool ShotAt(CStateManager& mgr, float p2) override;
  bool ShouldWallHang(CStateManager& mgr, float p2) override;
  bool StartAttack(CStateManager& mgr, float p2) override;
  bool BreakAttack(CStateManager& mgr, float p2) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float p2) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;

  void SwarmAdd(CStateManager& mgr);
  void UpdateHealthInfo(CStateManager& mgr);
  void UpdateAILogicTimers(float dt, CStateManager& mgr);
  void UpdateParticleEffects(float dt, CStateManager& mgr);
  void SetupCollisionManager(CStateManager& mgr);
  void UpdateSoundVolume();
  void SwarmRemove(CStateManager& mgr);
  void ApplyGrowth(float amount, CStateManager& mgr);
  void RenderHitBallEffect(const CStateManager& mgr) const;
  void RenderHitGunEffect(const CStateManager& mgr) const;
  bool IsSuckingEnergy() const;
  float GetDamageMultiplier() const;
  CVector3f GetTentacleSourcePos() const;
  CVector3f ComputeTargetPos(CStateManager& mgr) const;
  void ApplyForwardSteering(CStateManager& mgr, const CVector3f& destination);
  void ApplySeparationBehavior(CStateManager& mgr);
  void AdjustPathFindSteering(CStateManager& mgr);
  void SuckEnergyFromTarget(float dt, CStateManager& mgr);
  bool ShouldReleaseFromTarget(CStateManager& mgr);
  void ApplyBreakLeashDamage(CStateManager& mgr);
  float GetGrowthStage() const;
  void ExtendTouchBounds(CStateManager& mgr, const CVector3f& bounds);
  void UpdateModelScale(float scale);
  bool IsAttacking() const;
  CVector3f ComputeLifeLeachTargetPos(const CVector3f& source, CStateManager& mgr) const;
  void UpdateHitTargetParticleEffect(float dt, CStateManager& mgr, const CTransform4f& target);
  void SetupHealthInfo(CStateManager& mgr);

  static const float skCloseDistSquared;
  static const float skSlowDownDist;
  static const float skSeparationDist;
  static const float skTurnThreshold;
  static const float skFOVThreshold;
  static const float skAttackHeightThreshold;
  static const float skBetaAttackHeightOffset;
  static const float skPhaseDelta;
  static const ushort skElectricRndSeed;
  static const int skNumElectricSubDivisions;
  static const float skMaxElectricAmplitude;
  static const float skGunFeedbackDelta;
  static const float skCounterFeedbackDelta;
  static const float skMinLeashLength;
  static const float skHUDStaticTime;
  static const float skMinHeightVelSq;
  static const float skNoMoreGrowthFromSuckingStage;
  static const float skMinSoundVolumePer;
  static const float skAttackHeight;
  static const float skCollisionActorMass;
  static const float skShrinkGrowthTimePer;
  static const float skShrinkGrowthPer;
  static const float skMinChargeTime;
  static const CVector3f skChargingBounds;
  static const CVector3f skTentacleSourcePosOffset;
  static const char* const skLTentacleJoint;
  static const char* const skRTentacleJoint;
  static const char* const skMetroidCenterJoint;
  static const char* const skMetroidTopJoint;
  static const char* const skMetroidLeftArmJoint;

private:
  NEffectUtils::SExternalDataHelper mParticleData;
  int mProgState; // 0: hangs on the wall, 3: over
  CMetroidBetaDataMP1 mData;
  TUniqueId mTeamMgr;
  CPathFindSearchAdapterMP1 mPathFind;
  CSegId mLeftClaw;
  CSegId mRightClaw;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionManager;
  TUniqueId mPelvisCollisionId; // the body's, which takes the hits
  float mAttackCooldown;
  float mTelegraphTimer;
  float mDrainedEnergy;
  float mInterferenceTime;
  float mSpecialAttackTime;
  CVector3f mTargetPos;
  float mGrowthScale; // what it grows to
  float mGenerateStartScale;
  float mInitialScale;
  float mGenerateDuration;
  float mGrowthEnergy;
  float mPreviousGrowthEnergy;
  TLockedToken< CGenDescription > mElectricDesc;
  TLockedToken< CSwooshDescription > mElectricSwooshDesc;
  TLockedToken< CGenDescription > mBallHitDesc;
  TLockedToken< CGenDescription > mGunHitDesc;
  TLockedToken< CGenDescription > mGunFeedbackDesc;
  rstl::single_ptr< CElementGen > mElectricGen;
  rstl::single_ptr< CParticleSwoosh > mElectricSwoosh;
  rstl::single_ptr< CElementGen > mBallHitGen;
  rstl::single_ptr< CElementGen > mGunHitGen;
  rstl::single_ptr< CElementGen > mGunFeedbackGen;
  float mParticlePhase;
  CRandom16 mRandom;
  float mShotSeverity; // from 1 on it lets go
  // The names of these are guesses.
  bool mBreakLeashHurts : 1;
  bool mSuckingEnergy : 1;
  bool mAlert : 1;
  bool mShotAt : 1;
  bool mGrowing : 1;
  bool mCharging : 1;
  bool mChargeHurts : 1;
  bool mHitHard : 1;
  bool mDamagedThisFrame : 1;
  bool mOvercharged : 1; // grows, whatever it has drained

  friend struct SMetroidBetaMP1Layout;
};
CHECK_SIZEOF(CMetroidBetaMP1, 0xb80);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SMetroidBetaMP1Layout {
  CHECK_OFFSETOF(CMetroidBetaMP1, mProgState, 0x828);
  CHECK_OFFSETOF(CMetroidBetaMP1, mTeamMgr, 0x974);
  CHECK_OFFSETOF(CMetroidBetaMP1, mLeftClaw, 0xa80);
  CHECK_OFFSETOF(CMetroidBetaMP1, mPelvisCollisionId, 0xa90);
  CHECK_OFFSETOF(CMetroidBetaMP1, mTargetPos, 0xaa8);
  CHECK_OFFSETOF(CMetroidBetaMP1, mGrowthEnergy, 0xac4);
  CHECK_OFFSETOF(CMetroidBetaMP1, mElectricDesc, 0xad0);
  CHECK_OFFSETOF(CMetroidBetaMP1, mElectricGen, 0xb48);
  CHECK_OFFSETOF(CMetroidBetaMP1, mShotSeverity, 0xb78);
};
#pragma clang diagnostic pop
