#include "Kyoto/Terrain/CTerrainProjectMetaData.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using NTerrainFormat::STileMetaData;

inline void CTerrainProjectMetaData::ResizeLevels(float tileElems) {
  mElemDistances.resize(mQuadTreeDepth, mElemDistance);
  mElemDistanceReciprocals.resize(mQuadTreeDepth, 1.0f);
  mTileDistances.resize(mQuadTreeDepth, tileElems);
}

inline void CTerrainProjectMetaData::ComputeLevelDistances() {
  for (int i = 0; i < mQuadTreeDepth; ++i) {
    mElemDistances[i] *= float(1 << i);
    mElemDistanceReciprocals[i] = 1.0f / mElemDistances[i];
    mTileDistances[i] = mElemDistances[i] * mTileDistances[i];
  }
}

inline const STileMetaData& CTerrainProjectMetaData::GetTile(int level,
                                                            const CVector2i& tile) const {
  return mTiles[level][tile.GetX() + tile.GetY() * GetTileDim(level)];
}

CTerrainProjectMetaData::CTerrainProjectMetaData()
: mElemDim(0)
, mTileElemDim(0)
, mTileDim(0)
, mQuadTreeDepth(0)
, mClutterDensity(0)
, mElemDistance(1.0f)
, mElevationMid(0.0f)
, mElevationRange(0.0f)
, mTerrainDimension(0.0f)
, mTileElemCount(0)
, mOrigin(0.0f, 0.0f)
, mTerrainBounds(CAABox::skInvertedBox)
, mClutterDistributionTiles(16)
, mClutterModelsPerSample(0)
, mClutterTileElemDim(0)
, mClutterTileMaxInstances(0)
, mClutterCullResolution(0.0f) {}

CTerrainProjectMetaData::CTerrainProjectMetaData(CInputStream& in)
: mElemDim(in.ReadInt32())
, mTileElemDim(in.ReadInt32())
, mTileDim(in.ReadInt32())
, mQuadTreeDepth(in.ReadInt32())
, mClutterDensity(in.ReadInt32())
, mElemDistance(in.ReadReal32())
, mElevationMid(in.ReadReal32())
, mElevationRange(in.ReadReal32())
, mTerrainDimension(0.0f)
, mTileElemCount(0)
, mOrigin(0.0f, 0.0f)
, mTiles(in)
, mTerrainBounds(CAABox::skInvertedBox)
, mClutterDistributionTiles(in)
, mClutterModelsPerSample(in.ReadInt32())
, mClutterTileElemDim(0)
, mClutterTileMaxInstances(0)
, mClutterCullResolution(in.ReadReal32()) {
  mTileElemCount = mTileElemDim * mTileElemDim;
  mTerrainDimension = mElemDistance * float(mElemDim);
  mOrigin = CVector2f(mTerrainDimension * -0.5f, mTerrainDimension * -0.5f);
  ResizeLevels(float(mTileElemDim));
  mTerrainBounds = CAABox(
      CVector3f(mOrigin.GetX(), mOrigin.GetY(), mElevationMid - mElevationRange),
      CVector3f(mOrigin.GetX() + mTerrainDimension, mOrigin.GetY() + mTerrainDimension,
                mElevationMid + mElevationRange));
  ComputeLevelDistances();
  mClutterTileElemDim = int(mClutterCullResolution / mElemDistances[0]);
  mClutterTileMaxInstances = mClutterTileElemDim * mClutterTileElemDim * mClutterModelsPerSample;
}

float CTerrainProjectMetaData::GetElemDistance(int level) const { return mElemDistances[level]; }

void CTerrainProjectMetaData::PutTo(COutputStream& out) const {
  out.WriteInt32(mElemDim);
  out.WriteInt32(mTileElemDim);
  out.WriteInt32(mTileDim);
  out.WriteInt32(mQuadTreeDepth);
  out.WriteInt32(mClutterDensity);
  out.WriteReal32(mElemDistance);
  out.WriteReal32(mElevationMid);
  out.WriteReal32(mElevationRange);
  mTiles.PutTo(out);
  mClutterDistributionTiles.PutTo(out);
  out.WriteInt32(mClutterModelsPerSample);
  out.WriteReal32(mClutterCullResolution);
}

