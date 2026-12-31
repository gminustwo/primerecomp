#include "Kyoto/Terrain/CChannelBufferClutter.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CTerrainSceneNodeProxy.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Terrain/CTerrainClutterGenerator.hpp"
#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"
#include "rstl/algorithm.hpp"

CChannelBufferClutter::CChannelBufferClutter(CTerrainClutterGenerator& generator,
                                             const NTerrainFormat::STerrainChannelDescription& description,
                                             int levelCount, uint tileDim, const CTerrainProjectMetaData& metaData,
                                             const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& data)
: CTerrainChannelBuffer(description, levelCount, tileDim)
, mGenerator(generator)
, mClutterTileDim(NTerrainClutter::compute_required_clutter_tile_dimension(data->GetClutterDistanceMax(),
                                                                           metaData.GetClutterCullResolution()))
, mTileElemCount(mTileElemDim * mTileElemDim)
, mFirstTilePosition(0.0f, 0.0f)
, mCenterTile(-1, -1)
, mCenterLocalTile(-1, -1)
, mFirstTile(-1, -1)
, mFirstLocalTile(-1, -1)
, mHalfDim(mClutterTileDim >> 1, mClutterTileDim >> 1)
, mMaxInstances(0)
, mSourceInstanceSize(NTerrainClutter::get_clutter_source_instance_size())
, mRenderInstanceSize(NTerrainClutter::get_clutter_render_instance_size())
, mHasData(false)
, mDensityScale(1.0f)
, mRegenerate(false) {
  mMaxInstances = NTerrainClutter::compute_max_instances(
      data->GetClutterDistanceMax(), metaData.GetClutterCullResolution(), metaData.GetClutterTileMaxInstances());
  const uint count = uint(mClutterTileDim * mClutterTileDim);
  mTiles.reserve(count);
  mTileStates.resize(int(count));
  for (uint i = 0; i < count; ++i) {
    mTiles.push_back(rstl::make_ncrc_ptr< NTerrainClutter::CClutterInstanceTile >(
        metaData.GetClutterTileMaxInstances(), mSourceInstanceSize));
  }
}

CChannelBufferClutter::~CChannelBufferClutter() {}

void CChannelBufferClutter::CommitLoadRequest(const STerrainLoadRequest& request, const uchar* data) {
  if (request.mLevel != 0) {
    return;
  }
  mHasData = true;
  CBasics::FastMemCopy(GetClutterTile(request.mLevel, request.mBufferTile), data, mTileSize);
}

void CChannelBufferClutter::UpdateRenderTexture(CGraphicsDeviceContext&, uint, CGraphicsTextureToken&) const {}

void CChannelBufferClutter::Update(const CVector2f& position, const rstl::vector< CToroidalPartition >& partitions,
                                   const CTerrainProjectMetaData& metaData, const CFrustumPlanes& frustum,
                                   CTerrainSceneNodeProxy& node) {
  if (!mGenerator.CanGenerateClutter() || !mHasData) {
    return;
  }
  const int modelCount = mGenerator.GetModelCount();
  if (mModelCounts.size() < modelCount) {
    mModelCounts.resize(modelCount);
  }
  for (NTerrainClutter::SModelInstanceCounts& counts : mModelCounts) {
    counts = NTerrainClutter::SModelInstanceCounts();
  }
  const CVector2i tile = metaData.GetClutterTileIndex(position);
  if (tile != mCenterTile || mRegenerate) {
    UpdateToroidalData(tile, metaData);
    const CToroidalPartition& partition = partitions[0];
    const float tileDistance = metaData.GetClutterCullResolution();
    for (int y = 0; y < mClutterTileDim; ++y) {
      const int localY = NTerrainUtils::wrap_index(mFirstLocalTile.GetY() + y, mClutterTileDim);
      for (int x = 0; x < mClutterTileDim; ++x) {
        const int localX = NTerrainUtils::wrap_index(mFirstLocalTile.GetX() + x, mClutterTileDim);
        const int local = localX + mClutterTileDim * localY;
        if (mTileStates[local] == kTS_Empty) {
          const CVector2f at(tileDistance * float(x) + mFirstTilePosition.GetX(),
                             tileDistance * float(y) + mFirstTilePosition.GetY());
          const rstl::pair< CVector2i, CVector2i > index = metaData.GetTileAndSubIndex(0, at, tileDistance);
          const CVector4i tileIndex(index.first.GetX(), index.first.GetY(), index.second.GetX(), index.second.GetY());
          const CVector2i loadedTile = partition.WorldTileIndexToLocal(index.first);
          const rstl::memory_array< const SClutterSetDistributionEntry > entries = GetLoadedTileEntries(0, loadedTile);
          mGenerator.GenerateClutterSourceInstances(0, mTileElemDim, entries, tileIndex, mTiles[local], mDensityScale);
          mTileStates[local] = kTS_Filled;
        }
      }
    }
    mRegenerate = false;
  }
  for (rstl::ncrc_ptr< NTerrainClutter::CClutterInstanceTile >& clutterTile : mTiles) {
    const bool visible = frustum.BoxInFrustumPlanes(clutterTile->GetBounds());
    clutterTile->SetIsVisible(visible);
    if (visible) {
      clutterTile->AppendModelCounts(mModelCounts);
    }
  }
  int offset = 0;
  for (NTerrainClutter::SModelInstanceCounts& counts : mModelCounts) {
    if (counts.mCount > 0) {
      counts.mOffset = offset;
      offset += counts.mSize;
    }
  }
  node.SetClutterInstances(*this);
}

