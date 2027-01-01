#include "Kyoto/Particles/NParticle.hpp"

#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "Kyoto/Particles/CDecalDataFactory.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleElectric2DataFactory.hpp"
#include "Kyoto/Particles/CParticleElectricDataFactory.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleResourceLoader.hpp"
#include "Kyoto/Particles/CParticleSwooshDataFactory.hpp"
#include "Kyoto/Particles/CParticleTransformDataFactory.hpp"
#include "Kyoto/Particles/NParticleFormat.hpp"
#include "Kyoto/Particles/NVectorFieldFormat.hpp"
#include "MetroidPrime/Weapons/CProjectileWeaponDataFactory.hpp"

namespace NParticle {
float sDecalBoxHeight = 0.5f;
float sDecalTraceDistance = 6.f;

// The names of these are guesses.
template < SFactoryDefinition::TFactory Factory >
static rstl::ncrc_ptr< IResourceLoader > make_loader() {
  return rstl::make_ncrc_ptr< CParticleResourceLoader >(CParticleResourceLoader::FFactory(Factory));
}

static inline void add_loader(CResourceLoaderManager* manager, const CFourCC& type,
                              rstl::ncrc_ptr< IResourceLoader > (*loader)()) {
  manager->AddResourceLoaderProvider(__builtin_bswap32(type.GetValue()),
                                     TFunctorR< rstl::ncrc_ptr< IResourceLoader > >(loader));
}

void register_loaders(CResourceLoaderManager* manager) {
  manager->AddFactory(FParticleTransformFactoryDef);
  add_loader(manager, NParticleFormat::k4CC_GenericParticleAsset,
             &make_loader< &CParticleDataFactory::ElementGenFactory >);
  add_loader(manager, NParticleFormat::k4CC_SwooshParticleAsset,
             &make_loader< &CParticleSwooshDataFactory::ParticleSwooshDataFactory >);
  add_loader(manager, NParticleFormat::k4CC_ElectricParticleAsset,
             &make_loader< &CParticleElectricDataFactory::FParticleElectricDataFactory >);
  add_loader(manager, NParticleFormat::k4CC_Electric2ParticleAsset,
             &make_loader< &CParticleElectric2DataFactory::FParticleElectric2DataFactory >);
  add_loader(manager, NParticleFormat::k4CC_WeaponParticleAsset,
             &make_loader< &CProjectileWeaponDataFactory::FProjectileWeaponDataFactory >);
  add_loader(manager, NParticleFormat::k4CC_CollisionResponseParticleAsset,
             &make_loader< &CCollisionResponseData::FCollisionResponseDataFactory >);
  add_loader(manager, NParticleFormat::k4CC_DecalParticleAsset,
             &make_loader< &CDecalDataFactory::FDecalDataFactory >);
  manager->AddFactory(get_vector_field_factory());
}

void set_hardware_mode(NHardwareContext::EMode mode) { CParticleGen::SetHardwareMode(mode); }

bool is_alpha_blended(EBlendMode mode) { return mode < kBM_Unknown3; }

EBlendMode swoosh_blend_to_particle_blend(int mode) {
  static const EBlendMode skModes[] = {EBlendMode(0), EBlendMode(2), EBlendMode(1)};
  return skModes[mode];
}

EBlendMode electric2_blend_to_particle_blend(int mode) {
  static const EBlendMode skModes[] = {EBlendMode(0), EBlendMode(2), EBlendMode(1)};
  return skModes[mode];
}

void set_decal_box_height(float height) { sDecalBoxHeight = height; }
float get_decal_box_height() { return sDecalBoxHeight; }
void set_decal_trace_distance(float distance) { sDecalTraceDistance = distance; }
float get_decal_trace_distance() { return sDecalTraceDistance; }

} // namespace NParticle