void CTerrainProjectMetaData::Initialize(int elemDim, int tileElemDim, float elemDistance,
                                         float elevationMid, float elevationRange,
                                         int clutterDensity, float clutterCullResolution) {
  mElemDim = elemDim;
  mTileElemDim = tileElemDim;
  mElemDistance = elemDistance;
  mElevationMid = elevationMid;
  mElevationRange = elevationRange;
  mTerrainDimension = float(elemDim) * elemDistance;
  mOrigin = CVector2f(mTerrainDimension * -0.5f, mTerrainDimension * -0.5f);
  mTileElemCount = tileElemDim * tileElemDim;
  mTileDim = elemDim / (tileElemDim < 2 ? 1 : tileElemDim);
  mClutterDensity = clutterDensity;
  mClutterCullResolution = clutterCullResolution;
  mClutterModelsPerSample = int(float(clutterDensity) * elemDistance * elemDistance);
  mQuadTreeDepth = CMath::LogBase2(mTileDim) + 1;
  ResizeLevels(float(mTileElemCount));
  ComputeLevelDistances();

  mTiles.resize(mQuadTreeDepth);
  int tileDim = mTileDim;
  for (int i = 0; i < mQuadTreeDepth; ++i) {
    mTiles[i].resize(tileDim * tileDim);
    tileDim >>= 1;
  }

  CRandom16 random(82347);
  const int modelCount = mClutterDensity * int(elemDistance * elemDistance + 0.5f);
  for (int i = 0; i < mClutterDistributionTiles.size(); ++i) {
    rstl::vector< CVector2f >& positions = mClutterDistributionTiles[i].mPositions;
    positions.reserve(modelCount);
    for (int j = 0; j < modelCount; ++j) {
      const float x = random.RangeF(0.0f, elemDistance);
      const float y = random.RangeF(0.0f, elemDistance);
      positions.push_back(CVector2f(x, y));
    }
  }
}

static inline void Merge(const STileMetaData& tile, STileMetaData& out) {
  out.mMin = CMath::FastMin(tile.mMin, out.mMin);
  out.mMax = CMath::FastMax(tile.mMax, out.mMax);
}

void CTerrainProjectMetaData::MergeTileMetaData(int level, int x, int y,
                                                STileMetaData& out) const {
  const int tileDim = GetTileDim(level);
  const int index = x + tileDim * y;
  out = mTiles[level][index];
  Merge(mTiles[level][index + 1], out);
  Merge(mTiles[level][index + tileDim], out);
  Merge(mTiles[level][index + tileDim + 1], out);
}

CVector2f CTerrainProjectMetaData::GetTilePosition(int level, const CVector2i& tile) const {
  return CVector2f(mOrigin.GetX() + mTileDistances[level] * float(tile.GetX()),
                   mOrigin.GetY() + mTileDistances[level] * float(tile.GetY()));
}

CVector2f CTerrainProjectMetaData::GetClutterTilePosition(const CVector2i& tile) const {
  return CVector2f(mOrigin.GetX() + mClutterCullResolution * float(tile.GetX()),
                   mOrigin.GetY() + mClutterCullResolution * float(tile.GetY()));
}

float CTerrainProjectMetaData::GetTerrainDimension() const { return mTerrainDimension; }

int CTerrainProjectMetaData::GetQuadTreeDepth() const { return mQuadTreeDepth; }

int CTerrainProjectMetaData::GetTileDim(int level) const { return mTileDim >> level; }

int CTerrainProjectMetaData::GetTileElemDim() const { return mTileElemDim; }

float CTerrainProjectMetaData::GetElevationMid() const { return mElevationMid; }

float CTerrainProjectMetaData::GetElevationRange() const { return mElevationRange; }

const CAABox& CTerrainProjectMetaData::GetTerrainBounds() const { return mTerrainBounds; }

float CTerrainProjectMetaData::GetElemDistanceReciprocal(int level) const {
  return mElemDistanceReciprocals[level];
}

float CTerrainProjectMetaData::GetTileDistance(int level) const { return mTileDistances[level]; }

bool CTerrainProjectMetaData::GetTileBounds(int level, const CVector2i& tile, CAABox& out) const {
  if (!IsTileIndexValid(level, tile)) {
    return false;
  }
  const STileMetaData& data = GetTile(level, tile);
  const CVector2f position = GetTilePosition(level, tile);
  const float distance = mTileDistances[level];
  out = CAABox(CVector3f(position.GetX() + mElemDistances[level] * -0.5f, position.GetY(),
                         data.mMin),
               CVector3f(distance + position.GetX(), distance + position.GetY(), data.mMax));
  return true;
}

bool CTerrainProjectMetaData::IsTileIndexValid(int level, const CVector2i& tile) const {
  const int tileDim = GetTileDim(level);
  return tile.GetX() >= 0 && tile.GetY() >= 0 && tile.GetX() < tileDim && tile.GetY() < tileDim;
}

CAABox CTerrainProjectMetaData::GetBoundsForTileRange(int level, const CVector2i& first,
                                                      const CVector2i& last) const {
  CAABox result = CAABox::skInvertedBox;
  for (int y = first.GetY(); y <= last.GetY(); ++y) {
    for (int x = first.GetX(); x <= last.GetX(); ++x) {
      CAABox box;
      if (GetTileBounds(level, CVector2i(x, y), box)) {
        result.AccumulateBounds(box.GetMinPoint());
        result.AccumulateBounds(box.GetMaxPoint());
      }
    }
  }
  return result;
}

