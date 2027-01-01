#include "Kyoto/Terrain/NTerrainFormat.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const CFourCC NTerrainFormat::k4CC_TerrainAsset('T', 'E', 'R', 'R');

namespace NTerrainFormat {

static const uint skTerrainAssetType = 0x54455252; // TERR

static const ETerrainChannelFormat skChannelFormats[] = {kTCF_32BitsB, kTCF_32Bits, kTCF_16Bits,
                                                         kTCF_8Bits, kTCF_16Bits};

uint QueryTerrainReaderVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(skTerrainAssetType)->mVersion;
}

uint QueryTerrainWriterVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(skTerrainAssetType)->mWriterVersion;
}

void set_channel_description_lod_range(STerrainChannelDescription& channel) {
  channel.mFirstLOD = 0;
  switch (channel.mID) {
  case kTCI_2:
  case kTCI_3:
  case kTCI_4:
    channel.mLODCount = 1;
    break;
  default:
    channel.mLODCount = 0x7fffffff;
    break;
  }
}

ETerrainChannelFormat get_channel_format(ETerrainChannelID channel) {
  return uint(channel) < kTCI_Max ? skChannelFormats[channel] : kTCF_32Bits;
}

SLODMeshMetaData::SLODMeshMetaData(ETerrainLODMeshExtent extent)
: mExtent(extent), mVertexExtent(get_mesh_vertex_extent(extent)) {
  mLevelVertexExtents.reserve(3);
  int levelExtent = mVertexExtent;
  for (int i = 0; i < 3; ++i) {
    levelExtent = (levelExtent + 1) >> 1;
    mLevelVertexExtents.push_back(levelExtent);
  }
}

int get_mesh_vertex_extent(ETerrainLODMeshExtent extent) { return 129 - extent * 16; }

float SLODMeshMetaData::GetLODExtentDistance(float elemDistance) const {
  return float(mVertexExtent - 1) * elemDistance;
}

STerrainChannelDescription::STerrainChannelDescription()
: mID(kTCI_Invalid)
, mFormat(kTCF_Invalid)
, x8_(0)
, mTileDim(0)
, mFirstLOD(0)
, mLODCount(0)
, mTileBlockSize(0)
, x1c_(false)
, mHasBlocks(false) {}

STerrainChannelDescription::STerrainChannelDescription(ETerrainChannelID id, int x8, int tileDim,
                                                       bool x1c, bool hasBlocks)
: mID(id)
, mFormat(get_channel_format(id))
, x8_(x8)
, mTileDim(tileDim)
, mFirstLOD(0)
, mLODCount(0)
, mTileBlockSize(hasBlocks ? compute_tile_block_size(mFormat, tileDim) : 0)
, x1c_(x1c)
, mHasBlocks(hasBlocks) {
  set_channel_description_lod_range(*this);
}

int compute_tile_block_size(ETerrainChannelFormat format, int tileDim) {
  return compute_tile_pitch_size(format, tileDim) * tileDim;
}

STerrainChannelDescription::STerrainChannelDescription(CInputStream& in)
: mID(ETerrainChannelID(in.ReadInt32()))
, mFormat(ETerrainChannelFormat(in.ReadInt32()))
, x8_(in.ReadInt32())
, mTileDim(in.ReadInt32())
, mFirstLOD(in.ReadInt32())
, mLODCount(in.ReadInt32())
, mTileBlockSize(in.ReadInt32())
, x1c_(in.ReadBool())
, mHasBlocks(in.ReadBool()) {}

void STerrainChannelDescription::PutTo(COutputStream& out) const {
  out.WriteInt32(mID);
  out.WriteInt32(mFormat);
  out.WriteInt32(x8_);
  out.WriteInt32(mTileDim);
  out.WriteInt32(mFirstLOD);
  out.WriteInt32(mLODCount);
  out.WriteInt32(mTileBlockSize);
  out.WriteBool(x1c_);
  out.WriteBool(mHasBlocks);
}

STerrainHeader::STerrainHeader()
: x0_(-1), mMinMPS(1.0f), x8_(0), xc_(0), mSeaLevel(0.0f), mWidth(0), mHeight(0), mDataBlockDim(0) {}

