#pragma once

#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"
#include "types.h"

// A CProjectileWeapon that draws its particles through MP1's renderer.
class CProjectileWeaponMP1 : public CProjectileWeapon {
public:
  CProjectileWeaponMP1(const TToken< CWeaponDescription >& desc,
                       const rstl::ncrc_ptr< CSceneProxy >& scene,
                       const rstl::intrusive_ptr< CParticleExternalData >& data, uint seed,
                       const CObjectId& id, const CVector3f& origin,
                       const CTransform4f& orientation, const CVector3f& worldVelocity,
                       const CVector3f& scale, uint flags, float thermalHeat);
  ~CProjectileWeaponMP1() override;
  void RenderParticles(const CStateManager& mgr) const override;
  void RenderParticlesImmediate(const CStateManager& mgr) const override;

  inline float GetThermalHeat() const { return mThermalHeat; }

private:
  float mThermalHeat;
};
CHECK_SIZEOF(CProjectileWeaponMP1, 0x188);
