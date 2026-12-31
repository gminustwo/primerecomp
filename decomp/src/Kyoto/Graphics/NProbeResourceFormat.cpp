#include "Kyoto/Graphics/NProbeResourceFormat.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NProbeResourceFormat {

SMetaData::SMetaData() : mVersion(1), mTileCount(0) {}

SMetaData::SMetaData(CInputStream& in)
: mVersion(in.ReadUint32()), mTileCount(in.ReadUint32()), mTileOffsets(in), mDataOffsets(in) {}

void SMetaData::PutTo(COutputStream& out) const {
  out.WriteUint32(mVersion);
  out.WriteUint32(mTileCount);
  mTileOffsets.PutTo(out);
  mDataOffsets.PutTo(out);
}

uint SMetaData::PeekVersion(CInputStream& in) { return in.ReadUint32(CInputStream::kRA_Peek); }

STileMetaData::STileMetaData()
: mTile(CVector3i::skZeroVector), mLayer(NLightProbe::EProbeNonlinearGPUTextureLayer(-1)) {}

STileMetaData::STileMetaData(const CVector3i& tile, NLightProbe::EProbeNonlinearGPUTextureLayer layer)
: mTile(tile), mLayer(layer) {}

STileMetaData::STileMetaData(CInputStream& in)
: mTile(in), mLayer(NLightProbe::EProbeNonlinearGPUTextureLayer(in.ReadInt32())) {}

void STileMetaData::PutTo(COutputStream& out) const {
  mTile.PutTo(out);
  out.WriteInt32(mLayer);
}

} // namespace NProbeResourceFormat
