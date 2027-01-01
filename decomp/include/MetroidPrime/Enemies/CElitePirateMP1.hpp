#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/Enemies/CEPGrenadeLauncherDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindBreadCrumbsMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrElitePirateMP1;
struct SLdrOmegaPirateMP1;

class CElitePirateDataMP1 {
public:
  explicit CElitePirateDataMP1(const SLdrElitePirateMP1& properties);
  explicit CElitePirateDataMP1(const SLdrOmegaPirateMP1& properties);

  float GetTauntInterval() const { return mTauntInterval; }
  float GetTauntVariance() const { return mTauntVariance; }
  float GetAttackChance() const { return mAttackChance; }
  float GetShotAtTime() const { return mShotAtTime; }
  float GetShotAtTimeVariance() const { return mShotAtTimeVariance; }
  float GetProjectileAttractionRadius() const { return mProjectileAttractionRadius; }
  CObjectId GetEnergyAbsorbParticleDescId() const { return mEnergyAbsorbParticleDescId; }
  const CObjectId& GetEnergyAbsorbSfxId() const { return mEnergyAbsorbSfxId; }
  const CActorParametersMP1& GetLauncherActParams() const { return mLauncherActParams; }
  const CAnimationParametersMP1& GetLauncherAnimParams() const { return mLauncherAnimParams; }
  const CObjectId& GetLauncherParticleGenDescId() const { return mLauncherParticleGenDescId; }
  const CObjectId& GetLauncherSfxId() const { return mLauncherSfxId; }
  const CObjectId& GetGrenadeModelId() const { return mGrenadeModelId; }
  const CDamageInfoMP1& GetGrenadeDamageInfo() const { return mGrenadeDamageInfo; }
  float GetLauncherHP() const { return mLauncherHp; }
  const CObjectId& GetGrenadeElementGenDescId1() const { return mGrenadeElementGenDescId1; }
  const CObjectId& GetGrenadeElementGenDescId2() const { return mGrenadeElementGenDescId2; }
  const CObjectId& GetGrenadeElementGenDescId3() const { return mGrenadeElementGenDescId3; }
  const CObjectId& GetGrenadeElementGenDescId4() const { return mGrenadeElementGenDescId4; }
  const SGrenadeVelocityInfoMP1& GetGrenadeVelocityInfo() const { return mGrenadeVelocityInfo; }
  const CEPGrenadeLaunchParmsMP1& GetGrenadeTrajectoryInfo() const {
    return mGrenadeTrajectoryInfo;
  }
  uint GetGrenadeNumBounces() const { return mGrenadeNumBounces; }
  const CObjectId& GetGrenadeBounceSfxId() const { return mGrenadeBounceSfxId; }
  const CObjectId& GetGrenadeExplodeSfxId() const { return mGrenadeExplodeSfxId; }
  const CObjectId& GetShockwaveParticleDescId() const { return mShockwaveParticleDescId; }
  const CDamageInfoMP1& GetShockwaveDamageInfo() const { return mShockwaveDamageInfo; }
  const CObjectId& GetX250() const { return x250_; }
  const CObjectId& GetShockwaveElectricDescId() const { return mShockwaveElectricDescId; }
  const CObjectId& GetShockwaveElectric2DescId() const { return mShockwaveElectric2DescId; }
  bool CanCallForBackup() const { return mCanCallForBackup; }
  bool IsFastWhenAttractingEnergy() const { return mFastWhenAttractingEnergy; }

private:
  float mTauntInterval;
  float mTauntVariance;
  float x8_;
  float xc_;
  float mAttackChance;
  float mShotAtTime;
  float mShotAtTimeVariance;
  float mProjectileAttractionRadius;
  CObjectId mEnergyAbsorbParticleDescId;
  CObjectId mEnergyAbsorbSfxId;
  CActorParametersMP1 mLauncherActParams;
  CAnimationParametersMP1 mLauncherAnimParams;
  CObjectId mLauncherParticleGenDescId;
  CObjectId mLauncherSfxId;
  CObjectId mGrenadeModelId;
  CDamageInfoMP1 mGrenadeDamageInfo;
  float mLauncherHp;
  CObjectId mGrenadeElementGenDescId1;
  CObjectId mGrenadeElementGenDescId2;
  CObjectId mGrenadeElementGenDescId3;
  CObjectId mGrenadeElementGenDescId4;
  SGrenadeVelocityInfoMP1 mGrenadeVelocityInfo;
  CEPGrenadeLaunchParmsMP1 mGrenadeTrajectoryInfo;
  uint mGrenadeNumBounces;
  CObjectId mGrenadeBounceSfxId;
  CObjectId mGrenadeExplodeSfxId;
  CObjectId mShockwaveParticleDescId;
  CDamageInfoMP1 mShockwaveDamageInfo;
  CObjectId x250_;
  CObjectId mShockwaveElectricDescId;
  CObjectId mShockwaveElectric2DescId;
  bool mCanCallForBackup;
  bool mFastWhenAttractingEnergy;
};
CHECK_SIZEOF(CElitePirateDataMP1, 0x288);

