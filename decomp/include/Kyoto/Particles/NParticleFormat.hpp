#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// The files of effects.
namespace NParticleFormat {
extern const uint skMetaDataVersion;
extern const CFourCC k4CC_GenericParticleAsset;
extern const CFourCC k4CC_SwooshParticleAsset;
extern const CFourCC k4CC_TransformParticleAsset;
extern const CFourCC k4CC_WeaponParticleAsset;
extern const CFourCC k4CC_CollisionResponseParticleAsset;
extern const CFourCC k4CC_DecalParticleAsset;
extern const CFourCC k4CC_ElectricParticleAsset;
extern const CFourCC k4CC_Electric2ParticleAsset;
extern const CFourCC k4CC_ParticleDescription;

// Beside each effect: what it needs before it can be built.
struct SMetaData {
  SMetaData();
  explicit SMetaData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mVersion;
  rstl::vector< CObjectTag, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(15) > > mDependencies;
};
CHECK_SIZEOF(SMetaData, 0x18);
} // namespace NParticleFormat
