#include "Kyoto/Graphics/CBakedLightingUniformProbeStorage.hpp"

#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CBakedLightingUniformProbeGridIndex
CBakedLightingUniformProbeGridIndex::ComputeFromClosestPosition(const CVector3f& invSpacing,
                                                                const CVector3f& position) {
  const float x = position.GetX() * invSpacing.GetX() + (position.GetX() >= 0.0f ? 0.5f : -0.5f);
  const float y = position.GetY() * invSpacing.GetY() + (position.GetY() >= 0.0f ? 0.5f : -0.5f);
  const float z = position.GetZ() * invSpacing.GetZ() + (position.GetZ() >= 0.0f ? 0.5f : -0.5f);
  return CBakedLightingUniformProbeGridIndex(short(int(x)), short(int(y)), short(int(z)));
}

CBakedLightingUniformProbeGridIndex
CBakedLightingUniformProbeGridIndex::ComputeFromMinPosition(const CVector3f& invSpacing,
                                                            const CVector3f& position) {
  return CBakedLightingUniformProbeGridIndex(
      short(int(__builtin_floorf(position.GetX() * invSpacing.GetX()))),
      short(int(__builtin_floorf(position.GetY() * invSpacing.GetY()))),
      short(int(__builtin_floorf(position.GetZ() * invSpacing.GetZ()))));
}

CBakedLightingUniformProbeGridIndex
CBakedLightingUniformProbeGridIndex::ComputeFromIndex(const CVector3i& index) {
  return CBakedLightingUniformProbeGridIndex(short(index.GetX()), short(index.GetY()), short(index.GetZ()));
}

CBakedLightingUniformProbeGridIndex::CBakedLightingUniformProbeGridIndex(short x, short y, short z)
: mX(x), mY(y), mZ(z) {}

CBakedLightingUniformProbeGridIndex::CBakedLightingUniformProbeGridIndex(CInputStream& in)
: mX(in.ReadInt16()), mY(in.ReadInt16()), mZ(in.ReadInt16()) {}

void CBakedLightingUniformProbeGridIndex::PutTo(COutputStream& out) const {
  out.WriteUint16(ushort(mX));
  out.WriteUint16(ushort(mY));
  out.WriteUint16(ushort(mZ));
}

CVector3f CBakedLightingUniformProbeGridIndex::AsCVector3f(const CVector3f& spacing) const {
  return CVector3f(spacing.GetX() * float(mX), spacing.GetY() * float(mY), spacing.GetZ() * float(mZ));
}

CBakedLightingUniformProbeGridMetadata::CBakedLightingUniformProbeGridMetadata(
    const CVector3f& spacing, const CBakedLightingUniformProbeGridIndex& min,
    const CBakedLightingUniformProbeGridIndex& max)
: mSpacing(spacing)
, mInvSpacing(FastReciprocalF(spacing.GetX()), FastReciprocalF(spacing.GetY()),
              FastReciprocalF(spacing.GetZ()))
, mMin(min)
, mMax(max) {}

CAABox CBakedLightingUniformProbeGridMetadata::GetGridBounds() const {
  return CAABox(mMin.AsCVector3f(mSpacing), mMax.AsCVector3f(mSpacing)).MakePaddedAABox(mSpacing * 0.5f);
}

CVector3i CBakedLightingUniformProbeGridMetadata::GetIdxDimensions() const {
  return CVector3i::FromXYZ(mMax.GetX() - mMin.GetX() + 1, mMax.GetY() - mMin.GetY() + 1,
                            mMax.GetZ() - mMin.GetZ() + 1);
}

SBakedLightingProbeLayerPhysicalTile::SBakedLightingProbeLayerPhysicalTile()
: mTile(0, 0, 0), mLayer(NLightProbe::EProbeNonlinearGPUTextureLayer(-1)) {}

SBakedLightingProbeLayerPhysicalTile::SBakedLightingProbeLayerPhysicalTile(
    const CVector3i& tile, NLightProbe::EProbeNonlinearGPUTextureLayer layer,
    const rstl::ncrc_ptr< CGraphicsTextureToken >& texture)
: mTile(tile), mLayer(layer), mTexture(texture) {}

SBakedLightingProbeLayerPhysicalTile::~SBakedLightingProbeLayerPhysicalTile() {}

CBakedLightingUniformProbeStorageData::CBakedLightingUniformProbeStorageData(
    const CBakedLightingUniformProbeGridMetadata& metadata,
    rstl::vector< SBakedLightingProbeLayerPhysicalTile >&& tiles)
: mMetadata(metadata), mTiles(rstl::move(tiles)) {}

CBakedLightingUniformProbeStorageData::~CBakedLightingUniformProbeStorageData() {}

CBakedLightingUniformProbeStorage::CBakedLightingUniformProbeStorage(
    TLockedToken< CBakedLightingUniformProbeStorageData >&& data)
: mData(rstl::move(data))
, mStorageToWorld(CTransform4f::skIdentity)
, mWorldToStorage(CTransform4f::skIdentity) {}

CBakedLightingUniformProbeStorage::~CBakedLightingUniformProbeStorage() {}

void CBakedLightingUniformProbeStorage::SetTransform(const CTransform4f& xf) {
  mStorageToWorld = xf;
  mWorldToStorage = xf.GetInverse();
}

bool CBakedLightingUniformProbeStorage::HasData() const {
  return !mData->GetMetadata().GetGridBounds().Invalid();
}

CAABox CBakedLightingUniformProbeStorage::GetLightProbeWorldBounds() const {
  return mData->GetMetadata().GetGridBounds();
}

const CTransform4f& CBakedLightingUniformProbeStorage::GetWorldToStorageTransform() const {
  return mWorldToStorage;
}

const CTransform4f& CBakedLightingUniformProbeStorage::GetStorageToWorldTransform() const {
  return mStorageToWorld;
}

rstl::memory_array< const SBakedLightingProbeLayerPhysicalTile >
CBakedLightingUniformProbeStorage::GetProbeLayerPhysicalTiles() const {
  const rstl::vector< SBakedLightingProbeLayerPhysicalTile >& tiles = mData->GetTiles();
  return rstl::memory_array< const SBakedLightingProbeLayerPhysicalTile >(tiles.data(), tiles.size());
}

rstl::single_ptr< IBakedLightingProbeStorage > NBakedLighting::build_light_probe_storage(const CToken& probes) {
  TLockedToken< CBakedLightingUniformProbeStorageData > data(probes);
  return rstl::single_ptr< IBakedLightingProbeStorage >(NEW CBakedLightingUniformProbeStorage(rstl::move(data)));
}
