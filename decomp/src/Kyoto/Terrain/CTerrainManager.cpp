#include "Kyoto/Terrain/CTerrainManager.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CTerrainSceneNodeProxy.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Terrain/CClipMapAlignment.hpp"
#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"
#include "Kyoto/Terrain/CTerrainStreamCache.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "Kyoto/Terrain/NTerrainUtils.hpp"

// Where the vertical line through the position meets the plane.
static inline CVector3f get_position_on_plane(const CPlane& plane, const CVector2f& position) {
  const CVector3f start(position.GetX(), position.GetY(), -10000.0f);
  const CVector3f end(position.GetX(), position.GetY(), 10000.0f);
  return CVector3f::Lerp(start, end, plane.ClipLineSegment(start, end));
}

CTerrainManager::CTerrainManager()
: mFinestLevel(0)
, mLoadingLevel(-1)
, mLevelCount(0)
, mHasTerrain(false)
, mForceLoad(true)
, mIsReady(false)
, mHasClutter(false)
, x58_(false)
, mWorldBounds(CAABox::skInvertedBox)
, mClutterGenerator(*this) {}

CTerrainManager::~CTerrainManager() {}

void CTerrainManager::UpdateClipMap(const CFrustumPlanes& frustum, const CVector3f& eye, float, bool force) {
  if (!mHasTerrain) {
    return;
  }
  mForceLoad |= force;
  const CVector2f position(eye.GetX(), eye.GetY());
  CTerrainProjectRuntime& runtime = *mRuntime;
  const CTerrainProjectMetaData& metaData = runtime.GetMetaData();
  const CTransform4f worldToTerrain = mNode->GetTransform().GetInverse();
  const CFrustumPlanes terrainFrustum = CFrustumPlanes::BuildTransformedUsing8Corners(worldToTerrain, frustum);
  CClipMapAlignment& clipMap = *mClipMap;
  mFinestLevel = -1;
  clipMap.Update(position, metaData.GetElemDistance(0));
  for (int i = mLevelCount - 1; i >= 0; --i) {
    if (mLoadingLevel == -1 && mCache->UpdateLODPartition(i, mClipMap->GetCenter())) {
      mLoadingLevel = i;
      mCache->FillLoadRequest(i, runtime);
    }
    mCache->UpdateChannelBuffers(position, metaData, terrainFrustum, *mNode);
    uint channels = 0;
    if (i == mLoadingLevel && runtime.LoadRequestsComplete(i, mForceLoad)) {
      mCache->CommitLoadRequest(i, runtime);
      channels = runtime.GetLODStream(uint(i)).mChannels;
      mLoadingLevel = -1;
    }
    mNode->SetLODUpdateData(i, channels,
                            mCache->GetUVOffset(i, mClipMap->GetCurrentPosition(i), NTerrainFormat::kTCI_0));
    if (mCache->UpdateValidState(i)) {
      mFinestLevel = i;
    }
  }
  mIsReady |= mForceLoad;
  mForceLoad = false;
  mNode->SetCameraFrustum(frustum);
  mNode->SetActive(IsReady());
}

bool CTerrainManager::CanStreamLOD() const { return mLoadingLevel == -1; }

bool CTerrainManager::IsReady() const { return mHasTerrain && mIsReady; }

const CAABox& CTerrainManager::GetWorldBounds() const { return mWorldBounds; }

bool CTerrainManager::HasClutterData() const { return mHasClutter; }

CVector2f CTerrainManager::GetTileTerrainPosition(int level, const CVector2i& tile) const {
  return mRuntime->GetMetaData().GetTilePosition(level, tile);
}

bool CTerrainManager::GetTileTerrainBounds(int level, const CVector2i& tile, CAABox& bounds) const {
  return mRuntime->GetMetaData().GetTileBounds(level, tile, bounds);
}

CVector3f CTerrainManager::GetWorldPosition(int level, const CVector2f& position) const {
  const CVector2i elem = mRuntime->GetMetaData().GetElemIndex(level, position);
  NTerrainUtils::CQuadTriangles triangles;
  mCache->GetQuadTriangles(level, elem, triangles);
  const CPlane plane = triangles.GetTrianglePlane(position);
  return TerrainToWorld(get_position_on_plane(plane, position));
}

