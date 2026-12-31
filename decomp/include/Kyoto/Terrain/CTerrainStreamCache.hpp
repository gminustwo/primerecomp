#pragma once

#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Terrain/CTerrainChannelBuffer.hpp"
#include "Kyoto/Terrain/CToroidalPartition.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "Kyoto/Terrain/NTerrainUtils.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTerrainClutterGenerator;
class CTerrainProjectRuntime;

// The part of a terrain around the camera that is in memory. The names of the fields are guesses.
class CTerrainStreamCache {
public:
  CTerrainStreamCache(const CTerrainProjectRuntime& runtime, CTerrainClutterGenerator& generator,
                      const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter, int tileDim, int firstLevel,
                      int endLevel);
  virtual ~CTerrainStreamCache();

  void ConstructChannelBuffers(const CTerrainProjectRuntime& runtime, CTerrainClutterGenerator& generator,
                               const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter);
  bool UpdateValidState(int level);
  bool UpdateLODPartition(int level, const CVector2f& position);
  void UpdateChannelBuffers(CVector2f position, const CTerrainProjectMetaData& metaData, const CFrustumPlanes& frustum,
                            CTerrainSceneNodeProxy& node);
  // Whether there was something to load.
  bool FillLoadRequest(int level, CTerrainProjectRuntime& runtime);
  bool CommitLoadRequest(int level, CTerrainProjectRuntime& runtime);
  rstl::ncrc_ptr< CTerrainChannelBuffer > GetChannelBuffer(NTerrainFormat::ETerrainChannelID channel) const;
  // Where in the square the position is, and the position itself.
  CVector4f GetUVOffset(int level, const CVector2f& position, NTerrainFormat::ETerrainChannelID channel) const;
  bool CanUseLODForCollision(int level, const CAABox& box) const;
  bool GetWorldBounds(int level, CAABox& bounds) const;
  const rstl::ncrc_ptr< TTerrainChannelBuffers >& GetChannelBuffers() const;
  CVector3f ElemIndexToVertexPosition(int level, const CVector2i& elem) const;
  bool GetActiveTileIndices(int level, CVector2i& first, CVector2i& last) const;
  bool GetActiveTileIndices(int level, const CVector3f& min, const CVector3f& max, CVector2i& first,
                            CVector2i& last) const;
  bool GetActiveDataIndices(int level, const CVector3f& min, const CVector3f& max, CVector2i& first,
                            CVector2i& last) const;
  // Always says false.
  bool GetQuadTriangles(int level, const CVector2i& quad, NTerrainUtils::CQuadTriangles& triangles) const;
  bool IsChannelValid(NTerrainFormat::ETerrainChannelID channel) const;

private:
  int mLevelCount;
  int mTileDim;
  rstl::vector< CToroidalPartition > mPartitions; // for each level
  rstl::ncrc_ptr< TTerrainChannelBuffers > mChannelBuffers;
  const CTerrainProjectMetaData* mMetaData;
};
CHECK_SIZEOF(CTerrainStreamCache, 0x38);
