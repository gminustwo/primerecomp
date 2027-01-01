#include "Kyoto/Terrain/CToroidalPartition.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "Kyoto/Terrain/NTerrainUtils.hpp"

CToroidalPartition::CToroidalPartition(int level, int tileDim)
: mLevel(level)
, mTileDim(tileDim)
, mActiveHalfDim((tileDim - NTerrainFormat::get_default_data_tile_padding()) >> 1)
, mPosition(0.0f, 0.0f)
, mCenterTile(-1, -1)
, mFirstTile(-1, -1)
, mCenterLocalTile(-1, -1)
, mFirstLocalTile(-1, -1)
, mHalfDim(tileDim >> 1, tileDim >> 1)
, mTiles(tileDim * tileDim, STile{kTS_Dirty, NTerrainFormat::STileMetaData()})
, mIsValid(false)
, mIsDirty(true) {}

CToroidalPartition::~CToroidalPartition() {}

bool CToroidalPartition::UpdatePartition(const CTerrainProjectMetaData& metaData, const CVector2f& position) {
  bool changed = !mIsValid;
  const CVector2i tile = metaData.GetTileIndex(mLevel, position);
  const CVector2i delta = tile - mCenterTile;
  if (delta.GetX() != 0 || delta.GetY() != 0) {
    mPosition = metaData.GetTilePosition(mLevel, tile);
    mCenterTile = tile;
    mFirstTile = mCenterTile - mHalfDim;
    mCenterLocalTile = CVector2i(mCenterTile.GetX() % mTileDim, mCenterTile.GetY() % mTileDim);
    const int firstX = NTerrainUtils::wrap_index(mCenterLocalTile.GetX() - mHalfDim.GetX(), mTileDim);
    const int firstY = NTerrainUtils::wrap_index(mCenterLocalTile.GetY() - mHalfDim.GetY(), mTileDim);
    mFirstLocalTile = CVector2i(firstX, firstY);
    if (mIsValid) {
      if (delta.GetY() != 0) {
        const int count = delta.GetY() < 0 ? int(0u - uint(delta.GetY())) : delta.GetY();
        const int step = delta.GetY() > 0 ? -1 : 1;
        int row = mFirstLocalTile.GetY() - (delta.GetY() > 0 ? 1 : 0);
        for (int i = 0; i < count; ++i) {
          row = NTerrainUtils::wrap_index(row, mTileDim);
          changed |= SetStateRow(row, kTS_Loaded, kTS_Dirty);
          row += step;
        }
      }
      if (delta.GetX() != 0) {
        const int count = delta.GetX() < 0 ? int(0u - uint(delta.GetX())) : delta.GetX();
        const int step = delta.GetX() > 0 ? -1 : 1;
        int col = mFirstLocalTile.GetX() - (delta.GetX() > 0 ? 1 : 0);
        for (int i = 0; i < count; ++i) {
          col = NTerrainUtils::wrap_index(col, mTileDim);
          changed |= SetStateCol(col, kTS_Loaded, kTS_Dirty);
          col += step;
        }
      }
    }
  }
  if (!mIsValid) {
    SetAllDirty();
  }
  return changed;
}

bool CToroidalPartition::SetStateRow(int row, ETileState from, ETileState to) {
  bool changed = false;
  const long first = mTileDim * row;
  for (int i = 0; i < mTileDim; ++i) {
    STile& tile = mTiles[first + i];
    if (tile.mState == from) {
      tile.mState = to;
      changed = true;
    }
  }
  return changed;
}

bool CToroidalPartition::SetStateCol(int col, ETileState from, ETileState to) {
  bool changed = false;
  for (int i = 0; i < mTileDim; ++i) {
    STile& tile = mTiles[col + mTileDim * i];
    if (tile.mState == from) {
      tile.mState = to;
      changed = true;
    }
  }
  return changed;
}

void CToroidalPartition::SetAllDirty() {
  for (STile& tile : mTiles) {
    tile.mState = kTS_Dirty;
  }
  mIsDirty = true;
}

void CToroidalPartition::SetIsDirty(bool dirty) { mIsDirty = dirty; }

