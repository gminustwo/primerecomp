#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Terrain/CTerrainProjectMetaData.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CVector3f;
struct STerrainLoadRequest;

// Which tiles of a level are in memory: a square around the camera whose rows and columns are used again on the other
// side when it moves. The names of the fields are guesses.
class CToroidalPartition {
public:
  enum ETileState { kTS_Loaded, kTS_Dirty, kTS_Loading };

  CToroidalPartition(int level, int tileDim);
  ~CToroidalPartition();

  // Whether there is something to load.
  bool UpdatePartition(const CTerrainProjectMetaData& metaData, const CVector2f& position);
  // These two change only the tiles in the state from; whether there was one.
  bool SetStateRow(int row, ETileState from, ETileState to);
  bool SetStateCol(int col, ETileState from, ETileState to);
  void SetAllDirty();
  void SetIsDirty(bool dirty);
  void UpdateTileState(const CTerrainProjectMetaData& metaData, const STerrainLoadRequest& request, ETileState state);
  bool GetTileState(int x, int y, ETileState state) const;
  bool UpdateValidState();
  CVector2i WorldTileIndexToLocal(const CVector2i& tile) const;
  // In elements; the size is that of a tile.
  CVector2i GetWorldUV(int tileElemDim) const;
  CVector2i GetLocalUV(int tileElemDim) const;
  // False when the tiles around the camera aren't loaded.
  bool GetActiveBounds(const CTerrainProjectMetaData& metaData, CAABox& bounds) const;
  bool GetActiveTileIndices(CVector2i& first, CVector2i& last) const;
  bool GetActiveTileIndices(const CTerrainProjectMetaData& metaData, const CVector3f& min, const CVector3f& max,
                            CVector2i& first, CVector2i& last) const;

  inline const CVector2i& GetFirstTile() const { return mFirstTile; }
  inline const CVector2i& GetFirstLocalTile() const { return mFirstLocalTile; }

private:
  struct STile {
    ETileState mState;
    NTerrainFormat::STileMetaData mMetaData;
  };

  int mLevel;
  int mTileDim;
  int mActiveHalfDim; // without the tiles at the edges
  CVector2f mPosition;
  CVector2i mCenterTile;
  CVector2i mFirstTile;
  // The same two in the square.
  CVector2i mCenterLocalTile;
  CVector2i mFirstLocalTile;
  CVector2i mHalfDim;
  rstl::vector< STile > mTiles;
  bool mIsValid : 1;
  bool mIsDirty : 1;
};
CHECK_SIZEOF(CToroidalPartition, 0x58);