CVector3f CTerrainManager::TerrainToWorld(const CVector3f& position) const {
  if (mNode) {
    return mNode->GetTransform() * position;
  }
  return position;
}

void CTerrainManager::GetWorldPositionAndNormal(int level, const CVector2f& position, CVector3f& outPosition,
                                                CVector3f& outNormal) const {
  const CVector2i elem = mRuntime->GetMetaData().GetElemIndex(level, position);
  NTerrainUtils::CQuadTriangles triangles;
  mCache->GetQuadTriangles(level, elem, triangles);
  const CPlane plane = triangles.GetTrianglePlane(position);
  outPosition = TerrainToWorld(get_position_on_plane(plane, position));
  outNormal = TerrainToWorld(plane.GetNormal());
}

CUnitVector3f CTerrainManager::TerrainToWorld(const CUnitVector3f& direction) const {
  if (mNode) {
    return CUnitVector3f(mNode->GetTransform().Rotate(direction).AsNormalized());
  }
  return direction;
}

CVector3f CTerrainManager::WorldToTerrain(const CVector3f& position) const {
  if (mNode) {
    return mNode->GetTransform().GetInverse() * position;
  }
  return position;
}

CAABox CTerrainManager::WorldToTerrain(const CAABox& box) const {
  if (mNode) {
    return box.GetTransformedAABox(mNode->GetTransform().GetInverse());
  }
  return box;
}

CAABox CTerrainManager::TerrainToWorld(const CAABox& box) const {
  if (mNode) {
    return box.GetTransformedAABox(mNode->GetTransform());
  }
  return box;
}

int CTerrainManager::GetBestLODForCollisionBounds(const CAABox& box) const {
  for (int i = 0; i < mLevelCount; ++i) {
    if (mCache->CanUseLODForCollision(i, box)) {
      return i;
    }
  }
  return -1;
}

bool CTerrainManager::RegisterTerrainNode(IObjectStore& store, const rstl::ncrc_ptr< CTerrainSceneNodeProxy >& node,
                                          const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter) {
  mNode = node;
  mHasTerrain = mNode.get() != nullptr;
  if (mHasTerrain) {
    const CObjectTag tag('TERR', mNode->GetResourceId(), mNode->GetRequesterId(), nullptr);
    mRuntime = rstl::make_ncrc_ptr< CTerrainProjectRuntime >(store, tag);
    const CTerrainProjectMetaData& metaData = mRuntime->GetMetaData();
    mWorldBounds = TerrainToWorld(metaData.GetTerrainBounds());
    const float elemDistance = metaData.GetElemDistance(0);
    const NTerrainFormat::ETerrainLODMeshExtent extent = mNode->GetMeshExtent();
    mLevelCount = NTerrainFormat::compute_clip_level_count(extent, elemDistance, metaData.GetTerrainDimension());
    const int tileDim = NTerrainFormat::compute_required_buffer_tile_dimension(extent);
    if (tileDim != 0) {
      const CVector2f center(0.0f, 0.0f);
      const float heightfieldDim = metaData.GetTerrainDimension();
      const float traversableDim = metaData.GetTerrainDimension();
      mClipMap = rstl::make_ncrc_ptr< CClipMapAlignment >(center, elemDistance, mLevelCount, heightfieldDim,
                                                          traversableDim);
      mCache =
          rstl::make_ncrc_ptr< CTerrainStreamCache >(*mRuntime, mClutterGenerator, clutter, tileDim, 0, mLevelCount);
      mHasClutter = mCache->IsChannelValid(NTerrainFormat::kTCI_4);
      if (mHasClutter) {
        mClutterGenerator.Initialize(mRuntime->GetMetaData(), clutter);
      }
      mNode->SetChannelBuffers(mCache->GetChannelBuffers());
      mNode->SetClipMap(mClipMap);
    } else {
      mHasTerrain = false;
    }
  }
  if (!mHasTerrain) {
    mRuntime = rstl::ncrc_ptr< CTerrainProjectRuntime >();
    mClipMap = rstl::ncrc_ptr< CClipMapAlignment >();
    mCache = rstl::ncrc_ptr< CTerrainStreamCache >();
  }
  return mHasTerrain;
}
