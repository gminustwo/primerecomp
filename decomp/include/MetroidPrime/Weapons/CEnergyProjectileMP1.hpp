#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "types.h"

// A projectile that explodes when it hits: beams, missiles and what enemies shoot.
class CEnergyProjectileMP1 : public CGameProjectileMP1 {
public:
  CEnergyProjectileMP1(
      const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
      CGameArea& area, EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
      const CDamageInfoMP1& damage, TUniqueId owner, TUniqueId homingTarget, uint attribs,
      bool underwater, const CVector3f& scale,
      const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
      const rstl::optional_object< TLockedToken< CParticleElectric2Description > >& visorElectric,
      CObjectId visorSfx, bool sendCollideMsg, float thermalHeat);
  ~CEnergyProjectileMP1() override {}

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  void ResolveCollisionWithActor(const CRayCastResultMP1& result, CActorMP1& actor,
                                 CStateManager& mgr) override;
  virtual bool Explode(const CVector3f& pos, const CVector3f& normal,
                       EWeaponCollisionResponseTypes type, CStateManager& mgr,
                       const CDamageVulnerabilityMP1& vulnerability, TUniqueId hitActor);

  void StopProjectile(CStateManager& mgr);
  float GetSpaceWarpPhase(const CStateManager& mgr) const;
  void ChangeProjectileOwner(TUniqueId owner, CStateManager& mgr);
  void PlayImpactSound(const CStateManager& mgr, const CVector3f& pos,
                       EWeaponCollisionResponseTypes type);
  void ResolveCollisionWithWorld(const CRayCastResultMP1& result, CStateManager& mgr);
  void SetCameraShakeData(const CCameraShakeDataMP1& data);
  void ReInitTransform(const CTransform4f& xf);
  void SetRemainingRicochetCount(int count);
  inline void SetExplodeAtOnce(bool explode) { x520_2_ = explode; } // the name is a guess

private:
  static const CMaterialListMP1 kCheckMaterial; // the grounds, which decide what the hit looks like

  CAudioHandle mSfx;
  CVector3f mDir;
  float mMagnitude;
  CCameraShakeDataMP1 mCameraShake;
  bool mDead : 1;
  bool x520_1_ : 1;
  bool x520_2_ : 1; // explodes at once
  bool mCameraShakeDirty : 1;
  float mAge;
  int mRemainingRicochets;

  friend struct SEnergyProjectileMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SEnergyProjectileMP1Layout {
  CHECK_OFFSETOF(CEnergyProjectileMP1, mSfx, 0x3fc);
  CHECK_OFFSETOF(CEnergyProjectileMP1, mCameraShake, 0x410);
  CHECK_OFFSETOF(CEnergyProjectileMP1, mRemainingRicochets, 0x528);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CEnergyProjectileMP1, 0x540);
