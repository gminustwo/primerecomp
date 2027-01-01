#pragma once
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameArea;

// A morph ball bomb.
class CBombMP1 : public CWeaponMP1 {
public:
  CBombMP1(CStateManager& mgr, const CEntityInfoMP1& info, TToken< CGenDescription > particle1,
           TToken< CGenDescription > particle2, TToken< CGenDescription > particle3,
           TUniqueId owner, float fuseTime, const CTransform4f& xf, const CDamageInfoMP1& damage,
           uint attribs, const rstl::ncrc_ptr< CGameArea >& area);
  ~CBombMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  void Explode(const CVector3f& pos, CStateManager& mgr);
  void UpdateExplosionFx(float dt, CStateManager& mgr);
  void RS14_UpdateAudioHandle(CStateManager& mgr, float dt);

  // The names are the GameCube game's.
  inline void SetVelocityWR(const CVector3f& velocity) { mVelocity = velocity; }
  inline void SetConstantAccelerationWR(const CVector3f& acceleration) {
    mAcceleration = acceleration;
  }
  inline bool IsDetonated() const { return !mIsNotDetonated; }
  inline bool IsBeingDragged() const { return mBeingDragged; }
  inline void SetIsBeingDragged(bool isBeingDragged) { mBeingDragged = isBeingDragged; }
  inline void SetFuseDisabled(bool disabled) { mDisableFuse = disabled; }

private:
  CVector3f mVelocity;
  CVector3f mAcceleration;
  CVector3f mPrevLocation;
  float mFuseTime;
  rstl::single_ptr< CElementGen > mParticle1;
  rstl::single_ptr< CElementGen > mParticle2; // from half a second before it explodes
  rstl::single_ptr< CElementGen > mParticle3; // while its fuse is or was disabled
  CObjectId mParticle2Id;
  bool mIsNotDetonated : 1;
  bool mBeingDragged : 1;
  bool mDisableFuse : 1;
  bool mFuseWasDisabled : 1;
  CAudioHandle mPlaceSfx;

  friend struct SBombMP1Layout;
};
CHECK_SIZEOF(CBombMP1, 0x3c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SBombMP1Layout {
  CHECK_OFFSETOF(CBombMP1, mVelocity, 0x348);
  CHECK_OFFSETOF(CBombMP1, mAcceleration, 0x354);
  CHECK_OFFSETOF(CBombMP1, mPrevLocation, 0x360);
  CHECK_OFFSETOF(CBombMP1, mFuseTime, 0x36c);
  CHECK_OFFSETOF(CBombMP1, mParticle1, 0x370);
  CHECK_OFFSETOF(CBombMP1, mParticle2Id, 0x388);
  CHECK_OFFSETOF(CBombMP1, mPlaceSfx, 0x39c);
};
#pragma clang diagnostic pop
