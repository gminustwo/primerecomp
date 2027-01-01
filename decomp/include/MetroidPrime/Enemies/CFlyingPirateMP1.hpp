#pragma once
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/Enemies/CBurstFireMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedBreadCrumbMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFlyingPirateRagDollMP1;
struct SLdrFlyingPirateMP1;

class CFlyingPirateDataMP1 {
  friend class CFlyingPirateMP1;

public:
  CFlyingPirateDataMP1(const SLdrFlyingPirateMP1& properties, const CObjectId& assets);

private:
  float mMaxCoverDistance;
  float mHearingDistance;
  uint mType;
  CProjectileInfoMP1 mGunProjectileInfo;
  CObjectId mGunSfx;
  CProjectileInfoMP1 mAltProjectileInfo1;
  CProjectileInfoMP1 mAltProjectileInfo2;
  float mKnockBackDelay;
  float mFlyingHeight;
  TLockedToken< CGenDescription > mParticleGenDesc;
  CDamageInfoMP1 mDInfo;
  float x148_;
  float x14c_;
  float x150_;
  float x154_;
  CObjectId mRagDollSfx1;
  CObjectId mRagDollSfx2;
  float mCoverCheckChance;
  float x17c_;
  float x180_;
  CObjectId mParticleGen1;
  CObjectId mParticleGen2;
  CObjectId mParticleGen3;
  CObjectId mKnockBackSfx;
  CObjectId mDeathSfx;
  float mAggressionChance;
  float x1d8_;
  float mProjectileHomingDistance;
  float x1e0_;
};
CHECK_SIZEOF(CFlyingPirateDataMP1, 0x1e8);