STerrainHeader::STerrainHeader(CInputStream& in)
: x0_(in.ReadInt32())
, mMinMPS(in.ReadReal32())
, x8_(in.ReadInt32())
, xc_(in.ReadInt32())
, mSeaLevel(in.ReadReal32())
, mWidth(in.ReadInt32())
, mHeight(in.ReadInt32())
, mDataBlockDim(in.ReadInt32())
, mLODSizes(in)
, mLODChannels(in)
, mProject(in) {
  for (int i = 0; i < kTCI_Max; ++i) {
    mChannels.push_back(STerrainChannelDescription(in));
  }
}

STerrainHeader::~STerrainHeader() {}

void STerrainHeader::PutTo(COutputStream& out) const {
  out.WriteInt32(x0_);
  out.WriteReal32(mMinMPS);
  out.WriteInt32(x8_);
  out.WriteInt32(xc_);
  out.WriteReal32(mSeaLevel);
  out.WriteInt32(mWidth);
  out.WriteInt32(mHeight);
  out.WriteInt32(mDataBlockDim);
  mLODSizes.PutTo(out);
  mLODChannels.PutTo(out);
  mProject.PutTo(out);
  for (int i = 0; i < kTCI_Max; ++i) {
    mChannels[i].PutTo(out);
  }
}

SBufferInfo::SBufferInfo() : mOffset(0), mSize(0) {}

SBufferInfo::SBufferInfo(uint offset, uint size) : mOffset(offset), mSize(size) {}

SBufferInfo::SBufferInfo(CInputStream& in) : mOffset(in.ReadUint32()), mSize(in.ReadUint32()) {}

void SBufferInfo::PutTo(COutputStream& out) const {
  out.WriteUint32(mOffset);
  out.WriteUint32(mSize);
}

SMetaData::SMetaData() : x0_(1), x4_(0) {}

SMetaData::SMetaData(CInputStream& in) : x0_(in.ReadInt32()), x4_(in.ReadInt32()), mBuffer(in) {}

void SMetaData::PutTo(COutputStream& out) const {
  out.WriteInt32(x0_);
  out.WriteInt32(x4_);
  mBuffer.PutTo(out);
}

int compute_clip_level_count(ETerrainLODMeshExtent extent, float elemDistance, float distance) {
  int count = 1;
  for (float reach = get_mesh_extent_lod_distance(extent, elemDistance); reach < distance;
       reach *= 2.0f) {
    ++count;
  }
  return count;
}

float get_mesh_extent_lod_distance(ETerrainLODMeshExtent extent, float elemDistance) {
  return float(get_mesh_vertex_extent(extent)) * elemDistance;
}

int compute_mesh_elem_extent(ETerrainLODMeshExtent extent) {
  return get_mesh_vertex_extent(extent) * 2 + 1;
}

int get_default_data_tile_padding() { return 3; }

int compute_required_buffer_tile_dimension(ETerrainLODMeshExtent extent) {
  // Tiles have 32 elements a side.
  const int tiles = int(CMath::CeilingF(float(compute_mesh_elem_extent(extent)) * (1.0f / 32.0f)));
  return CMath::CeilingPowerOfTwo(tiles + get_default_data_tile_padding());
}

int compute_tile_pitch_size(ETerrainChannelFormat format, int tileDim) {
  switch (format) {
  case kTCF_16Bits:
  case kTCF_16BitsB:
    return tileDim * 2;
  case kTCF_4Bits:
    return tileDim / 2;
  case kTCF_32Bits:
  case kTCF_32BitsB:
    return tileDim * 4;
  default:
    return tileDim;
  }
}

STileMetaData::STileMetaData() : mMin(0.0f), mMax(0.0f) {}

STileMetaData::STileMetaData(float min, float max) : mMin(min), mMax(max) {}

STileMetaData::STileMetaData(CInputStream& in) : mMin(in.ReadReal32()), mMax(in.ReadReal32()) {}

void STileMetaData::PutTo(COutputStream& out) const {
  out.WriteReal32(mMin);
  out.WriteReal32(mMax);
}

} // namespace NTerrainFormat