CAABox2i CTerrainProjectMetaData::GetTileRangeForBounds(int level, const CVector3f& center,
                                                        const CVector3f& extent) const {
  return CAABox2i(GetTileIndex(level, CVector2f(center.GetX() - extent.GetX(),
                                                center.GetY() - extent.GetY())),
                  GetTileIndex(level, CVector2f(center.GetX() + extent.GetX(),
                                                center.GetY() + extent.GetY())));
}

CVector2i CTerrainProjectMetaData::GetTileIndex(int level, const CVector2f& position) const {
  const float reciprocal = 1.0f / mTileDistances[level];
  return CVector2i(int(reciprocal * (position.GetX() - mOrigin.GetX())),
                   int(reciprocal * (position.GetY() - mOrigin.GetY())));
}

CAABox2i CTerrainProjectMetaData::GetElemRangeForBounds(int level, const CVector3f& center,
                                                        const CVector3f& extent) const {
  const float least = mElemDistance * 1.1f;
  const float extentX = CMath::FastMax(extent.GetX(), least);
  const float extentY = CMath::FastMax(extent.GetY(), least);
  return CAABox2i(
      GetElemIndex(level, CVector2f(center.GetX() - extentX, center.GetY() - extentY)),
      GetElemIndex(level, CVector2f(center.GetX() + extentX, center.GetY() + extentY)) +
          CVector2i(1, 1));
}

CVector2i CTerrainProjectMetaData::GetElemIndex(int level, const CVector2f& position) const {
  // Odd rows are shifted by half an element.
  const float reciprocal = mElemDistanceReciprocals[level];
  const float row = reciprocal * position.GetY();
  const int wholeRow = int(row);
  float shift = __builtin_fabsf(row - float(wholeRow));
  if (wholeRow & 1) {
    shift = 1.0f - shift;
  }
  const float x = position.GetX() + mElemDistances[level] * shift * 0.5f;
  return CVector2i(int(reciprocal * (x - mOrigin.GetX())),
                   int(reciprocal * (position.GetY() - mOrigin.GetY())));
}

void CTerrainProjectMetaData::SetTileMetaData(int level, const CVector2i& tile,
                                              const STileMetaData& data) {
  mTiles[level][tile.GetX() + GetTileDim(level) * tile.GetY()] = data;
}

bool CTerrainProjectMetaData::GetTileMetaData(int level, const CVector2i& tile,
                                              STileMetaData& out) const {
  if (IsTileIndexValid(level, tile)) {
    out = GetTile(level, tile);
    return true;
  }
  out = STileMetaData();
  return false;
}

int CTerrainProjectMetaData::GetTileDataOffset(int level, const CVector2i& tile,
                                               int tileSize) const {
  if (!IsTileIndexValid(level, tile)) {
    return -1;
  }
  return (tile.GetX() + tile.GetY() * GetTileDim(level)) * tileSize;
}

rstl::pair< CVector2i, CVector2i >
CTerrainProjectMetaData::GetTileAndSubIndex(int level, const CVector2f& position,
                                            float subDistance) const {
  const float reciprocal = 1.0f / subDistance;
  const CVector2i tile = GetTileIndex(level, position);
  const CVector2f tilePosition = GetTilePosition(level, tile);
  return rstl::pair< CVector2i, CVector2i >(
      tile, CVector2i(int(reciprocal * (position.GetX() - tilePosition.GetX())),
                      int(reciprocal * (position.GetY() - tilePosition.GetY()))));
}

CVector2i CTerrainProjectMetaData::GetClutterTileIndex(const CVector2f& position) const {
  const float reciprocal = 1.0f / mClutterCullResolution;
  return CVector2i(int(reciprocal * (position.GetX() - mOrigin.GetX())),
                   int(reciprocal * (position.GetY() - mOrigin.GetY())));
}

CVector2i CTerrainProjectMetaData::GetMaxClutterTileIndex() const {
  const int index = int(mTerrainDimension / CMath::FastMax(1.0f, mClutterCullResolution));
  return CVector2i(index, index);
}

CVector2i CTerrainProjectMetaData::GetTileIndex(int level, const CVector3f& position) const {
  return GetTileIndex(level, CVector2f(position.GetX(), position.GetY()));
}

CVector3f CTerrainProjectMetaData::GetVertexAtElem(int level, const CVector2i& elem,
                                                   float elevation) const {
  const float distance = mElemDistances[level];
  const float shift = (elem.GetY() & 1) != 0 ? distance * -0.5f : 0.0f;
  return CVector3f(mOrigin.GetX() + (shift + distance * float(elem.GetX())),
                   distance * float(elem.GetY()) + mOrigin.GetY(), mElevationMid + elevation);
}

const CTerrainProjectMetaData::TClutterDistributions&
CTerrainProjectMetaData::GetClutterDistributionTiles() const {
  return mClutterDistributionTiles;
}

int CTerrainProjectMetaData::GetClutterModelsPerSample() const { return mClutterModelsPerSample; }

float CTerrainProjectMetaData::GetClutterCullResolution() const { return mClutterCullResolution; }

int CTerrainProjectMetaData::GetClutterTileMaxInstances() const { return mClutterTileMaxInstances; }
