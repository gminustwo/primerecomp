#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Terrain/CTerrainClutterGenerator.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CClipMapAlignment;
class CFrustumPlanes;
class CTerrainProjectRuntime;
class CTerrainSceneNodeProxy;
class CTerrainStreamCache;
class CVector2i;
class IObjectStore;

// The terrain that is loaded, if there is one. The names of the fields are guesses.
class CTerrainManager {
public:
  CTerrainManager();
  virtual ~CTerrainManager();
  // Loads what is around the eye and hides what the frustum doesn't see; when forced, waits until it is there.
  virtual void UpdateClipMap(const CFrustumPlanes& frustum, const CVector3f& eye, float dt, bool force);

  bool CanStreamLOD() const;
  bool IsReady() const;
  const CAABox& GetWorldBounds() const;
  bool HasClutterData() const;
  CVector2f GetTileTerrainPosition(int level, const CVector2i& tile) const;
  // False when there is no such tile.
  bool GetTileTerrainBounds(int level, const CVector2i& tile, CAABox& bounds) const;
  // The ground at a place.
  CVector3f GetWorldPosition(int level, const CVector2f& position) const;
  void GetWorldPositionAndNormal(int level, const CVector2f& position, CVector3f& outPosition,
                                 CVector3f& outNormal) const;
  CVector3f TerrainToWorld(const CVector3f& position) const;
  CUnitVector3f TerrainToWorld(const CUnitVector3f& direction) const;
  CAABox TerrainToWorld(const CAABox& box) const;
  CVector3f WorldToTerrain(const CVector3f& position) const;
  CAABox WorldToTerrain(const CAABox& box) const;
  // -1 when no level has it all.
  int GetBestLODForCollisionBounds(const CAABox& box) const;
  // False when it can't be used.
  bool RegisterTerrainNode(IObjectStore& store, const rstl::ncrc_ptr< CTerrainSceneNodeProxy >& node,
                           const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter);

protected:
  rstl::ncrc_ptr< CTerrainSceneNodeProxy > mNode;
  rstl::ncrc_ptr< CTerrainProjectRuntime > mRuntime;
  rstl::ncrc_ptr< CClipMapAlignment > mClipMap;
  rstl::ncrc_ptr< CTerrainStreamCache > mCache;
  int mFinestLevel; // of those that are loaded
  int mLoadingLevel; // -1: none
  int mLevelCount;
  bool mHasTerrain;
  bool mForceLoad;
  bool mIsReady;
  bool mHasClutter;
  bool x58_;
  CAABox mWorldBounds;
  CTerrainClutterGenerator mClutterGenerator;
};
CHECK_SIZEOF(CTerrainManager, 0x1d8);
