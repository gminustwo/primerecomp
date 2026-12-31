#pragma once
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMetroidPrimeStage2MP1 : public CPatternedMP1 {
public:
  struct SSphereJointInfo {
    const char* mName;
    float mRadius;
  };

  static const int skVisorIndex[4];
  static const int skVisorSpectrum[3];
  static const int skStepTbl[3];
  static const float skCollisionActorMass;
  static const float skBezerkHPPercentage;
  static const float skMaxGroundShakeRadius;
  static const float skGroundShakeDecayPerMeter;
  static const float skGroundShakeDuration;
  static const float skFadeOutTime;
  static const float skSpectralScalePercent;
  static const float skNearDeathPercent;
  static const float skMaxShaderCycleSpeed;
  static const int skMinSpawnedMetroids;
  static const int skMaxSpawnedMetroids;
  static const char* skLockOnLctr;
  static const char* skEyesFx;
  static const char* skHeadFx;
  static const SSphereJointInfo skSphereJointList[1];
  static const CColor4f skDamageFlashColor;

  CMetroidPrimeStage2MP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                         const CTransform4f& xf, const CModelDataMP1& mData,
                         const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
                         CObjectId particle1, CDamageInfoMP1 dInfo, CObjectId electric,
                         CObjectId sfx, CObjectId particle2, CObjectId id1, CObjectId id2);
  ~CMetroidPrimeStage2MP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Halt(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void JumpBack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Skid(CStateManager& mgr, EStateMsg msg, float dt) override;
  void FadeIn(CStateManager& mgr, EStateMsg msg, float dt) override;
  void FadeOut(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool HasPatrolPath(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool CoverFind(CStateManager& mgr, float arg) override;
  bool ShouldTaunt(CStateManager& mgr, float arg) override;
  bool ShouldCrouch(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;

  void SetupCollisionManager(CStateManager& mgr);
  void FixTranslationDampening(float p1);
  void UpdateSummonType(CStateManager& mgr);
  void PlayPainSound(CStateManager& mgr);
  void AddSphereCollisionList(const SSphereJointInfo* joints, int count,
                              rstl::vector< SJointCollisionDescriptionMP1 >& descs);
  void SetupHealthInfo(CStateManager& mgr);
  void UpdateHealthInfo(CStateManager& mgr);
  void UpdateVisibleSpectrum(float dt, CStateManager& mgr);
  void UpdateNumActiveMetroids(CStateManager& mgr);
  void SetBrainIntensityPhase(CStateManager& mgr, float p2);
  void ActivateHeadFx(CStateManager& mgr, bool active);
  const CTransform4f& GetCreatureTransform(CStateManager& mgr) const;
  void KillActiveMetroids(CStateManager& mgr);
  bool CanSummonToPosition(const CTransform4f& xf, CStateManager& mgr);
  void CreateShockWave(CStateManager& mgr, const CShockWaveInfoMP1& info);
  void BlastShake(float magnitude, CStateManager& mgr);
  void SpawnPhazonPool(CStateManager& mgr);
  void SetBrainIntensityDriverId(TUniqueId p1);
  int GetMaxSpawnCount(CStateManager& mgr);
  void StartSpectralFade(CStateManager& mgr);
  uint GetAvoidanceStep(CStateManager& mgr, bool allowBackward);
  void StepToPosition(const CVector3f& position);
  CRayCastResultMP1 GetGroundContactPoint(CStateManager& mgr);

private:
  NEffectUtils::SExternalDataHelper mExternalData;
  TLockedToken< CGenDescription > mParticleDesc;
  CPathFindSearchAdapterMP1 mSearchPath;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgr;
  rstl::single_ptr< CElementGen > mElementGen;
  CObjectId mParticle1;
  CObjectId mElectric;
  CTransform4f mSpawnXf;
  CDamageInfoMP1 mShockWaveDamage;
  CVector3f mSpaceWarpPos;
  float mHpThreshold;
  float mHpFraction;
  float mPhaseAlpha;
  float mBaseScale;
  float mMaxScale;
  float mMorphT;
  int mDamagePhase;
  int mCurrentVisorPhase;
  int mPreviousVisorPhase;
  int mSpawnedAiCount;
  int mMinAttackInterval;
  int mMaxAttackInterval;
  int mAttackCounter;
  int mNextAttackThreshold;
  int mMaxSpawnedCount;
  uint mStepDirection;
  TUniqueId mBossUtilityWaypointId;
  TUniqueId mLockOnTargetCollider;
  CAudioHandle mSfxHandle;
  CObjectId mSfxId;
  bool mIsProjectileAttacking : 1;
  bool mCanAttack : 1;
  bool mIsPhaseTransitioning : 1;
  bool mIsSpaceWarping : 1;
  bool mIsVisible : 1;
  bool mCanSpawnAi : 1;
  bool mIsMorphing : 1;
  bool mHasEventStarted : 1;
  bool mSpawnToggle : 1;
  bool mAttackRefused : 1;
  CObjectId xa44_;
  CObjectId xa54_;
  TUniqueId mBrainIntensityDriverId;
  char xa68_[0x18];

  friend struct SMetroidPrimeStage2MP1Layout;
};
CHECK_SIZEOF(CMetroidPrimeStage2MP1, 0xa80);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SMetroidPrimeStage2MP1Layout {
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mExternalData, 0x7f0);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mParticleDesc, 0x828);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mSearchPath, 0x840);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mCollisionActorMgr, 0x948);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mParticle1, 0x958);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mSpawnXf, 0x978);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mShockWaveDamage, 0x9a8);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mSpaceWarpPos, 0x9d8);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mMorphT, 0x9f8);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mMinAttackInterval, 0xa0c);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mStepDirection, 0xa20);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mSfxHandle, 0xa2c);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mSfxId, 0xa30);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, xa44_, 0xa44);
  CHECK_OFFSETOF(CMetroidPrimeStage2MP1, mBrainIntensityDriverId, 0xa64);
};
#pragma clang diagnostic pop
