#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Terrain/CTerrainProjectMetaData.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// How terrain is stored.
namespace NTerrainFormat {

extern const CFourCC k4CC_TerrainAsset;

// The names of these three's values are guesses.
enum ETerrainLODMeshExtent { kTLME_Invalid = -1, kTLME_Largest, kTLME_Default = 5 };
enum ETerrainChannelID { kTCI_Invalid = -1, kTCI_0, kTCI_1, kTCI_2, kTCI_3, kTCI_4, kTCI_Max };
enum ETerrainChannelFormat {
  kTCF_Invalid = -1,
  kTCF_16Bits,
  kTCF_4Bits,
  kTCF_32Bits,
  kTCF_8Bits,
  kTCF_16BitsB,
  kTCF_32BitsB
};

struct SLODMeshMetaData {
  SLODMeshMetaData(ETerrainLODMeshExtent extent);

  float GetLODExtentDistance(float elemDistance) const;

  ETerrainLODMeshExtent mExtent;
  int mVertexExtent;
  rstl::vector< int > mLevelVertexExtents; // each about half of the one before
};
CHECK_SIZEOF(SLODMeshMetaData, 0x18);

struct STerrainChannelDescription {
  STerrainChannelDescription();
  STerrainChannelDescription(ETerrainChannelID id, int x8, int tileDim, bool x1c, bool hasBlocks);
  STerrainChannelDescription(CInputStream& in);

  void PutTo(COutputStream& out) const;

  ETerrainChannelID mID;
  ETerrainChannelFormat mFormat;
  int x8_;
  int mTileDim;
  int mFirstLOD;
  int mLODCount;
  int mTileBlockSize;
  bool x1c_;
  bool mHasBlocks;
};
CHECK_SIZEOF(STerrainChannelDescription, 0x20);

struct STerrainHeader {
  STerrainHeader();
  STerrainHeader(CInputStream& in);
  ~STerrainHeader();

  void PutTo(COutputStream& out) const;

  int x0_;
  float mMinMPS; // meters per sample
  int x8_;
  int xc_;
  float mSeaLevel;
  int mWidth;
  int mHeight;
  int mDataBlockDim;
  // These have one value for each level.
  rstl::vector< uint > mLODSizes;
  rstl::vector< uint > mLODChannels; // a bit for each channel
  CTerrainProjectMetaData mProject;
  rstl::reserved_vector< STerrainChannelDescription, 5 > mChannels;
};
CHECK_SIZEOF(STerrainHeader, 0x288);

struct SBufferInfo {
  SBufferInfo();
  SBufferInfo(uint offset, uint size);
  SBufferInfo(CInputStream& in);

  void PutTo(COutputStream& out) const;

  uint mOffset;
  uint mSize;
};
CHECK_SIZEOF(SBufferInfo, 0x8);

struct SMetaData {
  SMetaData();
  SMetaData(CInputStream& in);

  void PutTo(COutputStream& out) const;

  int x0_;
  int x4_;
  SBufferInfo mBuffer;
};
CHECK_SIZEOF(SMetaData, 0x10);

uint QueryTerrainReaderVersion();
uint QueryTerrainWriterVersion();

void set_channel_description_lod_range(STerrainChannelDescription& channel);
ETerrainChannelFormat get_channel_format(ETerrainChannelID channel);

int get_mesh_vertex_extent(ETerrainLODMeshExtent extent);
int compute_clip_level_count(ETerrainLODMeshExtent extent, float elemDistance, float distance);
float get_mesh_extent_lod_distance(ETerrainLODMeshExtent extent, float elemDistance);
int compute_mesh_elem_extent(ETerrainLODMeshExtent extent);

int get_default_data_tile_padding();
int compute_required_buffer_tile_dimension(ETerrainLODMeshExtent extent);
// In bytes: a row of a tile and all of it.
int compute_tile_pitch_size(ETerrainChannelFormat format, int tileDim);
int compute_tile_block_size(ETerrainChannelFormat format, int tileDim);

} // namespace NTerrainFormat
