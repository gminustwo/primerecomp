#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class IObjectStore;

// Where a level's tiles are in the file. The names of the fields are guesses.
struct STerrainLODStream {
  STerrainLODStream(uint channels, uint offset, uint size, uint tileSize, uint width, uint height,
                    const rstl::reserved_vector< int, 5 >& channelOffsets);

  uint mChannels; // a bit for each that the level has
  uint mOffset;
  uint mSize;
  uint mTileSize; // all channels
  uint mWidth;
  uint mHeight;
  rstl::reserved_vector< int, 5 > mChannelOffsets; // in a tile; -1 if the level doesn't have it
};
CHECK_SIZEOF(STerrainLODStream, 0x30);

// A terrain as its file describes it.
class CTerrainRuntimeDescription {
public:
  CTerrainRuntimeDescription(CInputStream& in, uint dataOffset, uint dataSize, const CObjectTag& tag, int storeId);
  virtual ~CTerrainRuntimeDescription();

  int GetWidth(int level) const;
  int GetHeight(int level) const;
  float GetMinMPS() const; // meters per sample
  float GetSeaLevel() const;
  uint GetDataOffset() const;
  int GetDataBlockDim() const;
  const STerrainLODStream& GetLODStream(int level) const;
  const CObjectTag& GetObjectTag() const;
  const rstl::strong_ptr< IObjectStore > GetLockedStore() const;
  const CTerrainProjectMetaData& GetMetaData() const;
  const NTerrainFormat::STerrainChannelDescription& GetChannelDescription(NTerrainFormat::ETerrainChannelID id) const;

private:
  NTerrainFormat::STerrainHeader mHeader;
  uint mDataOffset;
  uint mDataSize;
  CObjectTag mTag;
  int mStoreId;
  rstl::vector< rstl::ncrc_ptr< STerrainLODStream > > mStreams;
};
CHECK_SIZEOF(CTerrainRuntimeDescription, 0x2e0);
