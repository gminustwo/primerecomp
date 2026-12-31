#pragma once

#include "Collision/CCollisionInfoListMP1.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CManagedEmitterEffectModule.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CObjectId;
class CPuddleSporeMP1;
struct CWeaponAssetInfoMP1;

namespace NPhysicsTypes {
class CPhysicsNearList;
}

// The plasma beam's combo. The names are the GameCube game's where it had the same.
class CNewFlameThrowerMP1 : public CGameProjectileMP1 {
public:
  CNewFlameThrowerMP1(const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
                      CGameArea& area, const CObjectId& areaId, const rstl::string& name, EWeaponType type,
                      const CWeaponAssetInfoMP1& assetInfo, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                      const CDamageInfoMP1& damage, TUniqueId owner, uint attribs);
  ~CNewFlameThrowerMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  void Fire(const CTransform4f& xf, CStateManager& mgr, bool unused);
  void Reset(CStateManager& mgr, bool deactivate);
  void UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr);
  bool AreEffectsFinished() const;
  bool IsCreatingNewFlame() const;

  inline bool CanRenderAuxEffects() const { return mRenderAuxEffects; }
  inline bool IsFiring() const { return mFiring; }

private:
  enum EFlameState { kFS_Default, kFS_FireStart, kFS_FireActive, kFS_FireStopTimer, kFS_FireWaitForParticlesDone };
  // What stopped a node of the swoosh. The names of the values are guesses.
  enum EImpactType { kIT_None, kIT_Side, kIT_Front };

  struct SSortedListEntry {
    float mPosition;
    int mRemainingTime;

    inline SSortedListEntry(float position, int remainingTime) : mPosition(position), mRemainingTime(remainingTime) {}
    inline bool operator<(const SSortedListEntry& other) const { return mPosition < other.mPosition; }
  };
  // Nodes of the swoosh that belong together, from the newest one to the oldest one. The name is a guess.
  struct SFlameSegment {
    int mFirst;
    int mLast;

    inline SFlameSegment(int first, int last) : mFirst(first), mLast(last) {}
  };

  float UpdateFlameState(float dt, CStateManager& mgr);
  void CreateFlameParticles(CStateManager& mgr);
  bool DoCollisionCheck(CStateManager& mgr, rstl::reserved_vector< CSphere, 32 >& collisions, float dt);
  bool DynamicObjectCollision(CStateManager& mgr, const TEntityList& nearList, const CCollidableObject& primitive,
                              TUniqueId& firstCollision, CCollisionInfoListMP1& collisions);
  static void GroupPositionFilter(const CCollisionInfoListMP1& in, CCollisionInfoListMP1& out);
  CVector3f CalculateAdjustedImpactPosition(const CStateManager& mgr, const CVector3f& point,
                                            const SSwooshData& swoosh,
                                            const NPhysicsTypes::CPhysicsNearList& nearList) const;
  void UpdateEndCaps(CStateManager& mgr, float dt);
  void CreateLights(CStateManager& mgr);
  void UpdateLights(CStateManager& mgr, float dt);
  void DestroyLights(CStateManager& mgr);
  void SetLightsActive(CStateManager& mgr, bool active);
  void AddToSortedLists(const CCollisionInfoMP1& info, int time);
  int GetApproxNumSortedListPointsInSphere(const CSphere& sphere);
  void RemoveDeadEntriesFromSortedLists();
  void SetWorldDarkening(CStateManager& mgr, TAreaId area, float speed, float target);
  bool CanDamage(CActorMP1& actor, CStateManager& mgr);

  CRandom16 mRandom;
  float mParticlesDoneTimer;
  float mFlamesDoneTimer;
  rstl::optional_object< CVector3f > mLastParticleCollisionLoc;
  rstl::optional_object< TLockedToken< CGenDescription > > mLightDesc;
  TLockedToken< CGenDescription > mMainFireDesc;
  TLockedToken< CGenDescription > mMainSmokeDesc;
  rstl::optional_object< TLockedToken< CGenDescription > > mSourceEndCapDesc;
  rstl::optional_object< TLockedToken< CGenDescription > > mTargetEndCapDesc;
  TLockedToken< CSwooshDescription > mSwooshCenterDesc;
  TLockedToken< CSwooshDescription > mSwooshFireDesc;
  rstl::single_ptr< CElementGen > mMainFire;
  rstl::single_ptr< CManagedEmitterEffectModule > mMainSmoke;
  rstl::reserved_vector< SFlameSegment, 4 > mSegments;
  rstl::vector< EImpactType > mImpactTypes; // of every node of the swoosh
  rstl::reserved_vector< rstl::single_ptr< CManagedEmitterEffectModule >, 4 > mSourceEndCaps;
  rstl::reserved_vector< rstl::single_ptr< CManagedEmitterEffectModule >, 4 > mTargetEndCaps;
  rstl::single_ptr< CParticleSwoosh > mSwooshCenter;
  rstl::single_ptr< CParticleSwoosh > mSwooshFire;
  EFlameState mFlameState;
  TAreaId mCurrentLitArea;
  bool mRenderAuxEffects : 1;
  bool mSmokeStarted : 1; // guess: something was hit since the last Think
  bool mFiring : 1;
  bool mRunningSlowish : 1; // never set
  bool mNewPointAdded : 1;
  bool mActiveLighting : 1;
  rstl::reserved_vector< rstl::vector< SSortedListEntry >, 3 > mFlameContactPoints;
  int mNumSmokeParticlesSpawned;
  rstl::vector< rstl::single_ptr< CElementGen > > mLights;

  friend struct SNewFlameThrowerMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SNewFlameThrowerMP1Layout {
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mRandom, 0x3fc);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mLightDesc, 0x418);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mMainFireDesc, 0x438);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mTargetEndCapDesc, 0x484);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mMainFire, 0x4d0);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mSegments, 0x4e0);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mTargetEndCaps, 0x540);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mFlameState, 0x578);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mFlameContactPoints, 0x588);
  CHECK_OFFSETOF(CNewFlameThrowerMP1, mLights, 0x5c8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CNewFlameThrowerMP1, 0x600);
