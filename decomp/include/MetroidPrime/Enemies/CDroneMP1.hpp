#pragma once
#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CVisorFlareMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedBreadCrumbMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDroneMP1 : public CPatternedMP1 {
public:
  CDroneMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info, const CTransform4f& xf,
            const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
            const CActorParametersMP1& aParms, CPatternedMP1::EMovementType moveType,
            CPatternedMP1::EColliderType collider, CBodyStateInfoMP1::EBodyType bodyType,
            const CDamageInfoMP1& dInfo1, CObjectId aId1, const CDamageInfoMP1& dInfo2, float f1,
            CObjectId aId2, rstl::vector< CVisorFlareMP1::CFlareDefMP1 > flares, float f2, float f3,
            float f4, float f5, float f6, float f7, float f8, float f9, float f10, float f11,
            float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19,
            float f20, CObjectId crscId, float f21, float f22, float f23, float f24, CObjectId p40,
            bool b1, CObjectId p42, CObjectId p43, CObjectId p44, CObjectId p45, CObjectId p46,
            rstl::single_ptr< CParticleGen >&& p47);
  ~CDroneMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                        const CVector3f& dir,
                                                        const CDamageInfoMP1& p4) const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& p4,
                                                         int p5) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  rstl::ncrc_ptr< CCollidableObject > GetCollisionPrimitive() const override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float p3) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPlayer(CStateManager& mgr, EStateMsg msg, float p3) override;
  void TargetCover(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Active(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Flee(CStateManager& mgr, EStateMsg msg, float p3) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool Leash(CStateManager& mgr, float p2) override;
  bool InRange(CStateManager& mgr, float p2) override;
  bool SpotPlayer(CStateManager& mgr, float p2) override;
  bool AnimOver(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  bool HearShot(CStateManager& mgr, float p2) override;
  bool CoverCheck(CStateManager& mgr, float p2) override;
  bool LineOfSight(CStateManager& mgr, float p2) override;
  bool AttackOver(CStateManager& mgr, float p2) override;
  bool ShouldFire(CStateManager& mgr, float p2) override;
  bool ShouldMove(CStateManager& mgr, float p2) override;
  bool CodeTrigger(CStateManager& mgr, float p2) override;
  void Burn(CStateManager& mgr, float p2, float p3) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  virtual void BuildNearList(EMaterialTypesMP1 includeMat, EMaterialTypesMP1 excludeMat,
                             float radius, rstl::reserved_vector< TUniqueId, 1024 >& p4,
                             CStateManager& mgr);
  virtual void SetLightEnabled(CStateManager& mgr, bool active);
  virtual void SetVisorFlareEnabled(CStateManager& mgr, bool active);
  virtual void UpdateVisorFlare(CStateManager& mgr);
  virtual int PathFindGetFlags() const;

  // The name is a guess.
  inline void SetShieldDriverId(TUniqueId id) { xb90_ = id; }

  void SquadAdd(CStateManager& mgr) const;
  void SquadRemove(CStateManager& mgr) const;
  void UpdateTouchBounds(CStateManager& mgr, float radius);
  void FireProjectile(CStateManager& mgr, const CTransform4f& xf);
  void SetLaserActive(CStateManager& mgr, int laserIdx, bool active);
  bool HitShield(const CVector3f& dir) const;
  void LaunchProjectile(const CTransform4f& xf, CStateManager& mgr) const;
  void UpdateLaser(CStateManager& mgr, float dt);
  void UpdateScanner(CStateManager& mgr, float dt);
  void UpdateWaterRipples(CStateManager& mgr) const;
  void UpdateThermal(CStateManager& mgr, float dt);
  void UpdatePitchBend(float dt);
  void UpdateCollisionSphere();
  void AvoidOtherAIs(CStateManager& mgr);
  CVector3f RS14_ComposeImpulseVector(CStateManager& mgr, const CVector3f& p2, float p3,
                                      float p4) const;

private:
  static const float skThermalFlashRampUpTime;
  static const float skThermalFlashRampDownTime;
  static const float skThermalFlashTime;
  static const float skHoverPitchBend;
  static const float skMovePitchBend;
  static const float skDodgePitchBend;
  static const float skKnockBackPitchBend;
  static const float skPitchAdjustTime;
  static const float skWaterRippleDistance;
  static const float skRippleWaitTime;
  static const float skSplashSize;
  static const float skHitProb;
  static const char* const skBeaconName;
  static const char* const skRightGunLocator;
  static const char* const skLeftGunLocator;

  CObjectId mLaserParticlesId; // 0x7f0
  TLockedToken< CCollisionResponseData > mCollisionResponse;
  rstl::single_ptr< CParticleGen > x818_;
  TUniqueId mVisorFlareId; // 0x820
  rstl::vector< CVisorFlareMP1::CFlareDefMP1 > mFlares;
  pas::EStepDirection mPrevDodgeDir; // 0x838
  CDamageInfoMP1 mDamageInfo;
  CDamageInfoMP1 mLaserDamageInfo;
  float x89c_;
  float x8a0_;
  float x8a4_;
  float x8a8_;
  float x8ac_;
  float x8b0_;
  float x8b4_;
  float x8b8_;
  mutable float mShieldTime;
  float mTurnSpeed;
  float x8c4_;
  float x8c8_;
  float x8cc_;
  float x8d0_;
  float x8d4_;
  float x8d8_;
  float x8dc_;
  float x8e0_;
  float x8e4_;
  float x8e8_;
  float x8ec_;
  float x8f0_;
  float x8f4_;
  float x8f8_;
  float x8fc_;
  float x900_;
  float x904_;
  float x908_;
  float x90c_;
  float x910_;
  float x914_;
  float x918_;
  float x91c_;
  float x920_;
  float x924_;
  float x928_;
  float x92c_;
  float x930_;
  float x934_;
  float x938_;
  float x93c_;
  float x940_;
  CVector3f x944_;
  CVector3f x950_;
  TUniqueId mTeamMgr;                             // 0x95c
  rstl::ncrc_ptr< CCollidableObject > mColSphere; // 0x960
  CPathFindSearchAdapterMP1 mPathFind;
  CPatternedBreadCrumbMP1 mBreadCrumb; // 0xa78
  CAxisAngle xa88_;
  CVector3f xa94_;
  CVector3f mLightPos;
  float xaac_;
  float xab0_;
  float xab4_;
  float xab8_;
  float mTouchRadius;
  int xac0_;
  CObjectId mLaserSfx; // 0xac4
  CObjectId xad4_;
  CObjectId xae4_;
  CObjectId xaf4_;
  CObjectId xb04_;
  CObjectId xb14_;
  CAudioHandle mLaserSfxHandle; // 0xb24
  rstl::reserved_vector< TUniqueId, 2 > mLaserIds;
  rstl::reserved_vector< CVector3f, 2 > mLasersStart;
  rstl::reserved_vector< CVector3f, 2 > mLasersEnd;
  rstl::reserved_vector< float, 2 > mLasersTime;
  rstl::reserved_vector< bool, 2 > mActiveLasers;
  rstl::single_ptr< CModelDataMP1 > mShieldModel; // 0xb80
  short xb88_;
  uint xb8a_0_ : 3;
  uint xb8a_3_ : 3;
  bool mWaveHit : 1;
  bool xb8a_7_ : 1;
  bool xb8a_8_ : 1;
  bool xb8a_9_ : 1;
  bool xb8a_10_ : 1;
  bool mCodeTrigger : 1;
  bool mVisible : 1;
  bool mAttackOver : 1;
  bool xb8a_14_ : 1;
  bool xb8a_15_ : 1;
  bool xb8a_16_ : 1;
  TUniqueId xb90_;
  float xb94_;
  float xb98_;
  float xb9c_;

  friend struct SDroneMP1Layout;
};
CHECK_SIZEOF(CDroneMP1, 0xbc0);

struct SDroneMP1Layout {
  CHECK_OFFSETOF(CDroneMP1, mLaserParticlesId, 0x7f0);
  CHECK_OFFSETOF(CDroneMP1, mFlares, 0x828);
  CHECK_OFFSETOF(CDroneMP1, mDamageInfo, 0x83c);
  CHECK_OFFSETOF(CDroneMP1, x89c_, 0x89c);
  CHECK_OFFSETOF(CDroneMP1, x944_, 0x944);
  CHECK_OFFSETOF(CDroneMP1, mPathFind, 0x970);
  CHECK_OFFSETOF(CDroneMP1, mLaserSfx, 0xac4);
  CHECK_OFFSETOF(CDroneMP1, mLaserIds, 0xb28);
  CHECK_OFFSETOF(CDroneMP1, mShieldModel, 0xb80);
  CHECK_OFFSETOF(CDroneMP1, xb90_, 0xb90);
};
