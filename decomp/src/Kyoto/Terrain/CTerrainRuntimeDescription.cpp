#include "Kyoto/Terrain/CTerrainRuntimeDescription.hpp"

#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/IObjectStore.hpp"

STerrainLODStream::STerrainLODStream(uint channels, uint offset, uint size, uint tileSize, uint width, uint height,
                                     const rstl::reserved_vector< int, 5 >& channelOffsets)
: mChannels(channels)
, mOffset(offset)
, mSize(size)
, mTileSize(tileSize)
, mWidth(width)
, mHeight(height)
, mChannelOffsets(channelOffsets) {}

CTerrainRuntimeDescription::CTerrainRuntimeDescription(CInputStream& in, uint dataOffset, uint dataSize,
                                                       const CObjectTag& tag, int storeId)
: mHeader(in), mDataOffset(dataOffset), mDataSize(dataSize), mTag(tag), mStoreId(storeId) {
  const int levelCount = mHeader.mProject.GetQuadTreeDepth();
  mStreams.reserve(levelCount);
  uint width = mHeader.mWidth;
  uint height = mHeader.mHeight;
  rstl::reserved_vector< int, 5 > channelOffsets(NTerrainFormat::kTCI_Max, 0);
  uint offset = 0;
  for (int i = 0; i < levelCount; ++i) {
    const uint channels = mHeader.mLODChannels[i];
    uint tileSize = 0;
    for (int channel = 0; channel < NTerrainFormat::kTCI_Max; ++channel) {
      if ((channels >> channel & 1) != 0) {
        channelOffsets[channel] = tileSize;
        tileSize += mHeader.mChannels[channel].mTileBlockSize;
      } else {
        channelOffsets[channel] = -1;
      }
    }
    const uint size = mHeader.mLODSizes[i];
    mStreams.push_back(rstl::ncrc_ptr< STerrainLODStream >(
        NEW STerrainLODStream(channels, offset, size, tileSize, width, height, channelOffsets)));
    offset += size;
    width >>= 1;
    height >>= 1;
  }
}

CTerrainRuntimeDescription::~CTerrainRuntimeDescription() {}

int CTerrainRuntimeDescription::GetWidth(int level) const { return mStreams[level]->mWidth; }

int CTerrainRuntimeDescription::GetHeight(int level) const { return mStreams[level]->mHeight; }

float CTerrainRuntimeDescription::GetMinMPS() const { return mHeader.mMinMPS; }

float CTerrainRuntimeDescription::GetSeaLevel() const { return mHeader.mSeaLevel; }

uint CTerrainRuntimeDescription::GetDataOffset() const { return mDataOffset; }

int CTerrainRuntimeDescription::GetDataBlockDim() const { return mHeader.mDataBlockDim; }

const STerrainLODStream& CTerrainRuntimeDescription::GetLODStream(int level) const { return *mStreams[level]; }

const CObjectTag& CTerrainRuntimeDescription::GetObjectTag() const { return mTag; }

const rstl::strong_ptr< IObjectStore > CTerrainRuntimeDescription::GetLockedStore() const {
  return CStoreManager::GetStoreById(mStoreId).lock();
}

const CTerrainProjectMetaData& CTerrainRuntimeDescription::GetMetaData() const { return mHeader.mProject; }

const NTerrainFormat::STerrainChannelDescription&
CTerrainRuntimeDescription::GetChannelDescription(NTerrainFormat::ETerrainChannelID id) const {
  return mHeader.mChannels[id];
}