void CChannelBufferClutter::UpdateToroidalData(const CVector2i& tile, const CTerrainProjectMetaData& metaData) {
  const CVector2i delta = tile - mCenterTile;
  mCenterTile = tile;
  mFirstTile = mCenterTile - mHalfDim;
  mFirstTilePosition = metaData.GetClutterTilePosition(mFirstTile);
  mCenterLocalTile = CVector2i(mCenterTile.GetX() % mClutterTileDim, mCenterTile.GetY() % mClutterTileDim);
  const int firstX = NTerrainUtils::wrap_index(mCenterLocalTile.GetX() - mHalfDim.GetX(), mClutterTileDim);
  const int firstY = NTerrainUtils::wrap_index(mCenterLocalTile.GetY() - mHalfDim.GetY(), mClutterTileDim);
  mFirstLocalTile = CVector2i(firstX, firstY);
  if (delta.GetY() != 0) {
    const int count = delta.GetY() < 0 ? -delta.GetY() : delta.GetY();
    const int step = delta.GetY() > 0 ? -1 : 1;
    int row = mFirstLocalTile.GetY() - (delta.GetY() > 0 ? 1 : 0);
    for (int i = 0; i < count; ++i) {
      row = NTerrainUtils::wrap_index(row, mClutterTileDim);
      SetRowState(row, kTS_Empty);
      row += step;
    }
  }
  if (delta.GetX() != 0) {
    const int count = delta.GetX() < 0 ? -delta.GetX() : delta.GetX();
    const int step = delta.GetX() > 0 ? -1 : 1;
    int col = mFirstLocalTile.GetX() - (delta.GetX() > 0 ? 1 : 0);
    for (int i = 0; i < count; ++i) {
      col = NTerrainUtils::wrap_index(col, mClutterTileDim);
      SetColState(col, kTS_Empty);
      col += step;
    }
  }
}

rstl::memory_array< const SClutterSetDistributionEntry >
CChannelBufferClutter::GetLoadedTileEntries(int level, const CVector2i& tile) const {
  return rstl::memory_array< const SClutterSetDistributionEntry >(
      reinterpret_cast< const SClutterSetDistributionEntry* >(GetClutterTile(level, tile)), mTileElemCount);
}

void CChannelBufferClutter::SetRowState(int row, ETileState state) {
  for (int i = 0; i < mClutterTileDim; ++i) {
    mTileStates[long(mClutterTileDim * row) + i] = state;
  }
}

void CChannelBufferClutter::SetColState(int col, ETileState state) {
  for (int i = 0; i < mClutterTileDim; ++i) {
    mTileStates[col + mClutterTileDim * i] = state;
  }
}

int CChannelBufferClutter::GetModelCount() const { return mGenerator.GetModelCount(); }

int CChannelBufferClutter::GetMaxModelInstances() const { return mMaxInstances; }

int CChannelBufferClutter::GetMaxTileCount() const { return mClutterTileDim * mClutterTileDim; }

const CChannelBufferClutter::TCounts& CChannelBufferClutter::GetModelInstanceCounts() const { return mModelCounts; }

const CChannelBufferClutter::TTiles& CChannelBufferClutter::GetClutterInstanceTiles() const { return mTiles; }

void CChannelBufferClutter::SetDensityScale(float scale) {
  if (__builtin_fabsf(mDensityScale - scale) < 0.00001f) {
    return;
  }
  mDensityScale = scale;
  mRegenerate = true;
  for (ETileState& state : mTileStates) {
    state = kTS_Empty;
  }
}
