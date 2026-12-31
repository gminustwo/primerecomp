#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "MetroidPrime/Weapons/CBeamProjectileMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElectricBeamInfoMP1;

// A bolt of electricity, of either kind.
class CElectricBeamProjectileMP1 : public CBeamProjectileMP1 {
public:
  CElectricBeamProjectileMP1(CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
                             CGameArea& area, const CObjectId& areaAssetId, EWeaponType type,
                             const CElectricBeamInfoMP1& beam, const CTransform4f& xf,
                             EMaterialTypesMP1 excludeMaterial, const CDamageInfoMP1& damage, TUniqueId owner,
                             uint attribs);
  ~CElectricBeamProjectileMP1() override = default;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void SetActive(bool active) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  void UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) override;
  void ResetBeam(CStateManager& mgr, bool fullReset) override;
  void Fire(const CTransform4f& xf, CStateManager& mgr, bool xRayGhost) override;

  CParticleGen* ParticleGenBase();
  const CParticleGen* GetParticleGenBase() const;

  inline float GetIntensity() const { return mIntensity; }

private:
  template < typename T >
  void UpdateBolt(T& bolt, float dt) const;

  rstl::single_ptr< CParticleElectric > mElectric; // one of the two
  rstl::single_ptr< CParticleElectric2 > mElectric2;
  TLockedToken< CGenDescription > mGenDescription;
  rstl::single_ptr< CElementGen > mElementGen; // where the beam ends
  float mFadeSpeed;
  float mIntensity;
  float mDamageTimer;
  float mDamageInterval;
  bool mFiring; // guess

  friend struct SElectricBeamProjectileMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SElectricBeamProjectileMP1Layout {
  CHECK_OFFSETOF(CElectricBeamProjectileMP1, mElectric, 0x598);
  CHECK_OFFSETOF(CElectricBeamProjectileMP1, mElementGen, 0x5c0);
  CHECK_OFFSETOF(CElectricBeamProjectileMP1, mFiring, 0x5d8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CElectricBeamProjectileMP1, 0x600);
