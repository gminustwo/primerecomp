#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"
#include "rstl/list.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CParasiteMP1 : public CWallCrawlerMP1 {
public:
  class CRepulsorMP1 {
  public:
    CRepulsorMP1(CVector3f pos, float radius)
    : mPos(pos)
    , mRadius(radius) {}

    const CVector3f& GetPos() const { return mPos; }
    float GetRadius() const { return mRadius; }

  public:
    CVector3f mPos;
    float mRadius;
  };

  CParasiteMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info,
               const CTransform4f& xf, const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
               CBodyStateInfoMP1::EBodyType bodyType, float maxTelegraphReactDist,
               float advanceWpRadius, float f1, float alignAngVel, float f2,
               float stuckTimeThreshold, float collisionCloseMargin, float parasiteSearchRadius,
               float parasiteSeparationDist, float parasiteSeparationWeight,
               float parasiteAlignmentWeight, float parasiteCohesionWeight,
               float destinationSeekWeight, float forwardMoveWeight, float playerSeparationDist,
               float playerSeparationWeight, float playerObstructionMinDist, float haltDelay,
               bool disableMove, CWallCrawlerMP1::EType wType, const CDamageVulnerabilityMP1& dVuln,
               const CDamageInfoMP1& dInfo, CObjectId haltSfx, CObjectId getUpSfx,
               CObjectId crouchSfx, CObjectId id4, CObjectId id5, float iceZoomerJointHP,
               float touchScale, const CActorParametersMP1& aParams, float surfaceOffset, bool b1,
               bool b2);
  ~CParasiteMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  CVector3f GetAimPosition(const CStateManager& mgr, float p2) const override;
  void CollidedWith(const TUniqueId& uid, const CCollisionInfoListMP1& list,
                    CStateManager& mgr) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPlayer(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Halt(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Run(CStateManager& mgr, EStateMsg p2, float p3) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Deactivate(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float p3) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float p3) override;
  void TelegraphAttack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Jump(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float p3) override;
  bool AnimOver(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool HitSomething(CStateManager& mgr, float p2) override;
  bool Stuck(CStateManager& mgr, float p2) override;
  bool Landed(CStateManager& mgr, float p2) override;
  bool AttackOver(CStateManager& mgr, float p2) override;
  bool ShotAt(CStateManager& mgr, float p2) override;
  void MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound p2) override;
  void MassiveFrozenDeath(CStateManager& mgr) override;
  void ThinkAboutMove(CStateManager& mgr, float dt) override;
  CDamageInfoMP1 GetContactDamage() const override;
  bool IsOnGround() const override;
  virtual CAdvancementDeltas VUpdateAnimation(float mgr, CStateManager& dt);

  void SetupCollisionActors(CStateManager& mgr);
  void AddDoorRepulsors(CStateManager& mgr);
  void RemoveCollisionActors(CStateManager& mgr);
  void UpdateJumpVelocity(CStateManager& mgr);
  void UpdateCollisionActors(CStateManager& dt, float mgr);
  bool CloseToWall(CStateManager& mgr);
  TUniqueId RecursiveFindClosestWayPoint(CStateManager& mgr, TUniqueId id, float& dist) const;
  TUniqueId GetClosestWaypointForState(EScriptObjectState state, CStateManager& mgr) const;
  void UpdatePFDestination(CStateManager& mgr);
  void DoFlockingBehavior(CStateManager& mgr);
  void FaceTarget(CVector3f target);
  void SetCollisionActorHealthAndVulnurability(CStateManager& mgr,
                                               const CDamageVulnerabilityMP1& dVuln,
                                               const CHealthInfoMP1& hInfo);

private:

  rstl::vector< CRepulsorMP1 > mDoorRepulsors;
  int mStateProgress;
  CVector3f x88c_;
  CVector3f mTargetPos;
  float mActiveSpeed;
  float mTelegraphRemTime;
  float mStuckTime;
  float x8b0_;
  CVector3f mLastStuckPos;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorManager;
  CObjectId x8c8_;
  CVector3f mParasiteSeparationMove;
  CVector3f mParasiteCohesionMove;
  CVector3f mParasiteAlignmentMove;
  CDamageVulnerabilityMP1 mOculusHaltDVuln;
  CDamageInfoMP1 mOculusHaltDInfo;
  int mIdleAnim;       // new: an animation that Oculus plays now and then; all four names
  float mIdleAnimTime; // around here are guesses
  rstl::optional_object< CLookTrackingMP1 > mLookTracking; // new, only Oculus
  float mMaxTelegraphReactDist;
  float x9fc_;
  float xa00_;
  float xa04_;
  float mStuckTimeThreshold;
  float mParasiteSearchRadius;
  float mParasiteSeparationDist;
  float mParasiteSeparationWeight;
  float mParasiteAlignmentWeight;
  float mParasiteCohesionWeight;
  float mDestinationSeekWeight;
  float mForwardMoveWeight;
  float mPlayerSeparationDist;
  float mPlayerSeparationWeight;
  float mUnmorphedRadius;
  float xa34_;
  float mHaltDelay;
  float mIceZoomerJointHP;
  float xa40_;
  float xa44_;
  float xa48_;
  float xa4c_;
  float xa50_;
  float xa54_;
  float xa58_;
  float xa5c_;
  float xa60_;
  CObjectId mHaltSfx;
  CObjectId mGetUpSfx;
  CObjectId mCrouchSfx;
  bool mReceivedTelegraph : 1;
  bool mJumpVelDirty : 1;
  bool xa94_2_ : 1;
  bool mLanded : 1;
  bool mOnGround : 1;
  bool xa94_5_ : 1;
  bool mAttackOver : 1;
  bool xa94_7_ : 1;
  bool mHalted : 1;
  bool mVulnerable : 1;
  bool mOculusShotAt : 1;
  bool mInJump : 1;
  bool mHasCollisionActors : 1;
  bool mIgnoreHarmlessShots : 1;

  friend struct SParasiteMP1Layout;
};
CHECK_SIZEOF(CParasiteMP1, 0xac0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SParasiteMP1Layout {
  CHECK_OFFSETOF(CParasiteMP1, mDoorRepulsors, 0x878);
  CHECK_OFFSETOF(CParasiteMP1, mCollisionActorManager, 0x8c0);
  CHECK_OFFSETOF(CParasiteMP1, mOculusHaltDVuln, 0x8fc);
  CHECK_OFFSETOF(CParasiteMP1, mLookTracking, 0x99c);
  CHECK_OFFSETOF(CParasiteMP1, mMaxTelegraphReactDist, 0x9f8);
  CHECK_OFFSETOF(CParasiteMP1, mHaltSfx, 0xa64);
};
#pragma clang diagnostic pop
