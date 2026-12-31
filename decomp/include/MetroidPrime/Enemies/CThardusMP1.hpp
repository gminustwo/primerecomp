#pragma once
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTexture;

class CThardusMP1 : public CPatternedMP1 {
public:
  enum EThardusState { kTS_Invalid = -1, kTS_Zero, kTS_Retreat, kTS_Patrol };
  enum EUpdateMaterialMode { kUMM_Add, kUMM_Remove };
  struct SRockProjectileOffset {
    const char* name;
    float x;
    float y;
    float z;
  };
  class CThardusSomething {
  public:
    CThardusSomething()
    : x0_(kInvalidUniqueId)
    , x4_(CVector3f::skZeroVector)
    , x10_0_(false) {}

  public:
    TUniqueId x0_;
    CVector3f x4_;
    bool x10_0_ : 1;
  };

  CThardusMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
              const CModelDataMP1& mData, const CActorParametersMP1& actParms,
              const CPatternedInfoMP1& pInfo, bool p7, const rstl::vector< CModelDataMP1 >& models1,
              const rstl::vector< CModelDataMP1 >& models2, CObjectId p10, CObjectId p11,
              CObjectId p12, CObjectId p13, float f1, float f2, float f3, float f4, float f5,
              float f6, CObjectId p20, CObjectId p21, CObjectId p22, CObjectId p23, CObjectId p24,
              CObjectId p25, const SPlayerFrozenStateDataShip1& p26, CObjectId p27, CObjectId p28,
              CObjectId p29, CObjectId p30, CObjectId p31, CObjectId p32, CObjectId p33);
  ~CThardusMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  CTransform4f GetAudioEmitterTransform() const override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Shuffle(CStateManager& mgr, EStateMsg msg, float arg) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Suck(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Explode(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Growth(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Faint(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool PathFound(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool PatternOver(CStateManager& mgr, float arg) override;
  bool HasAttackPattern(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool HitSomething(CStateManager& mgr, float arg) override;
  bool HearPlayer(CStateManager& mgr, float arg) override;
  bool CoverBlown(CStateManager& mgr, float arg) override;
  bool CoveringFire(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool AttackOver(CStateManager& mgr, float arg) override;
  bool ShouldTaunt(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;
  bool StartAttack(CStateManager& mgr, float arg) override;
  bool CodeTrigger(CStateManager& mgr, float arg) override;
  bool IsDizzy(CStateManager& mgr, float arg) override;
  bool ShouldCallForBackup(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;

  void RenderThermalSpot(const CStateManager& mgr, float t) const;
  const char* GetDamageableRockJointName(uint p1) const;
  void InitializeCollisionManagers(CStateManager& mgr);
  void SetThardusState(CThardusMP1::EThardusState state, CStateManager& mgr);
  void ComputeNumberOfRangedAttacks(CStateManager& mgr);
  void GetWaypoints(CScriptWaypointMP1& waypoint, CStateManager& mgr,
                    rstl::reserved_vector< TUniqueId, 16 >& p3);
  void ExposeDestroyableRock(CStateManager& mgr, uint index);
  void
  AddParticleEffect(CStateManager& mgr, const CVector3f& pos,
                    const TLockedToken< CGenDescription >& p3,
                    rstl::single_ptr< CElementGen, rstl::single_ptr_details::default_traits >& p4);
  bool IsEnraged() const;
  void ShakeScreen(CStateManager& mgr, const CVector3f& pos, float magnitude, float distance,
                   float duration);
  void UpdateThermalFlash(CStateManager& mgr, float dt);
  void SummonIceStorm(CStateManager& mgr);
  void UpdateDestroyableRockPositions(CStateManager& mgr);
  void UpdateDestroyableRockCollisionActors(CStateManager& mgr);
  void UpdateNonDestroyableCollisionActorMaterials(CThardusMP1::EUpdateMaterialMode mode,
                                                   EMaterialTypesMP1 material, CStateManager& mgr);
  void UpdateExcludeList(const CCollisionActorManagerMP1& colMgr,
                         CThardusMP1::EUpdateMaterialMode mode, EMaterialTypesMP1 material,
                         CStateManager& mgr);
  void UpdateRollOffset(CStateManager& mgr, float p2);
  void UpdateTotalHealth(CStateManager& mgr);
  void UpdateParticleEffect(
      rstl::single_ptr< CElementGen, rstl::single_ptr_details::default_traits >& p1, float p2);
  void ComputeNextRangedAttack(CStateManager& mgr);
  CVector2f GetRepulsorSteering(CStateManager& mgr);
  void EndBigThermalFlash(CStateManager& mgr);
  void ComputeNewRangedAttack(CStateManager& mgr);
  CVector3f ComputePatrolDest(CStateManager& mgr);
  CVector3f GetNextPatrolDest(const CStateManager& mgr);
  void RenderParticleEffect(
      const CStateManager& mgr,
      const rstl::single_ptr< CElementGen, rstl::single_ptr_details::default_traits >& p2) const;
  CPatternedCollisionUtilsMP1::SSphereJointInfo GetDamageableSphereJointInfo(uint p1) const;
  void AddSphereCollisionList(const CPatternedCollisionUtilsMP1::SSphereJointInfo* joints,
                              int count, rstl::vector< SJointCollisionDescriptionMP1 >& list);
  void SetMaterialProperties(rstl::single_ptr< CCollisionActorManagerMP1,
                                               rstl::single_ptr_details::default_traits >& colMgr,
                             CStateManager& mgr);
  void AddAABoxCollisionList(const CPatternedCollisionUtilsMP1::SAABoxJointInfo* joints, int count,
                             rstl::vector< SJointCollisionDescriptionMP1 >& list);
  void CacheNonDestroyableCollisionActorIds(const CCollisionActorManagerMP1& colMgr);
  bool IsDamageableRockIndexOverridden(uint p1) const;
  const char* GetDamageableRockCollisionJointName(uint p1) const;
  void KnockBackNow(CStateManager& mgr);
  void BecomeEnraged(CStateManager& mgr);
  void MinorKnockBackNow(CStateManager& mgr);
  CVector2f GetSteeringVector(CStateManager& mgr, float dt);
  void StartTimedThermalFlash(CStateManager& mgr, float duration, const CActorMP1& actor);
  void BeginFlash(CStateManager& mgr, const CActorMP1& actor);
  void StartBigThermalFlash(CStateManager& mgr, const CActorMP1& actor);
  void ShakePlayer(CStateManager& mgr, float intensity);
  bool CanLockOnToRockProjectiles(const CStateManager& mgr) const;
  void DestroyAllDestroyableRocks(CStateManager& mgr);

public:
  int GetThermalFlashState() const { return mThermalFlashState; }

  static const float skTurnThreshold;
  static const float skMeleeAttackRange;
  static const int skMaxConsecutiveMeleeAttacks;
  static const int skMaxConsecutiveRangedAttacks;
  static const int skMinConsecutiveRangedAttacks;
  static const float skStagingPointProximityThreshold;
  static const float skPlayerDirectionVelocityDotThreshold;
  static const float skRockProjectileDownwardOffset;
  static const float skRockProjectileAttackDelayTime;
  static const float skRockProjectileGetupDelayTime;
  static const int skDeadRocksNeededToTriggerStorm;
  static const float skMaxGroundShakeRadius;
  static const float skGroundShakeDuration;
  static const float skGroundShakeAmount;
  static const float skDistanceFromWallBeforeTurning;
  static const int skNumWaypointsToFollow;
  static const float skMinimumDistanceToWaypoint;
  static const CVector3f skThardusRayCastOffset;
  static const float skIceWaveProbability;
  static const float skIceWaveProbabilityForBall;
  static const float skRockProjectileProbability;
  static const float skChanceToRepeatRangedAttack;
  static const float skEnragedAnimSpeedScalar;
  static const float skRollingShakeTime;
  static const float skRollingShakeDuration;
  static const float skRollingShakeAmount;
  static const float skAttackDelayTime;
  static const float skMinDistanceToWaypoint;
  static const float skEffectScaleModifier;
  static const float skMaxRockProjectileLeftOffset;
  static const float skMinNumRockProjectilesNormal;
  static const int skMaxNumRockProjectilesNormal;
  static const float skMinNumRockProjectilesEnraged;
  static const float skSplineLookAhead;
  static const int skMaxRumbleScriptEffects;
  static const float skThermalFlashRampUpTime;
  static const float skThermalFlashRampDownTime;
  static const float skThermalFlashFullTimeRockShot;
  static const float skThermalFlashFullTimeRockExplodes;
  static const float skShockwaveRadius;
  static const float skShockwaveKnockbackPower;
  static const float skChanceForShockwave;
  static const float skThermalHeatThardus;
  static const float skThermalHeatCurrentRock;
  static const float skThermalHeatOtherRocks;
  static const float skThermalHeatExposedRock;
  static const float skSlowDownDist;
  static const float skPlayerGunDisableTime;
  static const int skMaxPickupWaypoints;
  static const int skMinPickupsPerRumble;
  static const int skMaxPickupsPerRumble;
  static const float skMinPickupDistanceToPlayer;
  static const float skStompRadius;
  static const float skStompGroundBaseForce;
  static const float skStompGroundUpForce;
  static const float skStompGroundRadialForce;
  static const float skMaxRepeatRangedAttacks;
  static const float skChanceToRollWhileEnraged;
  static const uchar skMaxBoostballHints;
  static const char* const skDamageableRockJointNameList[7];
  static const char* const skOverrideDamageableRockJointNameList[7];
  static const char* const skDamageableRockCollisionJointNameList[7];
  static const char* const skOverrideDamageableRockCollisionJointNameList[7];
  static const SRockProjectileOffset skRockProjectileOffsets[6];
  static const CPatternedCollisionUtilsMP1::SSphereJointInfo skDamageableSphereJointInfoList[7];
  static const CPatternedCollisionUtilsMP1::SSphereJointInfo
      skOverrideDamageableSphereJointInfoList[7];
  static const CPatternedCollisionUtilsMP1::SSphereJointInfo skNonDamageableSphereJointInfoList[5];
  static const CPatternedCollisionUtilsMP1::SAABoxJointInfo skAABoxJointInfoList[2];
  static const CStringHashedCase skHeadRockNameStr;
  static const CHealthInfoMP1 skNonDestroyableRockHealthInfo;

private:
  uint x7f0_;
  TUniqueId x7f4_;
  uint x7f8_;
  uint x7fc_;
  rstl::reserved_vector< rstl::reserved_vector< TUniqueId, 16 >, 2 > mPatrolWaypoints;
  int x88c_;
  bool mHeardPlayer;
  rstl::vector< CModelDataMP1 > x898_;
  rstl::vector< CModelDataMP1 > x8a8_;
  int mStateProg;
  rstl::single_ptr< CCollisionActorManagerMP1 > mRockColliders;
  rstl::single_ptr< CCollisionActorManagerMP1 > x8c8_;
  rstl::single_ptr< CCollisionActorManagerMP1 > x8d0_;
  TUniqueId mProjectileId;
  CObjectId x8dc_;
  CObjectId x8ec_;
  CObjectId x8fc_;
  CGuid mProjectileEditorId;
  rstl::vector< TUniqueId > mDestroyableRocks;
  rstl::vector< TUniqueId > x930_;
  CObjectId x940_;
  rstl::vector< TUniqueId > mNonDestroyableActors;
  EThardusState x960_;
  uint mCurrentRock;
  CVector2f x968_;
  int x970_;
  int x974_;
  uint x978_;
  rstl::reserved_vector< TUniqueId, 16 > mRepulsors;
  bool x9c0_;
  bool x9c1_;
  uint x9c4_;
  float x9c8_;
  float x9cc_;
  float x9d0_;
  float x9d4_;
  float x9d8_;
  float x9dc_;
  float x9e0_;
  float x9e4_;
  rstl::vector< bool > mDestroyedRocks;
  NEffectUtils::SExternalDataHelper mParticleData;
  TLockedToken< CGenDescription > xa30_;
  rstl::single_ptr< CElementGen > xa48_;
  TLockedToken< CGenDescription > xa50_;
  rstl::single_ptr< CElementGen > xa68_;
  TLockedToken< CGenDescription > xa70_;
  rstl::single_ptr< CElementGen > xa88_;
  CObjectId xa90_;
  CObjectId xaa0_;
  CObjectId xab0_;
  SPlayerFrozenStateDataShip1 xac0_;
  uint xb00_;
  float xb04_;
  CThardusSomething xb08_[4];
  CVector3f xb58_;
  CObjectId xb64_;
  CObjectId xb74_;
  CObjectId xb84_;
  CObjectId xb94_;
  CTransform4f mStartTransform;
  uint xbd4_;
  rstl::vector< TUniqueId > xbd8_;
  rstl::vector< TUniqueId > mTimers;
  float xbf8_;
  float xbfc_;
  float xc00_;
  int mThermalFlashState;
  bool xc08_;
  CVector3f xc0c_;
  CVector3f xc18_;
  CVector3f xc24_;
  CPathFindSearchAdapterMP1 mPathFindSearch;
  bool xd38_;
  CVector3f xd3c_;
  CVector3f xd48_;
  bool xd54_;
  signed char mCurPatrolPath;
  signed char mCurPatrolPathWaypoint;
  rstl::vector< TUniqueId > mWaypoints;
  bool xd68_;
  bool xd69_;
  rstl::vector< float > mRockHealths;
  rstl::optional_object< CToken > mFlareTexture;
  rstl::single_ptr< CStreamedGeometrySceneNodeMPTProxy, NSceneNodeProxy::graveyard_traits >
      mGeometry;
  TUniqueId mCurrentRockId;
  CVector3f mCurrentRockPos;
  bool xdb0_;
  bool xdb1_;
  bool xdb2_;
  bool xdb3_;
  bool xdb4_;
  bool xdb5_;
  uint xdb8_;
  float xdbc_;
  uint xdc0_;
  bool mInitialized;
  bool xdc5_;
  CVector3f xdc8_;
  bool mDoCodeTrigger;
  uchar xdd5_;
  bool xdd6_;
  ushort xdd8_; // counts the rocks it made
  int mBallRollNode;
  bool xde0_;
  CVector3f xde4_;
  CObjectId xdf0_;
  CObjectId xe00_;
  bool xe10_;

  friend struct SThardusMP1Layout;
};
CHECK_SIZEOF(CThardusMP1, 0xe40);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SThardusMP1Layout {
  CHECK_OFFSETOF(CThardusMP1, mPatrolWaypoints, 0x800);
  CHECK_OFFSETOF(CThardusMP1, mProjectileEditorId, 0x90c);
  CHECK_OFFSETOF(CThardusMP1, mRepulsors, 0x97c);
  CHECK_OFFSETOF(CThardusMP1, mParticleData, 0x9f8);
  CHECK_OFFSETOF(CThardusMP1, xac0_, 0xac0);
  CHECK_OFFSETOF(CThardusMP1, mStartTransform, 0xba4);
  CHECK_OFFSETOF(CThardusMP1, mThermalFlashState, 0xc04);
  CHECK_OFFSETOF(CThardusMP1, mPathFindSearch, 0xc30);
  CHECK_OFFSETOF(CThardusMP1, mFlareTexture, 0xd80);
  CHECK_OFFSETOF(CThardusMP1, mCurrentRockId, 0xda0);
  CHECK_OFFSETOF(CThardusMP1, xe10_, 0xe10);
};
#pragma clang diagnostic pop
