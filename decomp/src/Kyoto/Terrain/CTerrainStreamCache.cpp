#include "Kyoto/Terrain/CTerrainStreamCache.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Terrain/CChannelBufferClutter.hpp"
#include "Kyoto/Terrain/CTerrainProjectRuntime.hpp"

// Where in the square an element is.
static inline CVector2i elem_to_buffer(const CVector2i& elem, const CToroidalPartition& partition, int tileElemDim,
                                       int elemDim) {
  const int half = elemDim >> 1;
  const CVector2i offset = elem - partition.GetWorldUV(tileElemDim);
  const CVector2i local = partition.GetLocalUV(tileElemDim) + offset + CVector2i(half, half);
  return CVector2i(local.GetX() % elemDim, local.GetY() % elemDim);
}

static inline float get_elevation(const float* elevations, const CVector2i& elem, const CToroidalPartition& partition,
                                  int tileElemDim, int elemDim) {
  const CVector2i at = elem_to_buffer(elem, partition, tileElemDim, elemDim);
  return elevations[at.GetX() + at.GetY() * elemDim];
}

CTerrainStreamCache::CTerrainStreamCache(const CTerrainProjectRuntime& runtime, CTerrainClutterGenerator& generator,
                                         const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter,
                                         int tileDim, int firstLevel, int endLevel)
: mLevelCount(endLevel - firstLevel)
, mTileDim(tileDim)
, mChannelBuffers(rstl::make_ncrc_ptr< TTerrainChannelBuffers >(rstl::kRV_DefaultConstructAll))
, mMetaData(&runtime.GetMetaData()) {
  ConstructChannelBuffers(runtime, generator, clutter);
  mPartitions.reserve(mLevelCount);
  for (int i = 0; i < mLevelCount; ++i) {
    mPartitions.push_back(CToroidalPartition(i, mTileDim));
  }
}

void CTerrainStreamCache::ConstructChannelBuffers(
    const CTerrainProjectRuntime& runtime, CTerrainClutterGenerator& generator,
    const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter) {
  TTerrainChannelBuffers& buffers = *mChannelBuffers;
  for (int i = 0; i < NTerrainFormat::kTCI_Max; ++i) {
    const NTerrainFormat::ETerrainChannelID channel = NTerrainFormat::ETerrainChannelID(i);
    const NTerrainFormat::STerrainChannelDescription& description = runtime.GetChannelDescription(channel);
    if (!description.mHasBlocks) {
      continue;
    }
    switch (channel) {
    case NTerrainFormat::kTCI_0:
      buffers[i] = rstl::make_ncrc_ptr< CChannelBufferElevation >(description, mLevelCount, mTileDim, *mMetaData);
      break;
    case NTerrainFormat::kTCI_4:
      if (clutter) {
        buffers[i] = rstl::make_ncrc_ptr< CChannelBufferClutter >(generator, description, mLevelCount, mTileDim,
                                                                  *mMetaData, clutter);
      }
      break;
    default:
      buffers[i] = rstl::make_ncrc_ptr< CTerrainChannelBuffer >(description, mLevelCount, mTileDim);
      break;
    }
  }
}

CTerrainStreamCache::~CTerrainStreamCache() {}

bool CTerrainStreamCache::UpdateValidState(int level) { return mPartitions[level].UpdateValidState(); }

bool CTerrainStreamCache::UpdateLODPartition(int level, const CVector2f& position) {
  return mPartitions[level].UpdatePartition(*mMetaData, position);
}

void CTerrainStreamCache::UpdateChannelBuffers(CVector2f position, const CTerrainProjectMetaData& metaData,
                                               const CFrustumPlanes& frustum, CTerrainSceneNodeProxy& node) {
  for (rstl::ncrc_ptr< CTerrainChannelBuffer >& buffer : *mChannelBuffers) {
    if (buffer) {
      buffer->Update(position, mPartitions, metaData, frustum, node);
    }
  }
}

bool CTerrainStreamCache::FillLoadRequest(int level, CTerrainProjectRuntime& runtime) {
  CToroidalPartition& partition = mPartitions[level];
  bool hasRequests = false;
  for (int y = 0; y < mTileDim; ++y) {
    const int localY = NTerrainUtils::wrap_index(partition.GetFirstLocalTile().GetY() + y, mTileDim);
    for (int x = 0; x < mTileDim; ++x) {
      const int localX = NTerrainUtils::wrap_index(partition.GetFirstLocalTile().GetX() + x, mTileDim);
      if (partition.GetTileState(localX, localY, CToroidalPartition::kTS_Dirty)) {
        const STerrainLoadRequest request(
            level, CVector2i(localX, localY),
            CVector2i(partition.GetFirstTile().GetX() + x, partition.GetFirstTile().GetY() + y));
        runtime.QueueLoadRequest(request);
        partition.UpdateTileState(*mMetaData, request, CToroidalPartition::kTS_Loading);
        hasRequests = true;
      }
    }
  }
  if (hasRequests) {
    runtime.SubmitLoadRequests(level);
    return true;
  }
  return false;
}

