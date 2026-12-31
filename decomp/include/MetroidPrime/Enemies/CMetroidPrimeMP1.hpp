#pragma once
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CShadowProjectorMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CPoisonInfoMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CInputStream;
class CAnimScriptNotify;
struct SLdrIceAttackWeights_MP1Typedef;
struct SLdrIceAttack_MP1Typedef;
struct SLdrIcePQAttack_MP1Typedef;
struct SLdrIceVulnerability_MP1Typedef;
struct SLdrIdleCameraShakeData_MP1Typedef;
struct SLdrMetroidPrimeData_MP1Typedef;

struct CMetroidPrimeIceAttackMP1 {
  explicit CMetroidPrimeIceAttackMP1(const SLdrIceAttack_MP1Typedef& properties);

  CObjectId GetParticle1() const { return mParticle1; }
  CObjectId GetParticle2() const { return mParticle2; }
  CObjectId GetParticle3() const { return mParticle3; }

  CObjectId mParticle1;
  CObjectId mParticle2;
  CObjectId mParticle3;
  CDamageInfoMP1 mDamage;
  float x60_;
  float x64_;
  SPlayerFrozenStateDataShip1 mFrozenState;
  CObjectId xa8_;
  CObjectId xb8_;
};
CHECK_SIZEOF(CMetroidPrimeIceAttackMP1, 0xc8);

struct CMetroidPrimeParasiteQueenAttackMP1 {
  explicit CMetroidPrimeParasiteQueenAttackMP1(const SLdrIcePQAttack_MP1Typedef& properties);

  CBeamInfoMP1 mBeamInfo;
  CObjectId mWeapon;
  CDamageInfoMP1 mDamage;
  CWeaponAssetInfoMP1 mAssets;
  float x150_;
  CDamageInfoMP1 x154_;
  CObjectId x184_;
};
CHECK_SIZEOF(CMetroidPrimeParasiteQueenAttackMP1, 0x194);

class CMetroidPrimeMP1 : public CPatternedMP1 {
public:
  // Prime's four colors: what hurts the face.
  enum EVulnerabilities {
    kV_Power,
    kV_Ice,
    kV_Wave,
    kV_Plasma,
  };

  enum EAttackType : int { kAT_Unknown0 }; // its values are not known yet

  // How likely each attack is.
  class CMetroidPrimeAttackWeights {
  public:
    explicit CMetroidPrimeAttackWeights(const SLdrIceAttackWeights_MP1Typedef& properties);

    float GetAttackWeight(EAttackType type) const;

  private:
    static rstl::reserved_vector< float, 14 >
    LoadAttackWeights(const SLdrIceAttackWeights_MP1Typedef& properties);

    rstl::reserved_vector< float, 14 > mWeights;
  };

  struct CVulnerabilityEntry {
    explicit CVulnerabilityEntry(const SLdrIceVulnerability_MP1Typedef& properties);

    CDamageVulnerabilityMP1 mVulnerability;
    CColor4f mColor;
    int x78_[2];
  };