void CToroidalPartition::UpdateTileState(const CTerrainProjectMetaData& metaData, const STerrainLoadRequest& request,
                                         ETileState state) {
  STile& tile = mTiles[request.mBufferTile.GetX() + mTileDim * request.mBufferTile.GetY()];
  tile.mState = state;
  if (state == kTS_Loaded) {
    metaData.GetTileMetaData(mLevel, request.mTile, tile.mMetaData);
  } else {
    tile.mMetaData = NTerrainFormat::STileMetaData();
  }
}

bool CToroidalPartition::GetTileState(int x, int y, ETileState state) const {
  return mTiles[x + mTileDim * y].mState == state;
}

bool CToroidalPartition::UpdateValidState() {
  const int x = mCenterLocalTile.GetX();
  const int y = mCenterLocalTile.GetY();
  const int lastX = NTerrainUtils::wrap_index(x + mActiveHalfDim, mTileDim);
  const int lastY = NTerrainUtils::wrap_index(y + mActiveHalfDim, mTileDim);
  mIsValid = GetTileState(lastX, lastY, kTS_Loaded);
  const int firstX = NTerrainUtils::wrap_index(x - mActiveHalfDim, mTileDim);
  const int firstY = NTerrainUtils::wrap_index(y - mActiveHalfDim, mTileDim);
  mIsValid = mIsValid && GetTileState(firstX, firstY, kTS_Loaded);
  return mIsValid;
}

CVector2i CToroidalPartition::WorldTileIndexToLocal(const CVector2i& tile) const {
  const CVector2i local = mFirstLocalTile + (tile - mFirstTile);
  const int x = NTerrainUtils::wrap_index(local.GetX(), mTileDim);
  const int y = NTerrainUtils::wrap_index(local.GetY(), mTileDim);
  return CVector2i(x, y);
}

CVector2i CToroidalPartition::GetWorldUV(int tileElemDim) const {
  return CVector2i(mCenterTile.GetX() * tileElemDim, mCenterTile.GetY() * tileElemDim);
}

CVector2i CToroidalPartition::GetLocalUV(int tileElemDim) const {
  return CVector2i(mFirstLocalTile.GetX() * tileElemDim, mFirstLocalTile.GetY() * tileElemDim);
}

bool CToroidalPartition::GetActiveBounds(const CTerrainProjectMetaData& metaData, CAABox& bounds) const {
  if (!mIsValid) {
    return false;
  }
  const CVector2i half(mActiveHalfDim, mActiveHalfDim);
  const CVector2i first = mCenterTile - half;
  const CVector2i last = mCenterTile + half;
  bounds = metaData.GetBoundsForTileRange(mLevel, first, last);
  return mIsValid;
}

bool CToroidalPartition::GetActiveTileIndices(CVector2i& first, CVector2i& last) const {
  if (!mIsValid) {
    return false;
  }
  const CVector2i half(mActiveHalfDim, mActiveHalfDim);
  first = mCenterTile - half;
  last = mCenterTile + half;
  return mIsValid;
}

bool CToroidalPartition::GetActiveTileIndices(const CTerrainProjectMetaData& metaData, const CVector3f& min,
                                              const CVector3f& max, CVector2i& first, CVector2i& last) const {
  if (!mIsValid) {
    return false;
  }
  const CVector2i half(mActiveHalfDim, mActiveHalfDim);
  const CVector2i activeFirst = mCenterTile - half;
  const CVector2i activeLast = mCenterTile + half;
  first = metaData.GetTileIndex(mLevel, min);
  last = metaData.GetTileIndex(mLevel, max);
  const int firstX = first.GetX();
  const int firstY = first.GetY();
  first.SetX(CMath::Clamp(activeFirst.GetX(), firstX, activeLast.GetX()));
  first.SetY(CMath::Clamp(activeFirst.GetY(), firstY, activeLast.GetY()));
  const int lastX = last.GetX();
  const int lastY = last.GetY();
  last.SetX(CMath::Clamp(activeFirst.GetX(), lastX, activeLast.GetX()));
  last.SetY(CMath::Clamp(activeFirst.GetY(), lastY, activeLast.GetY()));
  return mIsValid;
}