class CElitePirateMP1 : public CPatternedMP1 {
public:
  struct SJointInfo {
    const char* mFrom;
    const char* mTo;
    float mRadius;
    float mSeparation;
  };
  struct SSphereJointInfo {
    const char* mName;
    float mRadius;
  };
  enum EState {
    kState_Invalid = -1,
    kState_Zero = 0,
    kState_One = 1,
    kState_Two = 2,
    kState_Over = 3,
  };

  CElitePirateMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                  const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
                  const CElitePirateDataMP1& data);
  ~CElitePirateMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                        const CVector3f& p3,
                                                        const CDamageInfoMP1& p4) const override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float p2) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void TakeDamage(const CVector3f& p1, float p2) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Halt(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Run(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float p3) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SpecialAttack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void CallForBackup(CStateManager& mgr, EStateMsg msg, float p3) override;
  bool TooClose(CStateManager& mgr, float p2) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  bool InPosition(CStateManager& mgr, float p2) override;
  bool ShouldTurn(CStateManager& mgr, float p2) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool ShouldTaunt(CStateManager& mgr, float p2) override;
  bool ShouldFire(CStateManager& mgr, float p2) override;
  bool ShotAt(CStateManager& mgr, float p2) override;
  bool ShouldSpecialAttack(CStateManager& mgr, float p2) override;
  bool ShouldCallForBackup(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  virtual bool AllowKnockBack(const CDamageInfoMP1& info) const;
  virtual bool IsUsingBaseCollisionActors() const;
  virtual bool IsElitePirate() const;
  virtual void SetupHealthInfo(CStateManager& mgr);
  virtual void ActivateGrenadeLauncher(CStateManager& mgr, bool active);
  virtual void SetCanGrenadeLauncherTrackPlayer(CStateManager& mgr, bool p2);
  virtual int GetGrenadeLauncherKnockBackSeverity() const;
  virtual CShockWaveInfoMP1 GetShockWaveInfo() const;
  virtual void SetShieldActive(CStateManager& mgr, bool active);

  bool IsBlocking() const;
  void UpdateAILogicTimers(float dt);
  void UpdateBreadCrumbTrail();
  void UpdateGrenadeLauncher(CStateManager& mgr, TUniqueId& uid, const rstl::string& locator) const;
  void UpdateHealthInfo(CStateManager& mgr);
  void SetupCollisionManager(CStateManager& mgr);
  TUniqueId CreateGrenadeLauncher(CStateManager& mgr) const;
  void UpdateTouchBounds(CStateManager& mgr);
  bool IsArmClawCollider(TUniqueId p1, const rstl::reserved_vector< TUniqueId, 7 >& p2) const;
  void SetShotAt(bool shotAt, CStateManager& mgr);
  void StartAbsorbEnergyEffects(CStateManager& mgr, const CTransform4f& xf);
  void DeliverGrenadeLauncherKnockBackCmd();
  void ReDirectDamage(CStateManager& mgr, TUniqueId uid) const;
  CVector3f GetGrenadeLaunchPos(const CActorMP1& actor) const;
  void ProcessStompGround(CStateManager& mgr) const;
  bool ShouldFireLauncher(CStateManager& mgr, TUniqueId uid);
  bool ShouldCallForBackupForLauncher(CStateManager& mgr, float p2, TUniqueId uid) const;
  void UpdatePathDestination(CStateManager& mgr);
  void UpdateAttackTimeLeft(CStateManager& mgr);
  void ExtendTouchBounds(CStateManager& mgr, const rstl::reserved_vector< TUniqueId, 7 >& p2,
                         const CVector3f& bounds) const;
  bool IsShieldActive() const;
  void AttractProjectiles(CStateManager& mgr);
  void UpdateBlockPose(float dt, CStateManager& mgr);
  void AddCollisionList(const CElitePirateMP1::SJointInfo* joints, int count,
                        rstl::vector< SJointCollisionDescriptionMP1 >& list) const;
  void AddSphereCollisionList(const CElitePirateMP1::SSphereJointInfo* joints, int count,
                              rstl::vector< SJointCollisionDescriptionMP1 >& list) const;
  void SetupCollisionActorInfo(CStateManager& mgr);
  bool IsArmClawCollider(const rstl::string& p1, const char* p2,
                         const CElitePirateMP1::SJointInfo* p3, int p4) const;
  void SetupHealthInfoForLauncher(CStateManager& mgr, TUniqueId uid) const;
  void ActivateGrenadeLauncherById(CStateManager& mgr, bool active, TUniqueId uid) const;
  void SetCanGrenadeLauncherTrackPlayerById(CStateManager& mgr, bool p2, TUniqueId p3);
  bool IsClosestEnergyAttractor(CStateManager& mgr,
                                const rstl::reserved_vector< TUniqueId, 1024 >& p2,
                                const CVector3f& pos) const;

public:
protected:
  const CElitePirateDataMP1& GetData() const { return mData; }
  TUniqueId GetLauncherId() const { return mLauncherId; }

protected:
  static const SJointInfo skLeftArmJointList[3];
  static const SJointInfo skRightArmJointList[3];
  static const SSphereJointInfo skSphereJointList[7];
  static const char* const skpHeadLCTR;
  static const char* const skpLauncherLCTR;
  static const char* const skpRightClawLCTR;
  static const char* const skpLeftClawLCTR;
  static const char* const skpGrenadeLauncherLCTR;
  static const CVector3f skExtendedClawBounds;
  static const CVector3f skLocalShieldBounds;

  EState mState;
  CDamageVulnerabilityMP1 mVulnerability;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgr;
  CElitePirateDataMP1 mData;
  CLookTrackingMP1 mLookTracking;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgrHead;
  rstl::optional_object< TLockedToken< CGenDescription > > mEnergyAbsorbDesc;
  TUniqueId mCollisionHeadId;
  TUniqueId mLauncherId;
  rstl::reserved_vector< TUniqueId, 7 > mCollisionRJointIds;
  rstl::reserved_vector< TUniqueId, 7 > mCollisionLJointIds;
  TUniqueId mEnergyAttractorId;
  TUniqueId mShieldId; // the name is a guess
  float mInitialSpeed;
  float mSteeringSpeed;
  float mPathShaggedTime;
  float mEnergyAbsorbCooldown;
  float xbcc_;
  float mHp;
  float mAttackTimer;
  float mTauntTimer;
  float mShotAtTimer;
  float mAbsorbUpdateTimer;
  int mCurrAnimId;
  uint mActiveMaterialSet;
  CPathFindSearchAdapterMP1 mPathFindSearch;
  CVector3f mTargetDestPos;
  CPathFindBreadCrumbsMP1 mBreadCrumbs;
  bool mDamageOn : 1;
  bool mAttackingRightClaw : 1;
  bool mAttackingLeftClaw : 1;
  bool mShotAt : 1;
  bool mAlert : 1;
  bool mShockWaveAnim : 1;
  bool mCalledForBackup : 1;
  bool mRunning : 1;
  bool mOnPath : 1;
  bool mOmegaLauncher;  // the launcher's locator has the Omega Pirate's name
  bool mStopAttraction; // the names of both are guesses

  friend struct SElitePirateMP1Layout;
};
CHECK_SIZEOF(CElitePirateMP1, 0xe00);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SElitePirateMP1Layout {
  CHECK_OFFSETOF(CElitePirateMP1, mCollisionActorMgr, 0x860);
  CHECK_OFFSETOF(CElitePirateMP1, mLookTracking, 0xaf0);
  CHECK_OFFSETOF(CElitePirateMP1, mCollisionHeadId, 0xb6c);
  CHECK_OFFSETOF(CElitePirateMP1, mInitialSpeed, 0xbbc);
  CHECK_OFFSETOF(CElitePirateMP1, mPathFindSearch, 0xbf0);
  CHECK_OFFSETOF(CElitePirateMP1, mBreadCrumbs, 0xd04);
  CHECK_OFFSETOF(CElitePirateMP1, mStopAttraction, 0xdcf);
};
#pragma clang diagnostic pop