  // Something for the missiles to aim at.
  class CMissileTarget : public CPhysicsActorMP1 {
  public:
    inline explicit CMissileTarget(const CEntityInfoMP1& info)
    : CPhysicsActorMP1(info, CTransform4f::skIdentity, CModelDataMP1(),
                       CMaterialListMP1(kMT_Target, kMT_ExcludeFromRadar),
                       CAABox(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f)),
                       SMoverData(1.f), CActorParametersMP1(), 0.3f, 0.1f) {}
    ~CMissileTarget() override {}
  };

  enum ETractorbeamPosition : int {};

  typedef rstl::reserved_vector< CVulnerabilityEntry, 4 > TVulnerabilities;
  typedef rstl::reserved_vector< CMetroidPrimeParasiteQueenAttackMP1, 4 > TBeams;

  CMetroidPrimeMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                   const CModelDataMP1& model, const CPatternedInfoMP1& pInfo,
                   const CActorParametersMP1& actorParms, int stage,
                   const CCameraShakeDataMP1& shakeData1, const CCameraShakeDataMP1& shakeData2,
                   const CCameraShakeDataMP1& shakeData3,
                   const CMetroidPrimeIceAttackMP1& iceAttack, CObjectId particle1,
                   const TBeams& beams, const CObjectId& beamSound, float beamSoundVolume,
                   CObjectId weapon1, const CDamageInfoMP1& damage1,
                   const CCameraShakeDataMP1& shakeData4, CObjectId weapon2,
                   const CDamageInfoMP1& damage2, const CCameraShakeDataMP1& shakeData5,
                   const CPoisonInfoMP1& poisonInfo, const CDamageInfoMP1& damage3,
                   const CCameraShakeDataMP1& shakeData6, CObjectId particle2, CObjectId swoosh,
                   CObjectId particle3, CObjectId particle4, int shadowSize, float shadowOpacity,
                   const TVulnerabilities& vulnerabilities);
  ~CMetroidPrimeMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId other, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  CTransform4f GetAudioEmitterTransform() const override;
  void SelectTarget(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Run(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Active(CStateManager& mgr, EStateMsg msg, float arg) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float arg) override;
  void CoverAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Suck(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Approach(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float arg) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Growth(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Land(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool TooClose(CStateManager& mgr, float arg) override;
  bool InMaxRange(CStateManager& mgr, float arg) override;
  bool PlayerSpot(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldDoubleSnap(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool ShouldJumpBack(CStateManager& mgr, float arg) override;
  bool Stuck(CStateManager& mgr, float arg) override;
  bool CoverCheck(CStateManager& mgr, float arg) override;
  bool CoverFind(CStateManager& mgr, float arg) override;
  bool CoveringFire(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool AttackOver(CStateManager& mgr, float arg) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;
  bool ShouldFlinch(CStateManager& mgr, float arg) override;
  bool ShouldRetreat(CStateManager& mgr, float arg) override;
  bool ShouldCrouch(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;
  bool AIStage(CStateManager& mgr, float arg) override;
  bool StartAttack(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;
  bool CodeTrigger(CStateManager& mgr, float arg) override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void SetFunctorsActive(CStateManager& mgr, bool p2);
  void SetupEyeTracking();
  void CreateCollisionActors(CStateManager& mgr);
  void SetFaceVulnerable(CStateManager& mgr, bool enable);
  void EnableEyeTracking(CStateManager& mgr, bool active);
  void CreateParasiteQueenProjectile(CStateManager& mgr);
  void CreateMissileTarget(CStateManager& mgr);
  void EnableTractorBeams(CStateManager& mgr, bool enable);
  void CreateTractorBeamVisorObject(CStateManager& mgr);
  void AttachToRelayInRoom(CStateManager& mgr, const TAreaId& areaId);
  void ForwardScriptMsgs(EScriptObjectState state, CStateManager& mgr) const;
  static void OnScriptEvent(void* p1, const CAnimScriptNotify& p2);
  void RemoveParasiteQueenProjectile(CStateManager& mgr);
  void DeleteMissileTarget(CStateManager& mgr);
  void DeleteTractorBeamVisorObject(CStateManager& mgr);
  void DoContactDamage(TUniqueId id, CStateManager& mgr);
  void DoFaceHitCheck(TUniqueId uid, CStateManager& mgr);
  void DoBodyHitCheck(TUniqueId p1, CStateManager& mgr);
  void LaunchEnergyBall(CStateManager& mgr);
  void EnableParasiteQueenProjectile(CStateManager& mgr, bool enable);
  void UpdateRoomTransition(CStateManager& mgr);
  void UpdateEyeTracking(CStateManager& mgr, float dt);
  void UpdateCollision(CStateManager& mgr, float dt);
  void UpdateFaceHealth(CStateManager& mgr);
  void UpdateTargetColor(CStateManager& mgr, float dt);
  void UpdateAdditiveHeadAnimation(float dt);
  void UpdateParasiteQueenProjectile(CStateManager& mgr, float dt);
  void UpdateTractorBeams(float dt, CStateManager& mgr);
  void UpdateEnergyBall(CStateManager& mgr, float dt);
  void UpdateMissileTarget(CStateManager& mgr, float dt);
  void UpdateUnderbodyDamage(CStateManager& mgr);
  void UpdateTimers(float dt);
  void UpdateFire(CStateManager& mgr, float dt);
  void UpdateElectricity(CStateManager& mgr, float dt);
  void ResetFaceHealth(CStateManager& mgr);
  void SetFaceVulnerability(CStateManager& mgr, EVulnerabilities vulnerability, bool enable);
  void SetTargetColor(const CColor4f& color, CStateManager& mgr);
  void ChangeFaceVulnerability(CStateManager& mgr);
  void ResetAttackDistribution(CStateManager& mgr);
  void EnableElectrocution(CStateManager& mgr, bool enable);
  void EnableFire(CStateManager& mgr, bool enable);
  CVector3f GetPlayerPosJumpCapped(CStateManager& mgr);
  void RS14_CreatePQBeamAudioEmitter();
  void ForwardScriptMsgs_VunlerabilityCriteria(NScriptMsg::EScriptEvent p1,
                                               CStateManager& mgr) const;
  void RS14_DestroyPQBeamAudioEmitter();
  bool CanJump(CStateManager& mgr, float distance);
  TUniqueId FindBestAttackWaypoint(CStateManager& mgr, bool forward);
  bool RoomHasRelay(const CStateManager& mgr, const TAreaId& areaId) const;
  void UpdateDataFromRelay(CStateManager& mgr);
  void FindAttachedEnergyBalls(CStateManager& mgr);
  TUniqueId GetConnectedRelayObject(CStateManager& mgr, EScriptObjectState state,
                                    EScriptObjectMessage msg);
  int SeverityForAttackType(EAttackType attack) const;
  pas::ELocomotionType SeverityForLocomotionType(EAttackType attack) const;
  bool CanTransitionFromReady(EAttackType attack);
  void PickNextAttack(CStateManager& mgr, int attack);
  void NormalizeAttackDistribution();
  float GetDistributedAttackWeight(const CMetroidPrimeAttackWeights& weights, int attack) const;
  void PickNextMajorAttack(CStateManager& mgr);
  int GetActiveEnergyBallCount(CStateManager& mgr);
  void UpdateMouthHealth(CStateManager& mgr);
  void SetMouthLockOn(CStateManager& mgr, bool p2);
  void UpdateFaceLockOnChange(CStateManager& mgr);
  void RemoveFaceLockOn(CStateManager& mgr);
  void ResetFaceLockOn(CStateManager& mgr);
  void ResetMouthHealth(CStateManager& mgr);
  void EnableTractorBeamVisorEffect(CStateManager& mgr, bool enable);
  void UpdateTractorBeamFX(const CVector3f& from, const CVector3f& to, ETractorbeamPosition index,
                           float width, float height, float phase);
  void PushPlayer(CStateManager& mgr, const CVector3f& direction, float dt);
  CVector3f GetRoomCenter(CStateManager& mgr);
  void ResetMissileTarget(CStateManager& mgr);
  void ResetAttackTimeOut(CStateManager& mgr);
  void TryScripted(CStateManager& mgr, int arg);

  // The sound of the fire or the electricity on it. The game inlines this; the name is a guess.
  inline void PlayStatusSound(bool enable, const CObjectId& id);

private:
  static const float skColorChangeTime;
  static const int skMaxProjectiles;
  static const float skMaxReadyTransitionTime;
  static const float skMaxTractorBeamTransitionTime;
  static const float skMaxDrillerTransitionTime;
  static const float skMaxParasiteQueenBeamTransitionTime;
  static const float skMaxClawTransitionTime;
  static const float skMaxEnergyBallTransitionTime;
  static const float skMaxLungeTransitionTime;
  static const float skMaxWalkTransitionTime;
  static const float skLungeApproachDistance;
  static const float skTractorBeamAttachTime;
  static const float skFreezeDuration;
  static const float skShockDuration;
  static const float skFlameDuration;
  static const float skFirstPersonSuckForce;
  static const float skLockOnSuckForce;
  static const float skThirdPersonSuckForce;
  static const float skPlayerOffGroundDuringTractorBeamDistance;
  static const float skAvoidMissilesFast;
  static const float skAvoidMissilesSlow;
  static const float skLungDistance;
  static const float skFaceRadius[4]; // for each vulnerability
  static const float skLungeJumpDistances[3];
  static const float skClawStrikeDistance;
  static const float skLungeBackJumpDistance;
  static const float skLongLungBackJumpDistance;
  static const float skDefaultRunSpeed;
  static const float skFastRunSpeed;
  static const float skPlasmaBallBuildupTime;

  NEffectUtils::SExternalDataHelper mExternalData;
  TUniqueId mRelayId;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionManager;
  int x838_;
  uint x83c_;
  uint x840_;
  uint x844_;
  uint x848_;
  bool x84c_;
  float mDeflectSoundTime;
  TVulnerabilities mVulnerabilities;
  rstl::reserved_vector< CBoneTrackingMP1, 6 > mEyeTracking;
  CHealthInfoMP1 mFaceHealth;
  float xbd0_;
  TUniqueId mHeadColActor;
  int xbd8_;
  int xbdc_;
  CColor4f mBeamColor;
  CColor4f xbf0_;
  CColor4f xc00_;
  float xc10_;
  int mHeadUpAdditiveBodyAnimIndex;
  float xc18_;
  float xc1c_;
  bool xc20_0_ : 1;
  bool xc20_1_ : 1;
  bool xc20_2_ : 1;
  bool xc20_3_ : 1;
  bool xc20_4_ : 1;
  CVector3f mUnderbodyMin;
  CVector3f mUnderbodyMax;
  float xc3c_;
  bool xc40_0_ : 1;
  int xc44_;
  int xc48_;
  float xc4c_;
  float xc50_;
  float xc54_;
  int xc58_;
  CMetroidPrimeIceAttackMP1 mIceAttack;
  rstl::reserved_vector< CBeamInfoMP1, 4 > mBeamInfos;
  rstl::reserved_vector< CProjectileInfoMP1, 4 > mPlasmaInfos;
  rstl::reserved_vector< TUniqueId, 4 > mPlasmaProjectileIds;
  rstl::reserved_vector< CWeaponAssetInfoMP1, 4 > mBeamAssets;
  rstl::reserved_vector< CObjectId, 4 > x12a8_;
  rstl::reserved_vector< rstl::pair< float, CDamageInfoMP1 >, 4 > x12ec_;
  TToken< CGenDescription > x13c0_;
  rstl::auto_ptr< CElementGen > x13d0_;
  int mCurPlasmaProjectile;
  float x13e4_;
  CVector3f x13e8_;
  CVector3f x13f4_;
  bool x1400_;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mBeamSound;
  CAudioHandle mBeamSoundHandle;
  float mBeamSoundVolume;
  CProjectileInfoMP1 x1428_;
  CCameraShakeDataMP1 x1470_;
  CProjectileInfoMP1 x1580_;
  CCameraShakeDataMP1 x15c8_;
  CPoisonInfoMP1 mPoisonInfo;
  TUniqueId mMissileTarget;
  uint x1784_;
  CDamageInfoMP1 x1788_;
  CCameraShakeDataMP1 x17b8_;
  TToken< CElectricDescription > x18c8_;
  rstl::auto_ptr< CParticleElectric > x18d8_;
  float x18e8_;
  float x18ec_;
  CAudioHandle x18f0_;
  bool x18f4_;
  bool x18f5_;
  rstl::reserved_vector< TToken< CGenDescription >, 2 > x18f8_;
  rstl::reserved_vector< TToken< CSwooshDescription >, 2 > x1920_;
  rstl::reserved_vector< rstl::auto_ptr< CElementGen >, 2 > x1948_;
  rstl::reserved_vector< rstl::auto_ptr< CParticleSwoosh >, 2 > x1970_;
  TToken< CGenDescription > x1998_;
  TToken< CGenDescription > x19a8_;
  rstl::auto_ptr< CElementGen > x19b8_;
  rstl::reserved_vector< float, 2 > x19c8_;
  rstl::reserved_vector< float, 2 > x19d4_;
  TUniqueId mBillboardId;
  TUniqueId x19e4_;
  float x19e8_;
  CHealthInfoMP1 x19ec_;
  bool x19f8_0_ : 1;
  bool x19f8_1_ : 1;
  bool x19f8_2_ : 1;
  bool x19f8_3_ : 1;
  rstl::reserved_vector< CObjectId, 4 > x19fc_;
  rstl::reserved_vector< TUniqueId, 2 > mEnergyBallIds;
  float x1a4c_;
  int x1a50_;
  float x1a54_;
  float x1a58_;
  float x1a5c_;
  float x1a60_;
  CCameraShakeDataMP1 x1a68_;
  rstl::reserved_vector< CMetroidPrimeAttackWeights, 4 > mAttackWeights;
  int mNextAttack;
  rstl::reserved_vector< float, 14 > mAttackDistribution;
  CRandom16 x1cac_;
  CCameraShakeDataMP1 x1cb0_;
  CCameraShakeDataMP1 x1dc0_;
  float mShadowOpacity;
  rstl::single_ptr< CShadowProjectorMP1 > mShadow;
  short x1ee0_;
  TAreaId x1ee4_;
  int x1ee8_;
  CObjectId x1eec_;
  bool x1efc_0_ : 1;
  bool x1efc_1_ : 1;

  friend struct SMetroidPrimeMP1Layout;
};
CHECK_SIZEOF(CMetroidPrimeMP1, 0x1f00);

// Nothing calls these two any more; the fields' names are those of what they make.
class CMetroidPrimeCameraShakeAxisDataEnvelopeMP1 {
public:
  CCameraShakeEnvelope CreateCameraShakeEnvelopeData() const;

private:
  float mAttackTime;
  float mSustainTime;
  float mDuration;
  float mMagnitude;
};

class CMetroidPrimeCameraShakeAxisDataMP1 {
public:
  CCameraShakeAxisData CreateCameraShakeAxisData() const;

private:
  bool mUseModulation;
  CMetroidPrimeCameraShakeAxisDataEnvelopeMP1 mAM;
  CMetroidPrimeCameraShakeAxisDataEnvelopeMP1 mFM;
};

// How the camera shakes, as the level's data has it.
struct CMetroidPrimeCameraShakeDataMP1 {
  CCameraShakeDataMP1 CreateCameraShakeData() const;

  bool mUseDistance;
  float mDuration;
  float mSfxDist;
  CCameraShakeAxisData mShakerX;
  CCameraShakeAxisData mShakerY;
  CCameraShakeAxisData mShakerZ;
  NCameraShakeDataMP1::ECameraShakerOverrideType mOverrideType;
  NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection mRotationDirection;
  float mOverrideDuration;
  float mOverrideDistance;
  float mOverrideMagnitude;
  float mOscillationMagnitude;
  float mOscillationPeriod;
  float xec_;
  float xf0_;
  float xf4_;
  bool mUseOverride;
  bool mUseRotation;
};
CHECK_SIZEOF(CMetroidPrimeCameraShakeDataMP1, 0x100);

struct CMetroidPrimeDataMP1 {
  CMetroidPrimeDataMP1(const SLdrMetroidPrimeData_MP1Typedef& properties, const CObjectId& areaId);
  CMetroidPrimeDataMP1(const CMetroidPrimeDataMP1& other);
  ~CMetroidPrimeDataMP1();
  CMetroidPrimeDataMP1& operator=(const CMetroidPrimeDataMP1& other);

  static uint VerifyExportCount(CInputStream& in);
  static CMetroidPrimeMP1::TBeams
  LoadParasiteQueenBeams(const SLdrMetroidPrimeData_MP1Typedef& properties);
  static CMetroidPrimeMP1::TVulnerabilities
  LoadVulnerabilities(const SLdrMetroidPrimeData_MP1Typedef& properties);
  static CCameraShakeDataMP1 BuildCameraShakeData(const SLdrIdleCameraShakeData_MP1Typedef& data);

  CPatternedInfoMP1 mPatternedInfo;
  CActorParametersMP1 mActorParms;
  int mStage;
  CCameraShakeDataMP1 mShakeData1;
  CCameraShakeDataMP1 mShakeData2;
  CCameraShakeDataMP1 mShakeData3;
  CMetroidPrimeIceAttackMP1 mIceAttack;
  CObjectId mParticle1;
  CMetroidPrimeMP1::TBeams mBeams;
  CObjectId mBeamSound;
  float mBeamSoundVolume;
  CObjectId mWeapon1;
  CDamageInfoMP1 mDamage1;
  CCameraShakeDataMP1 mShakeData4;
  CObjectId mWeapon2;
  CDamageInfoMP1 mDamage2;
  CCameraShakeDataMP1 mShakeData5;
  CPoisonInfoMP1 mPoisonInfo;
  CDamageInfoMP1 mDamage3;
  CCameraShakeDataMP1 mShakeData6;
  CObjectId mParticle2;
  CObjectId mSwoosh;
  CObjectId mParticle3;
  CObjectId mParticle4;
  int mShadowSize;
  float mShadowOpacity;
  CMetroidPrimeMP1::TVulnerabilities mVulnerabilities;
  rstl::optional_object< NMaterialInstance::CVariableBindingKey > mVariable;
};
CHECK_SIZEOF(CMetroidPrimeDataMP1, 0x13f8);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SMetroidPrimeMP1Layout {
  CHECK_OFFSETOF(CMetroidPrimeMP1, mExternalData, 0x7f0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mRelayId, 0x828);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mCollisionManager, 0x830);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x838_, 0x838);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mDeflectSoundTime, 0x850);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mVulnerabilities, 0x854);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mEyeTracking, 0xa58);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mFaceHealth, 0xbc4);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mHeadColActor, 0xbd4);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mBeamColor, 0xbe0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mHeadUpAdditiveBodyAnimIndex, 0xc14);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mUnderbodyMin, 0xc24);
  CHECK_OFFSETOF(CMetroidPrimeMP1, xc3c_, 0xc3c);
  CHECK_OFFSETOF(CMetroidPrimeMP1, xc58_, 0xc58);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mIceAttack, 0xc5c);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mBeamInfos, 0xd24);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mPlasmaInfos, 0xf58);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mPlasmaProjectileIds, 0x1080);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mBeamAssets, 0x1094);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x12a8_, 0x12a8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x12ec_, 0x12ec);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x13c0_, 0x13c0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x13d0_, 0x13d0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mCurPlasmaProjectile, 0x13e0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1400_, 0x1400);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mBeamSound, 0x1404);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mBeamSoundHandle, 0x1420);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1428_, 0x1428);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1470_, 0x1470);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1580_, 0x1580);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x15c8_, 0x15c8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mPoisonInfo, 0x16d8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mMissileTarget, 0x1780);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1788_, 0x1788);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x17b8_, 0x17b8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x18c8_, 0x18c8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x18d8_, 0x18d8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x18f0_, 0x18f0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x18f8_, 0x18f8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1920_, 0x1920);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1948_, 0x1948);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1970_, 0x1970);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1998_, 0x1998);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x19a8_, 0x19a8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x19b8_, 0x19b8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x19c8_, 0x19c8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mBillboardId, 0x19e0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x19ec_, 0x19ec);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x19fc_, 0x19fc);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mEnergyBallIds, 0x1a40);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1a4c_, 0x1a4c);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1a68_, 0x1a68);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mAttackWeights, 0x1b78);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mNextAttack, 0x1c6c);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mAttackDistribution, 0x1c70);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1cac_, 0x1cac);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1cb0_, 0x1cb0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1dc0_, 0x1dc0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mShadowOpacity, 0x1ed0);
  CHECK_OFFSETOF(CMetroidPrimeMP1, mShadow, 0x1ed8);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1ee4_, 0x1ee4);
  CHECK_OFFSETOF(CMetroidPrimeMP1, x1eec_, 0x1eec);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mActorParms, 0x1f0);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mStage, 0x2a0);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mShakeData1, 0x2a8);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mIceAttack, 0x5d8);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mBeams, 0x6b0);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mBeamSound, 0xd04);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mWeapon1, 0xd18);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mShakeData4, 0xd58);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mWeapon2, 0xe68);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mShakeData5, 0xea8);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mPoisonInfo, 0xfb8);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mDamage3, 0x1060);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mShakeData6, 0x1090);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mParticle2, 0x11a0);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mShadowSize, 0x11e0);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mVulnerabilities, 0x11e8);
  CHECK_OFFSETOF(CMetroidPrimeDataMP1, mVariable, 0x13ec);
};
#pragma clang diagnostic pop
