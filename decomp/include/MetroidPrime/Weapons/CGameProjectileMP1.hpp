#pragma once

#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGenDescription;
class CParticleElectric2Description;
class CWeaponDescription;

// What a projectile touches, and where if that is known.
class CProjectileTouchResult {
public:
  inline CProjectileTouchResult(TUniqueId id,
                                const rstl::optional_object< CRayCastResultMP1 >& result)
  : mId(id), mResult(result) {}

  inline explicit CProjectileTouchResult(TUniqueId id) : mId(id) {} // somewhere

  inline TUniqueId GetActorId() const { return mId; }
  inline bool HasRayCastResult() const { return mResult.valid(); }
  inline const CRayCastResultMP1& GetRayCastResult() const { return *mResult; }

private:
  TUniqueId mId;
  rstl::optional_object< CRayCastResultMP1 > mResult;
};
CHECK_SIZEOF(CProjectileTouchResult, 0x38);

// A weapon that flies, which its CProjectileWeaponMP1 does, and hits what is in its way.
class CGameProjectileMP1 : public CWeaponMP1 {
public:
  CGameProjectileMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                     const TToken< CWeaponDescription >& desc, CGameArea& area,
                     const rstl::string& name, EWeaponType type, const CTransform4f& xf,
                     EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage,
                     TUniqueId owner, TUniqueId homingTarget, uint attribs, bool underwater,
                     const CVector3f& scale,
                     const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
                     const rstl::optional_object< TLockedToken< CParticleElectric2Description > >&
                         visorElectric,
                     CObjectId visorSfx, bool sendCollideMsg, float thermalHeat,
                     bool hitsMorphBallShape);
  ~CGameProjectileMP1() override {}

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) override;
  CVector3f GetVelocity() const override { return GetTranslation() - mPreviousPos; }
  virtual void ResolveCollisionWithActor(const CRayCastResultMP1& result, CActorMP1& actor,
                                         CStateManager& mgr);

  static EProjectileAttrib GetBeamAttribType(EWeaponType type);
  CAABox GetProjectileBounds() const;
  CProjectileTouchResult CanCollideWithTrigger(CActorMP1& actor, CStateManager& mgr);
  CProjectileTouchResult CanCollideWithGameObject(CActorMP1& actor, CStateManager& mgr);
  CProjectileTouchResult CanCollideWithComplexCollision(CActorMP1& actor, CStateManager& mgr);
  CProjectileTouchResult CanCollideWith(CActorMP1& actor, CStateManager& mgr);
  CRayCastResultMP1 RayCollisionCheckWithWorld(TUniqueId& idOut, const CVector3f& start,
                                               const CVector3f& end, float length,
                                               TEntityList& nearList, CStateManager& mgr);
  void ApplyDamageToActors(CStateManager& mgr, const CDamageInfoMP1& damage);
  CRayCastResultMP1 DoCollisionCheck(TUniqueId& idOut, CStateManager& mgr);
  void UpdateProjectileMovement(float dt, CStateManager& mgr);
  void UpdateHoming(float dt, CStateManager& mgr);
  void Chase(float dt, CStateManager& mgr);

  // The names are the GameCube game's.
  inline void SetMinTimeForWater(float time) { mMinTimeForWater = time; }
  inline CProjectileWeaponMP1& Projectile() { return *mProjectile; }
  inline const CProjectileWeaponMP1& GetProjectile() const { return *mProjectile; }
  inline const CVector3f& GetPreviousPos() const { return mPreviousPos; }
  inline TUniqueId GetHomingTargetId() const { return mHomingTargetId; }
  inline void SetHomingTargetId(TUniqueId id) { mHomingTargetId = id; }
  inline void SetLastObjectId(TUniqueId id) { mLastResolvedObj = id; }
  inline TUniqueId GetLastObjectId() const { return mLastResolvedObj; }
  inline TUniqueId GetHitProjectileOwner() const { return mHitProjectileOwner; }
  inline void SetHitProjectileOwner(TUniqueId id) { mHitProjectileOwner = id; }
  inline void SetMinHomingDistance(float distance) { mMinHomingDist = distance; }
  inline bool GetWeaponActive() const { return mActive; }
  inline void Set_x3f8_6(bool set) { x3f8_6_ = set; }
  inline void SetHitsMorphBallShape(bool hits) { mHitsMorphBallShape = hits; }
  inline void SetUnderwater(bool underwater) { // as if it started there; the name is a guess
    mStartedUnderwater = underwater;
    mWaterUpdate = underwater;
    mInWater = underwater;
  }

protected:
  rstl::optional_object< TLockedToken< CGenDescription > > mVisorParticle;
  rstl::optional_object< TLockedToken< CParticleElectric2Description > > mVisorElectric;
  CObjectId mVisorSfx;
  rstl::single_ptr< CProjectileWeaponMP1 > mProjectile;
  CVector3f mPreviousPos;
  float mProjExtent;
  float mHomingDt;
  double mTargetHomingTime;
  double mCurHomingTime;
  TUniqueId mHomingTargetId;
  TUniqueId mLastResolvedObj;
  TUniqueId mHitProjectileOwner;
  TUniqueId mPendingDamagee;
  CObjectId mWeaponDescId;
  rstl::vector< CProjectileTouchResult > mTouchResults;
  float mMinHomingDist;
  float mMinTimeForWater; // guess: how old it has to be before water can stop it
  bool mActive : 1;
  bool mStartedUnderwater : 1;
  bool mWaterUpdate : 1;
  bool mInWater : 1;
  bool mSendProjectileCollideMsg : 1;
  bool x3f8_5_ : 1;
  bool x3f8_6_ : 1; // CPatternedMP1::LaunchProjectile()'s last argument
  bool mHitsMorphBallShape : 1; // guess: tests against the real shape of the morph ball

  friend struct SGameProjectileMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGameProjectileMP1Layout {
  CHECK_OFFSETOF(CGameProjectileMP1, mVisorParticle, 0x348);
  CHECK_OFFSETOF(CGameProjectileMP1, mVisorElectric, 0x364);
  CHECK_OFFSETOF(CGameProjectileMP1, mVisorSfx, 0x380);
  CHECK_OFFSETOF(CGameProjectileMP1, mPreviousPos, 0x398);
  CHECK_OFFSETOF(CGameProjectileMP1, mTargetHomingTime, 0x3b0);
  CHECK_OFFSETOF(CGameProjectileMP1, mHomingTargetId, 0x3c0);
  CHECK_OFFSETOF(CGameProjectileMP1, mWeaponDescId, 0x3d0);
  CHECK_OFFSETOF(CGameProjectileMP1, mMinTimeForWater, 0x3f4);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CGameProjectileMP1, 0x400);
