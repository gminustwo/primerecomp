#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "MetroidPrime/CCollisionWarpMP1.hpp"
#include "MetroidPrime/CFlameWarpMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The flames of enemies.
class CFlameThrowerMP1 : public CGameProjectileMP1 {
public:
  enum EFlameState {
    kFS_Default,
    kFS_FireStart,
    kFS_FireActive,
    kFS_FireStopTimer,
    kFS_FireWaitForParticlesDone,
  };

  CFlameThrowerMP1(CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
                   CGameArea& area, const CObjectId& areaAssetId, const rstl::string& name, EWeaponType type,
                   const CFlameInfoMP1& flame, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                   const CDamageInfoMP1& damage, TUniqueId owner, uint attribs, SPlayerFrozenStateDataShip1 frozen,
                   float warpPointOffset);
  ~CFlameThrowerMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

  void Fire(const CTransform4f& xf, CStateManager& mgr, bool b);
  void Reset(CStateManager& mgr, bool deactivate);
  void UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr);
  bool AreEffectsFinished() const;
  inline bool GetParticlesActive() const { return mParticlesActive; }

private:
  void TryAddCollisionWarp();
  float UpdateFlameState(float dt, CStateManager& mgr);
  CRayCastResultMP1 DoCollisionCheck(TUniqueId& idOut, const CAABox& bounds, CStateManager& mgr);
  void ApplyFlameDamageToActors(CStateManager& mgr, TUniqueId id, float dt);
  void DoRadialFreeze(const CVector3f& pos, const CDamageInfoMP1& damage, CStateManager& mgr);
  void CreateFlameParticles(CStateManager& mgr);
  void SetFlameLightActive(bool active);
  void FreezePlayer(TUniqueId id, CStateManager& mgr);

  // Most names are the GameCube game's.
  CTransform4f mFlameXf;
  CAABox mFlameBounds;
  float mParticleWaitDelayTimer;
  float mFireStopTimer;
  float x44c_; // the info's x3c_; nobody reads it here
  TLockedToken< CGenDescription > mFlameDesc;
  rstl::single_ptr< CElementGen > mFlameGen;
  CObjectId mCollidingEffectId; // the one of the flame's effects that the area's walls stop
  CCollisionWarpMP1 mCollisionWarp;
  TLockedToken< CGenDescription > mWarpedDesc; // the effect that mFlameWarp moves
  rstl::single_ptr< CElementGen > mWarpedGen;
  CFlameWarpMP1 mFlameWarp;
  EFlameState mFlameState;
  SPlayerFrozenStateDataShip1 mFrozenState;
  bool mFiring : 1;
  bool mParticlesActive : 1;
  bool mConeCollision : 1;
  bool mFreezesAround : 1;
  bool mNeedsCollisionWarp : 1; // that effect doesn't exist yet

  friend struct SFlameThrowerMP1Layout;
};
CHECK_SIZEOF(CFlameThrowerMP1, 0x5c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFlameThrowerMP1Layout {
  CHECK_OFFSETOF(CFlameThrowerMP1, mFlameXf, 0x3fc);
  CHECK_OFFSETOF(CFlameThrowerMP1, mFlameDesc, 0x450);
  CHECK_OFFSETOF(CFlameThrowerMP1, mCollidingEffectId, 0x470);
  CHECK_OFFSETOF(CFlameThrowerMP1, mWarpedDesc, 0x498);
  CHECK_OFFSETOF(CFlameThrowerMP1, mFlameWarp, 0x4b8);
  CHECK_OFFSETOF(CFlameThrowerMP1, mFrozenState, 0x574);
};
#pragma clang diagnostic pop