bool CTerrainStreamCache::CommitLoadRequest(int level, CTerrainProjectRuntime& runtime) {
  CToroidalPartition& partition = mPartitions[level];
  const STerrainLODStream& stream = runtime.GetLODStream(level);
  TTerrainChannelBuffers& buffers = *mChannelBuffers;
  CTerrainLODLoadRequests& requests = runtime.LoadRequests();
  const uchar* data = runtime.GetReadPtr(0);
  bool committed = false;
  for (const STerrainLoadRequest& request : requests.LoadRequests()) {
    if (request.mRequest) {
      for (int i = 0; i < NTerrainFormat::kTCI_Max; ++i) {
        CTerrainChannelBuffer* const buffer = buffers[i].get();
        if (buffer != nullptr) {
          const int offset = stream.mChannelOffsets[i];
          if (offset >= 0 && level < buffer->GetLevelCount()) {
            buffer->CommitLoadRequest(request, data + offset);
          }
        }
      }
      partition.UpdateTileState(*mMetaData, request, CToroidalPartition::kTS_Loaded);
      data = runtime.GetReadPtr(stream.mTileSize);
      committed = true;
    }
  }
  requests.ClearLoadRequests();
  partition.SetIsDirty(false);
  return committed;
}

rstl::ncrc_ptr< CTerrainChannelBuffer >
CTerrainStreamCache::GetChannelBuffer(NTerrainFormat::ETerrainChannelID channel) const {
  if (mChannelBuffers) {
    return (*mChannelBuffers)[channel];
  }
  return rstl::ncrc_ptr< CTerrainChannelBuffer >();
}

CVector4f CTerrainStreamCache::GetUVOffset(int level, const CVector2f& position,
                                           NTerrainFormat::ETerrainChannelID channel) const {
  if (IsChannelValid(channel)) {
    const CTerrainChannelBuffer& buffer = *(*mChannelBuffers)[channel];
    const CVector2i elem = mMetaData->GetElemIndex(level, position);
    const CVector2i at = elem_to_buffer(elem, mPartitions[level], buffer.GetTileElemDim(), buffer.GetElemDim());
    return CVector4f(float(at.GetX()), float(at.GetY()), position.GetX(), position.GetY());
  }
  return CVector4f::skZeroVector;
}

bool CTerrainStreamCache::CanUseLODForCollision(int level, const CAABox& box) const {
  CAABox bounds = CAABox::skInvertedBox;
  return mPartitions[level].GetActiveBounds(*mMetaData, bounds) && !(box.GetMinPoint().GetX() < bounds.GetMinPoint().GetX()) &&
         !(box.GetMaxPoint().GetX() > bounds.GetMaxPoint().GetX()) && !(box.GetMinPoint().GetY() < bounds.GetMinPoint().GetY()) &&
         !(box.GetMaxPoint().GetY() > bounds.GetMaxPoint().GetY());
}

bool CTerrainStreamCache::GetWorldBounds(int level, CAABox& bounds) const {
  return mPartitions[level].GetActiveBounds(*mMetaData, bounds);
}

const rstl::ncrc_ptr< TTerrainChannelBuffers >& CTerrainStreamCache::GetChannelBuffers() const {
  return mChannelBuffers;
}

CVector3f CTerrainStreamCache::ElemIndexToVertexPosition(int level, const CVector2i& elem) const {
  const rstl::ncrc_ptr< CTerrainChannelBuffer > buffer = GetChannelBuffer(NTerrainFormat::kTCI_0);
  float elevation = 0.0f;
  if (const float* const elevations = reinterpret_cast< const float* >(buffer->GetBuffer(level))) {
    elevation = get_elevation(elevations, elem, mPartitions[level], buffer->GetTileElemDim(), buffer->GetElemDim());
  }
  return mMetaData->GetVertexAtElem(level, elem, elevation);
}

bool CTerrainStreamCache::GetActiveTileIndices(int level, CVector2i& first, CVector2i& last) const {
  return mPartitions[level].GetActiveTileIndices(first, last);
}

bool CTerrainStreamCache::GetActiveTileIndices(int level, const CVector3f& min, const CVector3f& max, CVector2i& first,
                                               CVector2i& last) const {
  return mPartitions[level].GetActiveTileIndices(*mMetaData, min, max, first, last);
}

bool CTerrainStreamCache::GetActiveDataIndices(int level, const CVector3f& min, const CVector3f& max, CVector2i& first,
                                               CVector2i& last) const {
  first = mMetaData->GetElemIndex(level, CVector2f(min.GetX(), min.GetY()));
  last = mMetaData->GetElemIndex(level, CVector2f(max.GetX(), max.GetY()));
  return true;
}

bool CTerrainStreamCache::GetQuadTriangles(int level, const CVector2i& quad,
                                           NTerrainUtils::CQuadTriangles& triangles) const {
  const rstl::ncrc_ptr< CTerrainChannelBuffer > buffer = GetChannelBuffer(NTerrainFormat::kTCI_0);
  if (!buffer) {
    return false;
  }
  const float* const elevations = reinterpret_cast< const float* >(buffer->GetBuffer(level));
  if (elevations == nullptr) {
    return false;
  }
  const CToroidalPartition& partition = mPartitions[level];
  NTerrainUtils::CQuadTriangles::TVertices& vertices = triangles.Vertices();
  const int elemDim = buffer->GetElemDim();
  const int tileElemDim = buffer->GetTileElemDim();
  for (int i = 0; i < 5; ++i) {
    const CVector2i elem = NTerrainUtils::get_quad_vertex_index(NTerrainUtils::EIsoQuadVertex(i), quad);
    vertices[i] =
        mMetaData->GetVertexAtElem(level, elem, get_elevation(elevations, elem, partition, tileElemDim, elemDim));
  }
  triangles.SetOddRow(quad.GetY() % 2 == 1);
  return false;
}

bool CTerrainStreamCache::IsChannelValid(NTerrainFormat::ETerrainChannelID channel) const {
  return mChannelBuffers && (*mChannelBuffers)[channel];
}
