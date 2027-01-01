#pragma once
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CShadowProjectorMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrRidleyMP1;

// What the level's data says about Ridley.
struct CRidleyDataMP1 {
  explicit CRidleyDataMP1(const SLdrRidleyMP1& properties);

  CObjectId mBreastPlateModel;
  CObjectId mBreastPlateArmorModel;
  CObjectId mLandEffect;
  float x30_;
  float x34_;
  float x38_;
  float x3c_;
  CObjectId x40_;
  CDamageInfoMP1 x50_;
  CBeamInfoMP1 mBeamInfo;
  CObjectId mBeamSound;
  float mBeamSoundPosition;
  CObjectId x120_;
  CObjectId x130_;
  CDamageInfoMP1 x140_;
  CCameraShakeDataMP1 x170_;
  CObjectId x280_;
  CDamageInfoMP1 x290_;
  CCameraShakeDataMP1 x2c0_;
  CObjectId x3d0_;
  CDamageInfoMP1 x3e0_;
  CCameraShakeDataMP1 x410_;
  float x520_;
  float x524_;
  CDamageInfoMP1 x528_;
  float x558_;
  CDamageInfoMP1 x55c_;
  float x58c_;
  CDamageInfoMP1 x590_;
  float x5c0_;
  CObjectId mElectric;
  float x5d4_;
  CObjectId x5d8_;
  CDamageInfoMP1 x5e8_;
  CMayaSpline mWingDisintegration;
  float mShadowOpacity;
  CObjectId x654_;
};
CHECK_SIZEOF(CRidleyDataMP1, 0x668);

