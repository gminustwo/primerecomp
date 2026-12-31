#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrFar_MP1Typedef;

class CChozoGhostMP1 : public CPatternedMP1 {
public:
  enum EBehaveType { kBT_Lurk, kBT_Taunt, kBT_Attack, kBT_Move, kBT_None };
  enum EStartStyle { kSS_Unknown0 }; // the value of a property

  class CBehaveChance {
  public:
    CBehaveChance(const SLdrFar_MP1Typedef& properties);

    EBehaveType GetBehave(CEntityMP1& entity, EBehaveType type, CStateManager& mgr) const;
    float GetLurkTime() const { return mLurkTime; }
    float GetChargeAttack() const { return mChargeAttack; }
    uint GetNumBolts() const { return mNumBolts; }

  private:
    float mLurk;
    float mTaunt;
    float mAttack;
    float mMove;
    float mLurkTime;
    float mChargeAttack;
    uint mNumBolts;
  };
  CHECK_SIZEOF(CBehaveChance, 0x1c);

  CChozoGhostMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                 const CActorParametersMP1& actParms, const CPatternedInfoMP1& pInfo,
                 float hearingRadius, float fadeOutDelay, float attackDelay, float freezeTime,
                 CObjectId wpsc1, const CDamageInfoMP1& dInfo1, CObjectId wpsc2,
                 const CDamageInfoMP1& dInfo2, const CChozoGhostMP1::CBehaveChance& chance1,
                 const CChozoGhostMP1::CBehaveChance& chance2,
                 const CChozoGhostMP1::CBehaveChance& chance3, CObjectId soundImpact, float x8f4,
                 CObjectId sfxFadeIn, CObjectId sfxFadeOut, uint behaviorEnabled, float x918,
                 CChozoGhostMP1::EStartStyle startStyle, float hurlRecoverTime,
                 CObjectId projectileVisor, CObjectId soundProjectileVisor, float x950, float x954,
                 int nearChance, int midChance, bool atFloorLevel);
  ~CChozoGhostMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  void Touch(CActorMP1& act, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& p4,
                                                         int p5) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void KnockBack(const CVector3f& dir, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  bool CanBeShot(const CStateManager& mgr, int w1) override;
  CVector3f UpdateTeamPosition(const CStateManager& mgr, const CTeamAiRoleMP1& role,
                               const CVector3f& aimPos) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void SelectTarget(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Run(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Shuffle(CStateManager& mgr, EStateMsg msg, float arg) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Hurled(CStateManager& mgr, EStateMsg msg, float arg) override;
  void WallDetach(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Growth(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Land(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  bool ShouldTaunt(CStateManager& mgr, float arg) override;
  bool ShouldFlinch(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;
  bool AIStage(CStateManager& mgr, float arg) override;
  uchar GetModelAlphau8(const CStateManager& mgr) const override;
  bool IsOnGround() const override;
  float GetGravityConstant() const override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void SquadAdd(CStateManager& mgr);
  void SquadRemove(CStateManager& mgr);
  bool IsVisible(const CStateManager& mgr) const;
  void FloatToLevel(float f1, float dt);
  void FindBestAnchor(CStateManager& mgr);
  const CChozoGhostMP1::CBehaveChance& ChooseBehaveRange(CStateManager& mgr) const;
  void SetWarpPosition(const CStateManager& mgr, const CVector3f& dir);

private:
  float mHearingRadius;
  float mFadeOutDelay;
  float mAttackDelay;
  float mFreezeTime;
  CProjectileInfoMP1 mProjectileInfo1;
  CProjectileInfoMP1 mProjectileInfo2;
  CBehaveChance mBehaveChance1;
  CBehaveChance mBehaveChance2;
  CBehaveChance mBehaveChance3;
  CObjectId mSoundImpact;
  float x8f4_;
  CObjectId mSfxFadeIn;
  CObjectId mSfxFadeOut;
  float x918_;
  float mHurlRecoverTime;
  EStartStyle mStartStyle;
  rstl::optional_object< TLockedToken< CGenDescription > > mProjectileVisor;
  CObjectId mSoundProjectileVisor;
  float x950_;
  float x954_;
  int mNearChance;
  int mMidChance;
  bool mBehaviorEnabled : 1;
  bool mFlinch : 1;
  bool mAlert : 1;
  bool mOnGround : 1;
  bool x960_4_ : 1;
  bool mFadedIn : 1;
  bool mFadedOut : 1;
  bool x960_7_ : 1;
  bool x961_0_ : 1;
  bool x961_1_ : 1;
  bool mShouldSwoosh : 1;
  bool mPlayerInLeashRange : 1;
  bool mInRange : 1;
  bool mAggressive : 1;
  bool mSwooshActive : 1;
  float mStepDistance; // the names of these three are guesses
  float mWallHangDistance;
  float x96c_;
  TUniqueId mCoverPoint;
  float mFloorLevel;
  int mAttackType;
  EBehaveType mBehaveType;
  float mLurkDelay;
  CSteeringBehaviorsMP1 mSteeringBehaviors;
  CLookTrackingMP1 mLookTracking;
  TUniqueId mTeamMgr;
  float mSpaceWarpTime;
  CVector3f mSpaceWarpPosition;
  int x9f4_;

  static const float skGravityConstant;
  static const float skFluidGravityConstant;
  static const rstl::string skSpeedSwooshName;

  friend struct SChozoGhostMP1Layout;
};
CHECK_SIZEOF(CChozoGhostMP1, 0xa00);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SChozoGhostMP1Layout {
  CHECK_OFFSETOF(CChozoGhostMP1, mHearingRadius, 0x7f0);
  CHECK_OFFSETOF(CChozoGhostMP1, mBehaveChance1, 0x890);
  CHECK_OFFSETOF(CChozoGhostMP1, mSoundImpact, 0x8e4);
  CHECK_OFFSETOF(CChozoGhostMP1, mProjectileVisor, 0x924);
  CHECK_OFFSETOF(CChozoGhostMP1, mCoverPoint, 0x970);
  CHECK_OFFSETOF(CChozoGhostMP1, mLookTracking, 0x988);
  CHECK_OFFSETOF(CChozoGhostMP1, x9f4_, 0x9f4);
};
#pragma clang diagnostic pop