class CFlyingPirateMP1 : public CPatternedMP1 {
public:
  CFlyingPirateMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                   const CModelDataMP1& mData, const CActorParametersMP1& actParms,
                   const CPatternedInfoMP1& pInfo, const SLdrFlyingPirateMP1& p7);
  ~CFlyingPirateMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void KnockBack(const CVector3f& pos, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  bool IsListening() const override;
  bool Listen(const CVector3f& pos, EListenNoiseType type) override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Walk(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float dt) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float dt) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Jump(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Explode(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dodge(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Land(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Bounce(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool Attacked(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool PatternOver(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool Stuck(CStateManager& mgr, float arg) override;
  bool Landed(CStateManager& mgr, float arg) override;
  bool HearShot(CStateManager& mgr, float arg) override;
  bool HearPlayer(CStateManager& mgr, float arg) override;
  bool CoverCheck(CStateManager& mgr, float arg) override;
  bool CoverFind(CStateManager& mgr, float arg) override;
  bool LineOfSight(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool ShouldDodge(CStateManager& mgr, float arg) override;
  bool ShouldRetreat(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float arg) override;
  bool ShouldStep() const override;
  void MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound p2) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  float GetGravityConstant() const override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void SquadAdd(CStateManager& mgr);
  void SetFunctorsActive(CStateManager& mgr, bool p2);
  void SquadRemove(CStateManager& mgr);
  void SetJetPackPower(CStateManager& mgr, bool p2, float p3);
  void HackLieOnGround();
  void SetLandingSmoke(CStateManager& mgr, bool p2);
  void CheckForProjectiles(CStateManager& mgr);
  bool LineOfSightTest(CStateManager& mgr, const CVector3f& start, const CVector3f& end,
                       const CMaterialListMP1& exclude);
  void UpdateCantSeePlayer(CStateManager& mgr);
  CVector3f AvoidActors(CStateManager& mgr);
  pas::EStepDirection GetDodgeDirection(CStateManager& mgr, float arg);
  CVector3f GetTargetPos(CStateManager& mgr);
  bool CanFireMissiles(CStateManager& mgr);
  void UpdateAvoidanceStuckTimer(CStateManager& mgr, float p2);
  bool FireProjectile(CStateManager& mgr, float dt);

  friend class CFlyingPirateRagDollMP1;

public:
  bool IsAquaPirate() const { return mIsAquaPirate; }
  float GetFloatingGravityConstant() const { return skFluidGravityConstant; }

private:
  static const SBurst skBurstsFlying[];
  static const SBurst skBurstsFlyingOOV[];
  static const SBurst skBurstsLanded[];
  static const SBurst skBurstsLandedOOV[];
  static const SBurst* skBursts[];
  static const float skGravityConstant;
  static const float skScubaGravityConstant;
  static const float skFluidGravityConstant;
  static const float skPathFindLookAhead;
  static const float skDragFactor;
  static const float skSpiralRotationSpeed;
  static const float skShotErrorCompensationRange;
  static const int skJetPackSizeIndex;
  static const int skJetPackSpeedIndex;
  static const float skJetPackSizeMin;
  static const float skJetPackSizeMax;
  static const float skJetPackSpeedMin;
  static const float skJetPackSpeedMax;
  static const rstl::string skJetPackName;
  static const rstl::string skScubaGearName;
  static const rstl::string skScubaBubblesName;
  static const rstl::string skJetPackSparksName;
  static const rstl::string skJetPackLandingSmokeName;
  static const rstl::string skEyeParticlesName;

  NEffectUtils::SExternalDataHelper mParticleData;
  CFlyingPirateDataMP1 mData;
  rstl::reserved_vector< TLockedToken< CGenDescription >, 3 > mParticleGenDescs;
  rstl::reserved_vector< rstl::auto_ptr< CElementGen >, 3 > mParticleGens;
  bool mIsFlyingPirate : 1;
  bool mIsAquaPirate : 1;
  bool mHearShot : 1;
  bool mCanPatrol : 1;
  bool x6a0_4_ : 1;
  bool mCheckForProjectiles : 1;
  bool x6a0_6_ : 1;
  bool mCantSeePlayer : 1;
  bool mPrevInCineCam : 1;
  bool x6a1_1_ : 1;
  bool mIsAttackingObject : 1;
  bool x6a1_3_ : 1;
  bool x6a1_4_ : 1;
  bool mIsMoving : 1;
  bool mSpinToDeath : 1;
  bool mStopped : 1;
  bool mAggressive : 1;
  bool mAggressionChecked : 1;
  bool mJetpackActive : 1;
  bool mSparksActive : 1;
  bool x6a2_4_ : 1;
  TUniqueId mCurrentCoverPoint;
  TUniqueId mId2;
  CPathFindSearchAdapterMP1 mPathFindSearch;
  float x78c_;
  int x790_;
  float mInitialHealth;
  CSegId mHeadSegId;
  int x79c_;
  CLookTrackingMP1 mLookTracking;
  float x7d8_;
  int x7dc_;
  CSegId mGunSegId;
  float x7e4_;
  TUniqueId mTargetId;
  CBurstFireMP1 mBurstFire;
  pas::EStepDirection mDodgeDirection;
  float mHeight;
  float x854_;
  float x858_;
  TUniqueId mAttackObjectId;
  float x860_;
  rstl::reserved_vector< CSegId, 2 > mMissileSegments;
  float x86c_;
  CVector3f x870_;
  CVector3f x87c_;
  float x888_;
  float mRagDollTimer;
  TUniqueId mTeamAiMgr;
  float mPitchBend;
  float x898_;
  rstl::single_ptr< CFlyingPirateRagDollMP1 > mRagDoll;
  TUniqueId mPatrolTarget;
  float xd44_;
  CPatternedBreadCrumbMP1 mBreadCrumb;
  float xd58_;
  CObjectId mSounds[11]; // x438_ to x4d8_ of the properties
  CAudioHandle mSoundHandle;

  friend struct SFlyingPirateMP1Layout;
};
CHECK_SIZEOF(CFlyingPirateMP1, 0xe40);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFlyingPirateMP1Layout {
  CHECK_OFFSETOF(CFlyingPirateMP1, mData, 0x828);
  CHECK_OFFSETOF(CFlyingPirateMP1, mParticleGenDescs, 0xa10);
  CHECK_OFFSETOF(CFlyingPirateMP1, mParticleGens, 0xa60);
  CHECK_OFFSETOF(CFlyingPirateMP1, mCurrentCoverPoint, 0xa9c);
  CHECK_OFFSETOF(CFlyingPirateMP1, mPathFindSearch, 0xaa8);
  CHECK_OFFSETOF(CFlyingPirateMP1, mLookTracking, 0xbc8);
  CHECK_OFFSETOF(CFlyingPirateMP1, mBurstFire, 0xc38);
  CHECK_OFFSETOF(CFlyingPirateMP1, mAttackObjectId, 0xcf0);
  CHECK_OFFSETOF(CFlyingPirateMP1, mRagDoll, 0xd38);
  CHECK_OFFSETOF(CFlyingPirateMP1, mBreadCrumb, 0xd48);
  CHECK_OFFSETOF(CFlyingPirateMP1, mSoundHandle, 0xe0c);
};
#pragma clang diagnostic pop
