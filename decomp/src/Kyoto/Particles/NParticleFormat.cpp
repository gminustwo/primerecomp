#include "Kyoto/Particles/NParticleFormat.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NParticleFormat {

const uint skMetaDataVersion = 1;
const CFourCC k4CC_GenericParticleAsset('G', 'E', 'N', 'P');
const CFourCC k4CC_SwooshParticleAsset('S', 'W', 'S', 'H');
const CFourCC k4CC_TransformParticleAsset('X', 'F', 'R', 'M');
const CFourCC k4CC_WeaponParticleAsset('W', 'P', 'S', 'M');
const CFourCC k4CC_CollisionResponseParticleAsset('C', 'R', 'S', 'M');
const CFourCC k4CC_DecalParticleAsset('D', 'P', 'S', 'M');
const CFourCC k4CC_ElectricParticleAsset('E', 'L', 'S', 'M');
const CFourCC k4CC_Electric2ParticleAsset('E', 'L', 'C', '2');
const CFourCC k4CC_ParticleDescription('D', 'E', 'S', 'C');

SMetaData::SMetaData() : mVersion(skMetaDataVersion) {}

SMetaData::SMetaData(CInputStream& in) : mVersion(in.ReadUint32()), mDependencies(in) {}

void SMetaData::PutTo(COutputStream& out) const {
  out.WriteUint32(mVersion);
  mDependencies.PutTo(out);
}

} // namespace NParticleFormat
