#include "MetroidPrime/Weapons/CProjectileWeaponMP1.hpp"

#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"

CProjectileWeaponMP1::CProjectileWeaponMP1(const TToken< CWeaponDescription >& desc,
                                           const rstl::ncrc_ptr< CSceneProxy >& scene,
                                           const rstl::intrusive_ptr< CParticleExternalData >& data, uint seed,
                                           const CObjectId& id, const CVector3f& origin,
                                           const CTransform4f& orientation, const CVector3f& worldVelocity,
                                           const CVector3f& scale, uint flags, float thermalHeat)
: CProjectileWeapon(desc, scene, data, CParticleSystemParms::spDefaultParticleNodeBuilder, seed, id, origin, orientation, worldVelocity, scale, flags,
                    kTR_Start)
, mThermalHeat(thermalHeat) {}

CProjectileWeaponMP1::~CProjectileWeaponMP1() {}

void CProjectileWeaponMP1::RenderParticles(const CStateManager& mgr) const { RenderParticlesImmediate(mgr); }

void CProjectileWeaponMP1::RenderParticlesImmediate(const CStateManager& mgr) const {
  NParticleUtilsMP1::render_weapon_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *this);
}
