#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

namespace NTerrainFormat {
// The lowest and highest elevation in a tile.
struct STileMetaData {
  STileMetaData();
  STileMetaData(float min, float max);
  STileMetaData(CInputStream& in);

  void PutTo(COutputStream& out) const;

  float mMin;
  float mMax;
};
CHECK_SIZEOF(STileMetaData, 0x8);
} // namespace NTerrainFormat

// How terrain is divided: square tiles of elements, in levels where each has a quarter of the tiles
// of the one before.
class CTerrainProjectMetaData {
public:
  typedef rstl::reserved_vector< NTerrainClutter::SClutterModelDistribution, 16 >
      TClutterDistributions;

  CTerrainProjectMetaData();
  CTerrainProjectMetaData(CInputStream& in);

  void PutTo(COutputStream& out) const;

  void Initialize(int elemDim, int tileElemDim, float elemDistance, float elevationMid,
                  float elevationRange, int clutterDensity, float clutterCullResolution);

  float GetElemDistance(int level) const;
  float GetElemDistanceReciprocal(int level) const;
  float GetTileDistance(int level) const;
  // The least and the most of four tiles next to each other.
  void MergeTileMetaData(int level, int x, int y, NTerrainFormat::STileMetaData& out) const;
  CVector2f GetTilePosition(int level, const CVector2i& tile) const;
  CVector2f GetClutterTilePosition(const CVector2i& tile) const;
  float GetTerrainDimension() const;
  int GetQuadTreeDepth() const;
  int GetTileDim(int level) const;
  int GetTileElemDim() const;
  float GetElevationMid() const;
  float GetElevationRange() const;
  const CAABox& GetTerrainBounds() const;
  // False when there is no such tile.
  bool GetTileBounds(int level, const CVector2i& tile, CAABox& out) const;
  bool IsTileIndexValid(int level, const CVector2i& tile) const;
  CAABox GetBoundsForTileRange(int level, const CVector2i& first, const CVector2i& last) const;
  CAABox2i GetTileRangeForBounds(int level, const CVector3f& center, const CVector3f& extent) const;
  CVector2i GetTileIndex(int level, const CVector2f& position) const;
  CVector2i GetTileIndex(int level, const CVector3f& position) const;
  CAABox2i GetElemRangeForBounds(int level, const CVector3f& center, const CVector3f& extent) const;
  CVector2i GetElemIndex(int level, const CVector2f& position) const;
  void SetTileMetaData(int level, const CVector2i& tile, const NTerrainFormat::STileMetaData& data);
  bool GetTileMetaData(int level, const CVector2i& tile, NTerrainFormat::STileMetaData& out) const;
  // -1 when there is no such tile.
  int GetTileDataOffset(int level, const CVector2i& tile, int tileSize) const;
  // The tile and the part of it, whose sides have the given length.
  rstl::pair< CVector2i, CVector2i > GetTileAndSubIndex(int level, const CVector2f& position,
                                                        float subDistance) const;
  CVector2i GetClutterTileIndex(const CVector2f& position) const;
  CVector2i GetMaxClutterTileIndex() const;
  CVector3f GetVertexAtElem(int level, const CVector2i& elem, float elevation) const;
  const TClutterDistributions& GetClutterDistributionTiles() const;
  int GetClutterModelsPerSample() const;
  float GetClutterCullResolution() const;
  int GetClutterTileMaxInstances() const;

private:
  typedef rstl::vector< NTerrainFormat::STileMetaData > TTiles;

  inline void ResizeLevels(float tileElems);
  inline void ComputeLevelDistances();
  inline const NTerrainFormat::STileMetaData& GetTile(int level, const CVector2i& tile) const;

  int mElemDim;
  int mTileElemDim;
  int mTileDim;
  int mQuadTreeDepth;
  int mClutterDensity;
  float mElemDistance;
  float mElevationMid;
  float mElevationRange;
  float mTerrainDimension;
  int mTileElemCount;
  CVector2f mOrigin;
  // These have one value for each level.
  rstl::vector< float > mElemDistances;
  rstl::vector< float > mElemDistanceReciprocals;
  rstl::vector< float > mTileDistances;
  rstl::vector< TTiles > mTiles;
  CAABox mTerrainBounds;
  TClutterDistributions mClutterDistributionTiles;
  int mClutterModelsPerSample;
  int mClutterTileElemDim;
  int mClutterTileMaxInstances;
  float mClutterCullResolution;
};
CHECK_SIZEOF(CTerrainProjectMetaData, 0x1a0);
