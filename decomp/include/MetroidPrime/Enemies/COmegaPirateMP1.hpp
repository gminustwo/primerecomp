#pragma once
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/Enemies/CElitePirateMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

class COmegaPirateMP1 : public CElitePirateMP1 {
public:
  enum ENormalFadeState {
    kNFS_Zero,
    kNFS_One,
    kNFS_Two,
    kNFS_Three,
  };
  enum EScaleState {
    kSS_None,
    kSS_ScaleDownX,
    kSS_ScaleDownY,
    kSS_ScaleDownZ,
    kSS_WaitForTrigger,
    kSS_ScaleUpX,
    kSS_ScaleUpY,
    kSS_ScaleUpZ,
  };
  enum ESkeletonFadeState {
    kSFS_None,
    kSFS_FadeOut,
    kSFS_Flash,
    kSFS_FadeIn,
  };
  enum EXRayFadeState {
    kXFS_None,
    kXFS_FadeIn,
    kXFS_WaitForTrigger,
    kXFS_FadeOut,
  };

  COmegaPirateMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                  const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                  const CActorParametersMP1& actParms, const CElitePirateDataMP1& data,
                  const CObjectId& id420, const CObjectId& skeletonModel,
                  const CObjectId& id440, const CObjectId& thermalSpot,
                  const CObjectId& teleportOut, const CObjectId& teleportIn);
  ~COmegaPirateMP1() override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Run(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float dt) override;
  void JumpBack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void DoubleSnap(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Shuffle(CStateManager& mgr, EStateMsg p2, float p3) override;
  void Skid(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Suck(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Explode(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float dt) override;
  void WallHang(CStateManager& mgr, EStateMsg p2, float p3) override;
  void WallDetach(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Growth(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Faint(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dizzy(CStateManager& mgr, EStateMsg msg, float p3) override;
  bool Landed(CStateManager& mgr, float p2) override;
  bool HearPlayer(CStateManager& mgr, float p2) override;
  bool CoverBlown(CStateManager& mgr, float p2) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float p2) override;
  bool ShotAt(CStateManager& mgr, float arg) override;
  bool CodeTrigger(CStateManager& mgr, float p2) override;
  bool ShouldCallForBackup(CStateManager& mgr, float arg) override;
  bool AllowKnockBack(const CDamageInfoMP1& p1) const override;
  bool IsUsingBaseCollisionActors() const override;
  bool IsElitePirate() const override;
  void SetupHealthInfo(CStateManager& mgr) override;
  void ActivateGrenadeLauncher(CStateManager& mgr, bool val) override;
  void SetCanGrenadeLauncherTrackPlayer(CStateManager& mgr, bool p2) override;
  int GetGrenadeLauncherKnockBackSeverity() const override;
  CShockWaveInfoMP1 GetShockWaveInfo() const override;
  void SetShieldActive(CStateManager& mgr, bool p2) override;

  void InitializeOmegaPirateCollisionManagers(CStateManager& mgr);
  void KillOmegaPirate(CStateManager& mgr);
  void ObjectPickup(CStateManager& mgr);
  void QueueTrooperPiratesOfOneRandomColor(uint count, CStateManager& mgr);
  void UpdateInvisibility(CStateManager& mgr, float dt);
  void UpdateVeinsModel(CStateManager& mgr, float dt);
  void UpdateVeinsModelGlowEffect(CStateManager& mgr, float dt);
  void SetArmorCollisionActive(CStateManager& mgr, bool p2);
  void SetGrenadeLauncherCollisionActive(CStateManager& mgr, bool p2);
  void UpdateTeleportEffect(CStateManager& mgr, float dt);
  void SpawnNextQueuedTrooperPirate(CStateManager& mgr, float dt);
  void SpawnTeleportInFX(CStateManager& mgr);
  CVector3f GetFloorPosition(const CVector3f& p1, CStateManager& mgr);
  void TeleportToPhazonPool(CStateManager& mgr);
  void SpawnTeleportOutFX(CStateManager& mgr);
  void UpdateArmorVisibility(CStateManager& mgr, float p2);
  void ReactToArmorDestroyed(CStateManager& mgr);
  void
  AddOmegaPirateSphereCollisionList(const CPatternedCollisionUtilsMP1::SSphereJointInfo* joints,
                                    int count,
                                    rstl::vector< SJointCollisionDescriptionMP1 >& list) const;
  void SetOmegaPirateCrystalCollisionMaterialProperties(
      rstl::single_ptr< CCollisionActorManagerMP1, rstl::single_ptr_details::default_traits >&
          actors,
      CStateManager& mgr) const;
  void AddOBBCollisionList(const CPatternedCollisionUtilsMP1::SOBBoxJointInfo* joints, int count,
                           rstl::vector< SJointCollisionDescriptionMP1 >& list) const;
  void SetOmegaPirateOBBCollisionMaterialProperties(
      rstl::single_ptr< CCollisionActorManagerMP1, rstl::single_ptr_details::default_traits >&
          actors,
      CStateManager& mgr) const;
  uint GetNumActiveTrooperPirates() const;
  uint GetNumTypesOfActiveAndQueuedTrooperPirates() const;
  void QueueTrooperPiratesOfActiveType(uint count, CStateManager& mgr);
  CVector3f GetTeleportFxPosition() const;

  // The game inlines this; the name is a guess.
  inline void SetDriverId(TUniqueId id) { mDriverId = id; }

private:
  NEffectUtils::SExternalDataHelper mExternalDataHelper;
  TUniqueId mLauncherId2;
  ENormalFadeState mNormalFadeState;
  float mNormalFadeTime;
  float mNormalAlpha;
  bool mVisible;
  bool mFadeIn;
  rstl::vector< rstl::pair< TUniqueId, rstl::vector< TUniqueId > > > mScriptWaypointPlatforms;
  bool mLostAllHp;
  EScaleState mScaleState;
  float mScaleTime;
  CVector3f mInitialScale;
  rstl::vector< TUniqueId > mScriptPlatforms;
  bool mDecrement;
  CObjectId mSkeletonModelId;
  float mSkeletonAlpha;
  ESkeletonFadeState mSkeletonFadeState;
  float mSkeletonStateTime;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgr1;
  bool mHearPlayer;
  pas::ELocomotionType mLocomotionType;
  bool mTargetable;
  TUniqueId xe8c_;
  TUniqueId xe90_;
  bool mHeartVisible;
  CTransform4f mInitialXf;
  EXRayFadeState mXrayAlphaState;
  float mXrayAlpha;
  float mXrayAlphaStateTime;
  bool mXrayFadeInTrigger;
  float mXrayFadeOutTime;
  float mXrayFadeInTime;
  float mXrayFadeTriggerTime;
  float mMaxEnergy;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgr2;
  float xef0_;
  rstl::vector< int > xef8_;
  int xf08_;
  uint xf0c_;
  uint xf10_;
  bool mScaleUpTrigger;
  float mCachedSpeed;
  bool mCover;
  TUniqueId mLastWaypointId;
  uchar xf24_;
  uchar xf25_;
  uchar mArmorPiecesDestroyed;
  bool mLauncher1FollowPlayer;
  bool mLauncher2FollowPlayer;
  CDamageVulnerabilityMP1 mPlatformVuln;
  uint mArmorPiecesHealed;
  float mArmorPieceHealTime;
  CColor4f mPlatformColor;
  float mHealTime;
  float mHpLost;
  float mHpLostInPhase;
  float mStateTime;
  uint xfbc_;
  bool mExit1Sent;
  bool mExit2Sent;
  bool mArmorPieceActivated;
  rstl::optional_object< CToken > mThermalSpot;
  bool mCodeTrigger;
  uchar mBossPhaseActive;
  rstl::vector< uchar > xfe0_;
  float mAvoidStaticCollisionTime;
  TUniqueId mDriverId;
  TToken< CGenDescription > mTeleportOutDesc;
  TToken< CGenDescription > mTeleportInDesc;
  rstl::single_ptr< CElementGen > mTeleportOutGen;
  rstl::single_ptr< CElementGen > mTeleportInGen;
  bool x1028_;
  TUniqueId x102c_;
  bool x1030_;
  bool x1031_;

  friend struct SOmegaPirateMP1Layout;
};
CHECK_SIZEOF(COmegaPirateMP1, 0x1040);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SOmegaPirateMP1Layout {
  CHECK_OFFSETOF(COmegaPirateMP1, mLauncherId2, 0xe08);
  CHECK_OFFSETOF(COmegaPirateMP1, mScriptWaypointPlatforms, 0xe20);
  CHECK_OFFSETOF(COmegaPirateMP1, mScriptPlatforms, 0xe48);
  CHECK_OFFSETOF(COmegaPirateMP1, mInitialXf, 0xe98);
  CHECK_OFFSETOF(COmegaPirateMP1, xef8_, 0xef8);
  CHECK_OFFSETOF(COmegaPirateMP1, mCachedSpeed, 0xf18);
  CHECK_OFFSETOF(COmegaPirateMP1, mPlatformVuln, 0xf2c);
  CHECK_OFFSETOF(COmegaPirateMP1, mStateTime, 0xfb8);
  CHECK_OFFSETOF(COmegaPirateMP1, mThermalSpot, 0xfc4);
  CHECK_OFFSETOF(COmegaPirateMP1, mDriverId, 0xff4);
  CHECK_OFFSETOF(COmegaPirateMP1, mTeleportInDesc, 0x1008);
  CHECK_OFFSETOF(COmegaPirateMP1, x1031_, 0x1031);
};
#pragma clang diagnostic pop