class CRidleyMP1 : public CPatternedMP1 {
public:
  CRidleyMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
             const CModelDataMP1& model, const CPatternedInfoMP1& pInfo,
             const CActorParametersMP1& actParms, const SLdrRidleyMP1& properties);
  ~CRidleyMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& p4,
                                                         int p5) const override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  CTransform4f GetAudioEmitterTransform() const override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void JumpBack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void DoubleSnap(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float arg) override;
  void CoverAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void FadeOut(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flee(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Hurled(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Jump(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Explode(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Approach(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float arg) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Land(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Bounce(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Attacked(CStateManager& mgr, float arg) override;
  bool TooClose(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldDoubleSnap(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool HitSomething(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool AttackOver(CStateManager& mgr, float arg) override;
  bool ShouldTaunt(CStateManager& mgr, float arg) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;
  bool ShouldDodge(CStateManager& mgr, float arg) override;
  bool ShouldRetreat(CStateManager& mgr, float arg) override;
  bool ShouldCrouch(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  bool SetAIStage(CStateManager& mgr, float arg) override;
  bool AIStage(CStateManager& mgr, float arg) override;
  bool ShouldStrafe(CStateManager& mgr, float arg) override;
  bool BounceFind(CStateManager& mgr, float arg) override;
  bool IsDizzy(CStateManager& mgr, float arg) override;
  float GetGravityConstant() const override;

  void SetBodyDamageReactionDriverId(TUniqueId id);
  void DeliverScriptMessage(CStateManager& mgr, TUniqueId target, EScriptObjectMessage msg) const;
  void SetupCollisionManagers(CStateManager& mgr);
  CColor4f GetRedDamageColor(uint stage) const;
  void SetStage3Immunity(CStateManager& mgr);
  void ActivateWingElectricity(float duration, bool spread);
  CColor4f GetYellowDamageColor() const;
  void ActivateBeam(CStateManager& mgr);
  void DeactivateBeam(CStateManager& mgr, bool reset);
  int GetCinematicBombingRunRandomSeed() const;
  void SetStage3ThroatVulnerability(CStateManager& mgr);
  void SetStage2Vulnerability(CStateManager& mgr) const;
  void SetStage3BreastVulnerability(CStateManager& mgr);
  void ScaleCollisionSpheres(CStateManager& mgr, float scale) const;
  void UpdateBeam(CStateManager& mgr, float dt);
  float GetBeamSphereCastRadius() const;
  void UpdateWingElectricity(CStateManager& mgr, float dt);
  CParticleGen* GetWingElectricGenAnyInstance() const;
  void RandomSpeedUp(CStateManager& mgr);
  void RandomSlowDown() const;
  void ConstrainToHenge(CStateManager& mgr, float dt);
  void UpdateFlight(CStateManager& mgr, float dt);
  void UpdateWingDisintegration(float dt);
  void Fly(const CVector3f& direction, float speed, float dt);
  void FacePlayer(CStateManager& mgr, float dt) const;
  void PushPlayer(CStateManager& mgr) const;
  CVector3f AdjustForMouthTilt(const CTransform4f& xf, const CVector3f& position) const;
  void ChooseStage2Attack(CStateManager& mgr);
  void ChooseStage3Attack(CStateManager& mgr);
  bool CanJumpAttack() const;
  // The game inlines this; the name is a guess.
  inline void SetShadowEnabled(bool enabled) { mShadowEnabled = enabled; }

private:
  // Two bones and how thick the tail is between them.
  struct STailJoint {
    const char* mFrom;
    const char* mTo;
    float mRadius;
  };
  struct SSphereJoint {
    const char* mName;
    float mRadius;
  };

  static const float skMouthLocatorRotation;
  static const float skHeadTrackAngle;
  static const float skHeadTrackSpeedLaserRun;
  static const float skHeadTrackSpeedLaserSweep;
  static const float skDragFactor;
  static const float skCollisionActorMass;
  static const float skCollisionActorHealth;
  static const float skPopupDistance;
  static const float skDodgeDistance;
  static const float skLandHeight;
  static const float skWingHeight;
  static const float skGravityConstant;
  static const float skMinPerspScale;
  static const float skMinPerspDist;
  static const float skMaxPerspDist;
  static const float skLaserTurnRate;
  static const float skLaserMoveRate;
  static const float skMaxLaserAcceleration;
  static const float skLaserAccelerationSpeed;
  static const float skRadarRange;
  static const float skRadarHalfHeight;
  static const int skCinematicBombingRunRandomSeed;
  static const float skBeamSphereCastRadius;
  static const STailJoint skTailJointList[4];
  static const rstl::string skBreastPlateSegName;
  static const rstl::string skMouthSegName;
  static const rstl::string skHeadSegName;
  static const rstl::string skRootSegName;
  static const CColor4f skYellowDamageColor;
  static const CColor4f skRedDamageColorStage2;
  static const CColor4f skRedDamageColorStage3;
  static const SSphereJoint skSphereJointList[10];
  static const CDamageVulnerabilityMP1 skNoRadiusDamageVulnerability;
  static const CDamageVulnerabilityMP1 skMouthDamageVulnerability;

  NEffectUtils::SExternalDataHelper mExternalData;
  CRidleyDataMP1 mData;
  rstl::single_ptr< CCollisionActorManagerMP1 > mTailCollision;
  rstl::single_ptr< CCollisionActorManagerMP1 > mBodyCollision;
  TUniqueId mHeadId;
  TUniqueId mBreastPlateId;
  TLockedToken< CGenDescription > mLandEffect;
  CModelDataMP1 mBreastPlateModel;
  CModelDataMP1 mBreastPlateArmorModel;
  CSegId mBreastPlateSegId;
  uint x1054_0_ : 1;
  uint x1054_1_ : 1;
  uint x1054_2_ : 1;
  uint x1054_3_ : 1;
  uint x1054_4_ : 1;
  uint x1054_5_ : 1;
  uint x1054_6_ : 1;
  uint x1054_7_ : 1;
  uint x1054_8_ : 1;
  uint x1054_9_ : 1;
  uint x1054_10_ : 1;
  uint x1054_11_ : 1;
  uint mShotAt : 1;
  uint x1054_13_ : 1;
  uint x1054_14_ : 1;
  uint x1054_15_ : 1;
  uint x1054_16_ : 1;
  uint x1054_17_ : 1;
  uint x1054_18_ : 1;
  uint mShadowEnabled : 1;
  uint x1054_20_ : 1;
  uint x1054_21_ : 1;
  uint x1054_22_ : 1;
  uint x1054_23_ : 1;
  uint x1054_24_ : 1;
  uint x1054_25_ : 1;
  uint x1054_26_ : 1;
  uint x1054_27_ : 1;
  uint x1054_28_ : 1;
  uint x1054_29_ : 1;
  uint x1054_30_ : 1;
  uint x1054_31_ : 1;
  CTransform4f x1058_;
  float x1088_;
  float x108c_;
  float x1090_;
  float x1094_;
  CAABox x1098_;
  float x10b0_;
  float x10b4_;
  float x10b8_;
  float x10bc_;
  CVector3f x10c0_;
  CVector3f x10cc_;
  int x10d8_;
  int x10dc_;
  int x10e0_;
  float x10e4_;
  float x10e8_;
  float x10ec_;
  float x10f0_;
  float x10f4_;
  float x10f8_;
  CSegId x10fc_;
  CBoneTrackingMP1 mHeadTracking;
  TUniqueId mPlasmaProjectile;
  CProjectileInfoMP1 x1140_;
  CSegId mHeadSegId;
  CSegId mMouthSegId;
  CTransform4f x1190_;
  CVector3f x11c0_;
  CVector3f x11cc_;
  float x11d8_;
  float x11dc_;
  CVector3f x11e0_;
  CVector3f x11ec_;
  CVector3f x11f8_;
  float x1204_;
  float x1208_;
  float x120c_;
  CProjectileInfoMP1 x1210_;
  CProjectileInfoMP1 x1258_;
  CProjectileInfoMP1 x12a0_;
  int mAiStage;
  float x12ec_;
  float x12f0_;
  float x12f4_;
  float x12f8_;
  uint x12fc_;
  int x1300_;
  int x1304_;
  CDamageInfoMP1 x1308_;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mBeamSound;
  CAudioHandle mBeamSoundHandle;
  CAudioHandle x1358_;
  int x135c_;
  int x1360_;
  float x1364_;
  float x1368_;
  int x136c_;
  int x1370_;
  float x1374_;
  float x1378_;
  TLockedToken< CElectricDescription > mElectricDesc;
  rstl::reserved_vector< rstl::auto_ptr< CParticleElectric >, 3 > mElectric;
  TLockedToken< CParticleElectric2Description > mElectric2Desc;
  rstl::reserved_vector< rstl::auto_ptr< CParticleElectric2 >, 3 > mElectric2;
  rstl::reserved_vector< CSegId, 30 > mWingBoneIds;
  float x149c_;
  CAudioHandle x14a0_;
  rstl::reserved_vector< CSegId, 3 > x14a4_;
  rstl::reserved_vector< int, 3 > x14b4_;
  rstl::single_ptr< CShadowProjectorMP1 > mShadow;
  bool x14d0_;
  CRandom16 x14d4_;
  float x14d8_;
  float x14dc_;
  bool x14e0_0_ : 1;
  bool x14e0_1_ : 1;
  CObjectId x14e4_;
  rstl::optional_object< CRandom16 > x14f4_;
  rstl::optional_object< CTransform4f > x14fc_;
  bool x1530_;
  TUniqueId mBodyDamageReactionDriverId;
  rstl::optional_object< CTransform4f > x1538_;
  bool x156c_;

  friend struct SRidleyMP1Layout;
};
CHECK_SIZEOF(CRidleyMP1, 0x1580);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SRidleyMP1Layout {
  CHECK_OFFSETOF(CRidleyMP1, mExternalData, 0x7f0);
  CHECK_OFFSETOF(CRidleyMP1, mData, 0x828);
  CHECK_OFFSETOF(CRidleyMP1, mTailCollision, 0xe90);
  CHECK_OFFSETOF(CRidleyMP1, mHeadId, 0xea0);
  CHECK_OFFSETOF(CRidleyMP1, mLandEffect, 0xea8);
  CHECK_OFFSETOF(CRidleyMP1, mBreastPlateModel, 0xec0);
  CHECK_OFFSETOF(CRidleyMP1, mBreastPlateArmorModel, 0xf88);
  CHECK_OFFSETOF(CRidleyMP1, mBreastPlateSegId, 0x1050);
  CHECK_OFFSETOF(CRidleyMP1, x1058_, 0x1058);
  CHECK_OFFSETOF(CRidleyMP1, x1088_, 0x1088);
  CHECK_OFFSETOF(CRidleyMP1, x108c_, 0x108c);
  CHECK_OFFSETOF(CRidleyMP1, x1090_, 0x1090);
  CHECK_OFFSETOF(CRidleyMP1, x1094_, 0x1094);
  CHECK_OFFSETOF(CRidleyMP1, x1098_, 0x1098);
  CHECK_OFFSETOF(CRidleyMP1, x10b0_, 0x10b0);
  CHECK_OFFSETOF(CRidleyMP1, x10b4_, 0x10b4);
  CHECK_OFFSETOF(CRidleyMP1, x10b8_, 0x10b8);
  CHECK_OFFSETOF(CRidleyMP1, x10bc_, 0x10bc);
  CHECK_OFFSETOF(CRidleyMP1, x10c0_, 0x10c0);
  CHECK_OFFSETOF(CRidleyMP1, x10cc_, 0x10cc);
  CHECK_OFFSETOF(CRidleyMP1, x10d8_, 0x10d8);
  CHECK_OFFSETOF(CRidleyMP1, x10dc_, 0x10dc);
  CHECK_OFFSETOF(CRidleyMP1, x10e0_, 0x10e0);
  CHECK_OFFSETOF(CRidleyMP1, x10e4_, 0x10e4);
  CHECK_OFFSETOF(CRidleyMP1, x10e8_, 0x10e8);
  CHECK_OFFSETOF(CRidleyMP1, x10ec_, 0x10ec);
  CHECK_OFFSETOF(CRidleyMP1, x10f0_, 0x10f0);
  CHECK_OFFSETOF(CRidleyMP1, x10f4_, 0x10f4);
  CHECK_OFFSETOF(CRidleyMP1, x10f8_, 0x10f8);
  CHECK_OFFSETOF(CRidleyMP1, x10fc_, 0x10fc);
  CHECK_OFFSETOF(CRidleyMP1, mHeadTracking, 0x1100);
  CHECK_OFFSETOF(CRidleyMP1, mPlasmaProjectile, 0x113c);
  CHECK_OFFSETOF(CRidleyMP1, x1140_, 0x1140);
  CHECK_OFFSETOF(CRidleyMP1, mHeadSegId, 0x1188);
  CHECK_OFFSETOF(CRidleyMP1, mMouthSegId, 0x118c);
  CHECK_OFFSETOF(CRidleyMP1, x1190_, 0x1190);
  CHECK_OFFSETOF(CRidleyMP1, x11c0_, 0x11c0);
  CHECK_OFFSETOF(CRidleyMP1, x11cc_, 0x11cc);
  CHECK_OFFSETOF(CRidleyMP1, x11d8_, 0x11d8);
  CHECK_OFFSETOF(CRidleyMP1, x11dc_, 0x11dc);
  CHECK_OFFSETOF(CRidleyMP1, x11e0_, 0x11e0);
  CHECK_OFFSETOF(CRidleyMP1, x11ec_, 0x11ec);
  CHECK_OFFSETOF(CRidleyMP1, x11f8_, 0x11f8);
  CHECK_OFFSETOF(CRidleyMP1, x1204_, 0x1204);
  CHECK_OFFSETOF(CRidleyMP1, x1208_, 0x1208);
  CHECK_OFFSETOF(CRidleyMP1, x120c_, 0x120c);
  CHECK_OFFSETOF(CRidleyMP1, x1210_, 0x1210);
  CHECK_OFFSETOF(CRidleyMP1, x1258_, 0x1258);
  CHECK_OFFSETOF(CRidleyMP1, x12a0_, 0x12a0);
  CHECK_OFFSETOF(CRidleyMP1, mAiStage, 0x12e8);
  CHECK_OFFSETOF(CRidleyMP1, x12ec_, 0x12ec);
  CHECK_OFFSETOF(CRidleyMP1, x12f0_, 0x12f0);
  CHECK_OFFSETOF(CRidleyMP1, x12f4_, 0x12f4);
  CHECK_OFFSETOF(CRidleyMP1, x12f8_, 0x12f8);
  CHECK_OFFSETOF(CRidleyMP1, x12fc_, 0x12fc);
  CHECK_OFFSETOF(CRidleyMP1, x1300_, 0x1300);
  CHECK_OFFSETOF(CRidleyMP1, x1304_, 0x1304);
  CHECK_OFFSETOF(CRidleyMP1, x1308_, 0x1308);
  CHECK_OFFSETOF(CRidleyMP1, mBeamSound, 0x1338);
  CHECK_OFFSETOF(CRidleyMP1, mBeamSoundHandle, 0x1354);
  CHECK_OFFSETOF(CRidleyMP1, x1358_, 0x1358);
  CHECK_OFFSETOF(CRidleyMP1, x135c_, 0x135c);
  CHECK_OFFSETOF(CRidleyMP1, x1360_, 0x1360);
  CHECK_OFFSETOF(CRidleyMP1, x1364_, 0x1364);
  CHECK_OFFSETOF(CRidleyMP1, x1368_, 0x1368);
  CHECK_OFFSETOF(CRidleyMP1, x136c_, 0x136c);
  CHECK_OFFSETOF(CRidleyMP1, x1370_, 0x1370);
  CHECK_OFFSETOF(CRidleyMP1, x1374_, 0x1374);
  CHECK_OFFSETOF(CRidleyMP1, x1378_, 0x1378);
  CHECK_OFFSETOF(CRidleyMP1, mElectricDesc, 0x1380);
  CHECK_OFFSETOF(CRidleyMP1, mElectric, 0x1398);
  CHECK_OFFSETOF(CRidleyMP1, mElectric2Desc, 0x13d0);
  CHECK_OFFSETOF(CRidleyMP1, mElectric2, 0x13e8);
  CHECK_OFFSETOF(CRidleyMP1, mWingBoneIds, 0x1420);
  CHECK_OFFSETOF(CRidleyMP1, x149c_, 0x149c);
  CHECK_OFFSETOF(CRidleyMP1, x14a0_, 0x14a0);
  CHECK_OFFSETOF(CRidleyMP1, x14a4_, 0x14a4);
  CHECK_OFFSETOF(CRidleyMP1, x14b4_, 0x14b4);
  CHECK_OFFSETOF(CRidleyMP1, mShadow, 0x14c8);
  CHECK_OFFSETOF(CRidleyMP1, x14d0_, 0x14d0);
  CHECK_OFFSETOF(CRidleyMP1, x14d4_, 0x14d4);
  CHECK_OFFSETOF(CRidleyMP1, x14d8_, 0x14d8);
  CHECK_OFFSETOF(CRidleyMP1, x14dc_, 0x14dc);
  CHECK_OFFSETOF(CRidleyMP1, x14e4_, 0x14e4);
  CHECK_OFFSETOF(CRidleyMP1, x14f4_, 0x14f4);
  CHECK_OFFSETOF(CRidleyMP1, x14fc_, 0x14fc);
  CHECK_OFFSETOF(CRidleyMP1, x1530_, 0x1530);
  CHECK_OFFSETOF(CRidleyMP1, mBodyDamageReactionDriverId, 0x1534);
  CHECK_OFFSETOF(CRidleyMP1, x1538_, 0x1538);
  CHECK_OFFSETOF(CRidleyMP1, x156c_, 0x156c);
};
#pragma clang diagnostic pop
