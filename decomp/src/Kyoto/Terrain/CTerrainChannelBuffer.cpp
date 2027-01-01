#include "Kyoto/Terrain/CTerrainChannelBuffer.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"
#include "rstl/algorithm.hpp"

CTerrainChannelBuffer::CTerrainChannelBuffer(const NTerrainFormat::STerrainChannelDescription& description,
                                             int levelCount, uint tileDim)
: mLevelCount(0)
, mTileElemDim(description.mTileDim)
, mTileDim(tileDim)
, mElemDim(description.mTileDim * tileDim)
, mTilePitch(0)
, mPitch(0)
, mTileRowSize(0)
, mTileSize(0)
, mID(description.mID) {
  mLevelCount = rstl::min_val(levelCount, description.mLODCount - description.mFirstLOD);
  mTilePitch = NTerrainFormat::compute_tile_pitch_size(description.mFormat, description.mTileDim);
  mPitch = NTerrainFormat::compute_tile_pitch_size(description.mFormat, mElemDim);
  mTileRowSize = mTileElemDim * mPitch;
  mTileSize = mTilePitch * mTileElemDim;
  mBuffers.reserve(mLevelCount);
  mRegions.reserve(mLevelCount);
  const int size = mPitch * mElemDim;
  for (int i = 0; i < mLevelCount; ++i) {
    mBuffers.push_back(rstl::single_ptr< uchar >(static_cast< uchar* >(
        CMemory::Alloc(uint(size), IAllocator::kHI_Aligned, IAllocator::kSC_Default, 8, "NA", "uint8"))));
    const CVector3i min = CVector3i::FromXYZ(0, 0, 0);
    mRegions.push_back(CAABox3i(min, CVector3i::FromXYZ(mElemDim, mElemDim, 1)));
  }
}

CTerrainChannelBuffer::~CTerrainChannelBuffer() {}

void CTerrainChannelBuffer::CommitLoadRequest(const STerrainLoadRequest& request, const uchar* data) {
  uchar* to = GetTile(request.mLevel, request.mBufferTile);
  for (int i = 0; i < mTileElemDim; ++i) {
    CBasics::FastMemCopy(to, data, mTilePitch);
    to += mPitch;
    data += mTilePitch;
  }
}

void CTerrainChannelBuffer::UpdateRenderTexture(CGraphicsDeviceContext& context, uint level,
                                                CGraphicsTextureToken& texture) const {
  const CAABox3i& region = mRegions[level];
  const int elemSize = mTilePitch / mTileElemDim;
  const int width = region.GetMaxPoint().GetX() - region.GetMinPoint().GetX();
  const int height = region.GetMaxPoint().GetY() - region.GetMinPoint().GetY();
  texture.UpdateFromMemory(context, mBuffers[level].get(), mPitch, width * elemSize * height, 0, level, region);
}

void CTerrainChannelBuffer::Update(const CVector2f&, const rstl::vector< CToroidalPartition >&,
                                   const CTerrainProjectMetaData&, const CFrustumPlanes&, CTerrainSceneNodeProxy&) {}

uchar* CTerrainChannelBuffer::GetBuffer(int level) { return mBuffers[level].get(); }

CChannelBufferElevation::CChannelBufferElevation(const NTerrainFormat::STerrainChannelDescription& description,
                                                 int levelCount, uint tileDim, const CTerrainProjectMetaData& metaData)
: CTerrainChannelBuffer(description, levelCount, tileDim)
, mEmptyElevation(-metaData.GetElevationRange())
, mEmptyTile(static_cast< uchar* >(__malloc_for_cache_line_private(uint(mTilePitch * mTileElemDim)))) {
  float* const elevations = reinterpret_cast< float* >(mEmptyTile.get());
  const int count = mTileElemDim * mTileElemDim;
  for (int i = 0; i != count; ++i) {
    elevations[i] = mEmptyElevation;
  }
}

CChannelBufferElevation::~CChannelBufferElevation() {}

void CChannelBufferElevation::CommitLoadRequest(const STerrainLoadRequest& request, const uchar* data) {
  CTerrainChannelBuffer::CommitLoadRequest(request, request.mHasData ? data : mEmptyTile.get());
}
