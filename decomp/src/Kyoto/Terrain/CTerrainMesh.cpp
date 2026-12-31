#include "Kyoto/Terrain/CTerrainMesh.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Terrain/CClipMapAlignment.hpp"

using NTerrainFormat::ETerrainLODMeshExtent;
using NTerrainFormat::SLODMeshMetaData;

// How many sizes of the major and spacer meshes there are, each half as large as the one before.
static const int skMeshLevels = 3;

CTerrainMesh::SModelInstancingInfo::SModelInstancingInfo() : mFirst(0), mCount(0) {}

CTerrainMesh::SModelInstancingData::SModelInstancingData() : mStride(0) {}

CTerrainMesh::SShaderInstanceGroup::SShaderInstanceGroup() {}

template < typename... TIndices >
[[gnu::always_inline]] static inline void SetOrder(rstl::vector< int >& order, TIndices... indices) {
  order.reserve(sizeof...(indices));
  (order.push_back(indices), ...);
}

CTerrainMesh::CTerrainMesh(int levelCount, float elemDistance, float elevationMid,
                           float elevationRange)
: mRenderFlags(0xffff)
, mLevelCount(levelCount)
, mVertexExtent(0)
, mSubdivisions(2)
, mElemDistance(elemDistance)
, mElevationMid(elevationMid)
, mElevationRange(elevationRange)
, mFullExtent(0.0f)
, mMajorOrders(4)
, mOuterOrders(4)
, mQuarterOrders(4)
, mMaxInstances(0)
, mView(kV_North)
, mCenter(0.0f, 0.0f)
, mMesh(NTerrainFormat::kTLME_Invalid)
, mBlendMesh(NTerrainFormat::kTLME_Invalid)
, mSplatBlendDistance(0.0f)
, mSplatBlendRange(20.0f)
, mNearBounds(CAABox2f::BuildInvertedBox())
, mBlendBounds(CAABox2f::BuildInvertedBox()) {
  SetOrder(mMajorOrders[kV_North], 0, 1, 2, 3);
  SetOrder(mMajorOrders[kV_East], 0, 2, 1, 3);
  SetOrder(mMajorOrders[kV_South], 3, 2, 1, 0);
  SetOrder(mMajorOrders[kV_West], 1, 3, 0, 2);

  SetOrder(mOuterOrders[kV_North], 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11);
  SetOrder(mOuterOrders[kV_East], 8, 6, 4, 0, 9, 1, 10, 2, 11, 7, 5, 3);
  SetOrder(mOuterOrders[kV_South], 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0);
  SetOrder(mOuterOrders[kV_West], 3, 5, 7, 11, 2, 10, 1, 9, 0, 4, 6, 8);

  mQuarterPositions.clear();
  mQuarterPositions.reserve(4);
  mQuarterPositions.push_back(CVector2f(0.0f, 0.0f));
  mQuarterPositions.push_back(CVector2f(1.0f, 0.0f));
  mQuarterPositions.push_back(CVector2f(0.0f, 1.0f));
  mQuarterPositions.push_back(CVector2f(1.0f, 1.0f));

  SetOrder(mQuarterOrders[kV_North], 0, 1, 2, 3);
  SetOrder(mQuarterOrders[kV_East], 0, 2, 3, 1);
  SetOrder(mQuarterOrders[kV_South], 2, 3, 1, 0);
  SetOrder(mQuarterOrders[kV_West], 1, 3, 0, 2);

  RebuildTerrainMeshes(NTerrainFormat::kTLME_Default);
  RebuildBlendRange(NTerrainFormat::kTLME_Default);

  mMaxInstances = mLevelCount * 199 + 64;
  mGroups.resize(kSG_Max);
  for (int i = 0; i < kSG_Max; ++i) {
    SShaderInstanceGroup& group = mGroups[i];
    group.mInstances.reserve(mMaxInstances);

    CGraphicsVertexComponentCollector components(1);
    components.Add(kVC_16, kVDF_Float4);
    components.MarkInstanced(1);
    components.Finalize();

    SBuildVertexBufferParams params;
    params.mVertexCount = 0;
    params.x24_ = 2;
    params.mComponents.swap(components.Components());
    params.mBuffers.reserve(1);
    params.mBuffers.push_back(
        SVertexDataBuffer(0, EBufferType(1), rstl::auto_ptr< uchar >(), 0));
    const rstl::ncrc_ptr< CGraphicsVertexBufferToken > buffer =
        CGraphicsTokenFactory::BuildVertexBufferToken();
    CGraphicsServerDevice::BuildVertexBufferResource(*buffer, params);

    group.mData.mStride = components.GetOffset(0);
    group.mData.mInfos.resize(kLT_Max);
    group.mData.mBuffer = buffer;
  }
}

[[gnu::always_inline]] static inline rstl::reserved_vector< NTerrainUtils::TMeshBuffers, 4 >
BuildLattices(int width, int height, bool a, bool b, bool c, bool d) {
  rstl::reserved_vector< NTerrainUtils::TMeshBuffers, 4 > meshes;
  meshes.push_back(NTerrainUtils::create_lattice_view_north(width, height, a));
  meshes.push_back(NTerrainUtils::create_lattice_view_east(width, height, b));
  meshes.push_back(NTerrainUtils::create_lattice_view_south(width, height, c));
  meshes.push_back(NTerrainUtils::create_lattice_view_west(width, height, d));
  return meshes;
}

typedef rstl::vector< rstl::reserved_vector< NTerrainUtils::TMeshBuffers, 4 >,
                      rstl::tracked_allocator< IAllocator::ECategory(33), IAllocator::EHint(0),
                                               8 > >
    TViewMeshes;

// The strips between major squares, and where they are around a level's center.
static void build_spacers(float fVertexExtent, float fullExtent, TViewMeshes& meshes,
                          rstl::vector< CVector2f >& positions, int vertexExtent, bool vertical) {
  meshes.clear();
  meshes.reserve(skMeshLevels);
  int size = vertexExtent;
  for (int i = 0; i < skMeshLevels; ++i) {
    meshes.push_back(
        BuildLattices(vertical ? 4 : size, vertical ? size : 3, false, true, false, true));
    size = (size + 1) >> 1;
  }

  positions.clear();
  positions.reserve(4);
  positions.push_back(vertical ? CVector2f(-1.0f, 1.0f) : CVector2f(2.0f, -1.0f));
  positions.push_back(vertical ? CVector2f(-1.0f, -fVertexExtent)
                               : CVector2f(-fVertexExtent, -1.0f));
  positions.push_back(vertical ? CVector2f(-1.0f, fVertexExtent)
                               : CVector2f(fVertexExtent + 1.0f, -1.0f));
  positions.push_back(vertical ? CVector2f(-1.0f, -fullExtent) : CVector2f(-fullExtent, -1.0f));
}

void CTerrainMesh::RebuildTerrainMeshes(ETerrainLODMeshExtent extent) {
  if (mMesh.mExtent != NTerrainFormat::kTLME_Invalid && mMesh.mExtent == extent) {
    return;
  }
  mMesh = SLODMeshMetaData(extent);
  mVertexExtent = mMesh.mLevelVertexExtents[0];
  const float n = float(mVertexExtent);
  mFullExtent = n * 2.0f - 1.0f;

  mMajorPositions.clear();
  mMajorPositions.reserve(4);
  mMajorPositions.push_back(CVector2f(-n, -n));
  mMajorPositions.push_back(CVector2f(2.0f, -n));
  mMajorPositions.push_back(CVector2f(-n, 1.0f));
  mMajorPositions.push_back(CVector2f(2.0f, 1.0f));

  mMajorMeshes.clear();
  mMajorMeshes.reserve(skMeshLevels);
  int size = mVertexExtent;
  for (int i = 0; i < skMeshLevels; ++i) {
    mMajorMeshes.push_back(BuildLattices(size, size, true, true, true, true));
    size = (size + 1) >> 1;
  }

  const float outer = -mFullExtent;
  mOuterPositions.clear();
  mOuterPositions.reserve(12);
  mOuterPositions.push_back(CVector2f(outer, outer));
  mOuterPositions.push_back(CVector2f(-n, outer));
  mOuterPositions.push_back(CVector2f(2.0f, outer));
  mOuterPositions.push_back(CVector2f(n + 1.0f, outer));
  mOuterPositions.push_back(CVector2f(outer, -n));
  mOuterPositions.push_back(CVector2f(n + 1.0f, -n));
  mOuterPositions.push_back(CVector2f(outer, 1.0f));
  mOuterPositions.push_back(CVector2f(n + 1.0f, 1.0f));
  mOuterPositions.push_back(CVector2f(outer, n));
  mOuterPositions.push_back(CVector2f(-n, n));
  mOuterPositions.push_back(CVector2f(2.0f, n));
  mOuterPositions.push_back(CVector2f(n + 1.0f, n));

  build_spacers(n, mFullExtent, mVerticalSpacerMeshes, mVerticalSpacerPositions, mVertexExtent,
                true);
  build_spacers(n, mFullExtent, mHorizontalSpacerMeshes, mHorizontalSpacerPositions, mVertexExtent,
                false);

  mCenterMesh = NTerrainUtils::create_center_spacer(4, 3);
  const int fill = mVertexExtent * 4;
  mFillEastMesh = NTerrainUtils::create_fill_view_east(fill, fill - 4);
  mFillWestMesh = NTerrainUtils::create_fill_view_west(fill, fill - 4);
  mFillNorthMesh = NTerrainUtils::create_fill_view_north(mVertexExtent * 2, int(mFullExtent));
  mFillSouthMesh = NTerrainUtils::create_fill_view_south(mVertexExtent * 2, int(mFullExtent));
}

void CTerrainMesh::RebuildBlendRange(ETerrainLODMeshExtent extent) {
  if (mBlendMesh.mExtent != NTerrainFormat::kTLME_Invalid && mBlendMesh.mExtent == extent) {
    return;
  }
  mBlendMesh = SLODMeshMetaData(extent);
  mSplatBlendDistance = mBlendMesh.GetLODExtentDistance(mElemDistance);
}

CTerrainMesh::~CTerrainMesh() {}

ETerrainLODMeshExtent CTerrainMesh::GetMeshExtent() const { return mMesh.mExtent; }

ETerrainLODMeshExtent CTerrainMesh::GetBlendExtent() const { return mBlendMesh.mExtent; }

static inline CAABox2f GetMovedBox(const CAABox2f& box, const CVector2f& offset) {
  return CAABox2f(CVector2f(box.GetMinPoint().GetX() + offset.GetX(),
                            box.GetMinPoint().GetY() + offset.GetY()),
                  CVector2f(offset.GetX() + box.GetMaxPoint().GetX(),
                            offset.GetY() + box.GetMaxPoint().GetY()));
}

inline uint CTerrainMesh::UploadInstances(EShaderGroup group) {
  const int count = mGroups[group].mInstances.size();
  if (count <= 0) {
    return 0;
  }
  const uint size = uint(mGroups[group].mData.mStride * count);
  const rstl::auto_ptr< uchar > data(NEW uchar[size]);
  CBasics::FastZeroMemory(data.get(), size);
  CBasics::FastMemCopy(data.get(), mGroups[group].mInstances.data(), size);
  SVertexDataBuffer buffer(0, EBufferType(1), data, size);
  mGroups[group].mData.mBuffer->ReplaceBuffer(buffer);
  return uint(count);
}

int CTerrainMesh::GenerateInstances(int level, const CClipMapAlignment& alignment,
                                    const CFrustumPlanes& frustum, TRenderFlags flags,
                                    const CTransform4f& xf) {
  if (level < 0 || level >= mLevelCount) {
    return 0;
  }
  mRenderFlags = flags;
  mCenter = alignment.GetPosition();

  const CAABox2f blendBox(-mSplatBlendDistance, -mSplatBlendDistance, mSplatBlendDistance,
                          mSplatBlendDistance);
  const float start = GetSplatBlendStart();
  const CAABox2f nearBox(-start, -start, start, start);
  mNearBounds = GetMovedBox(nearBox, mCenter);
  mBlendBounds = GetMovedBox(blendBox, mCenter);

  mGroups[kSG_Near].mInstances.clear();
  mGroups[kSG_Blend].mInstances.clear();
  mGroups[kSG_Far].mInstances.clear();

  const CFrustumPlanes localFrustum =
      CFrustumPlanes::BuildTransformedUsing8Corners(xf.GetInverse(), frustum);
  EView view = kV_North;
  if (localFrustum.HasPlanes()) {
    const CVector3f& forward = localFrustum.GetPlanes()[CFrustumPlanes::kP_Far].GetNormal();
    if (__builtin_fabsf(forward.GetX()) > __builtin_fabsf(forward.GetY())) {
      view = forward.GetX() > 0.0f ? kV_East : kV_West;
    } else {
      view = forward.GetY() > 0.0f ? kV_North : kV_South;
    }
  }
  mView = view;

  GenerateMajorInstances(level, alignment, localFrustum);
  GenerateHorizontalSpacerInstances(level, alignment, localFrustum);
  GenerateVerticalSpacerInstances(level, alignment, localFrustum);
  GenerateCenterInstance(level, alignment, localFrustum);
  GenerateFillInstancesEast(level, alignment, localFrustum);
  GenerateFillInstancesWest(level, alignment, localFrustum);
  GenerateFillInstancesNorth(level, alignment, localFrustum);
  GenerateFillInstancesSouth(level, alignment, localFrustum);

  uint count = UploadInstances(kSG_Near);
  count += UploadInstances(kSG_Blend);
  count += UploadInstances(kSG_Far);
  return int(count);
}

float CTerrainMesh::GetSplatBlendStart() const { return mSplatBlendDistance - mSplatBlendRange; }

void CTerrainMesh::GenerateMajorInstances(int level, const CClipMapAlignment& alignment,
                                          const CFrustumPlanes& frustum) {
  SShaderGroupLatticeCount counts(kLT_Major);
  {
    const CVector2f& center = alignment.GetCurrentPosition(level);
    const float distance = GetLevelElemDistance(level);
    const float extent = distance * float(mVertexExtent - 1);
    const rstl::vector< int >& order = mMajorOrders[mView];
    for (int i = 0; i < 4; ++i) {
      const CVector2f offset = mMajorPositions[order[i]] * distance;
      const CVector2f position(offset.GetX() + center.GetX(), offset.GetY() + center.GetY());
      CullOuterInstances(level, 0, mSubdivisions, extent, position, frustum, counts);
    }
  }
  for (; level < mLevelCount; ++level) {
    const CVector2f& center = alignment.GetCurrentPosition(level);
    const float distance = GetLevelElemDistance(level);
    const float extent = distance * float(mVertexExtent - 1);
    const rstl::vector< int >& order = mOuterOrders[mView];
    for (int i = 0; i < 12; ++i) {
      const CVector2f offset = mOuterPositions[order[i]] * distance;
      const CVector2f position(offset.GetX() + center.GetX(), offset.GetY() + center.GetY());
      CullOuterInstances(level, 0, mSubdivisions, extent, position, frustum, counts);
    }
  }
  UpdateInstanceData(counts);
}

void CTerrainMesh::GenerateHorizontalSpacerInstances(int level, const CClipMapAlignment& alignment,
                                                     const CFrustumPlanes&) {
  SShaderGroupLatticeCount counts(kLT_HorizontalSpacer);
  const int parts = 1 << mSubdivisions;
  const float width = float(mVertexExtent >> mSubdivisions);
  const rstl::vector< CVector2f >& positions = mHorizontalSpacerPositions;
  {
    const CVector2f& center = alignment.GetCurrentPosition(level);
    const float distance = GetLevelElemDistance(level);
    float offset = 0.0f;
    for (int i = 0; i < parts; ++i) {
      for (int j = 0; j < 2; ++j) {
        AddLatticeInstance(level, center.GetX() + distance * (offset + positions[j].GetX()),
                           center.GetY() + distance * positions[j].GetY(), distance * width,
                           distance * 3.0f, counts.mType, counts);
      }
      offset += width;
    }
  }
  for (; level < mLevelCount; ++level) {
    const CVector2f& center = alignment.GetCurrentPosition(level);
    const float distance = GetLevelElemDistance(level);
    float offset = 0.0f;
    for (int i = 0; i < parts; ++i) {
      for (int j = 2; j < 4; ++j) {
        AddLatticeInstance(level, center.GetX() + distance * (offset + positions[j].GetX()),
                           center.GetY() + distance * positions[j].GetY(), distance * width,
                           distance * 3.0f, counts.mType, counts);
      }
      offset += width;
    }
  }
  UpdateInstanceData(counts);
}

void CTerrainMesh::GenerateVerticalSpacerInstances(int level, const CClipMapAlignment& alignment,
                                                   const CFrustumPlanes&) {
  SShaderGroupLatticeCount counts(kLT_VerticalSpacer);
  const int parts = 1 << mSubdivisions;
  const float height = float(mVertexExtent >> mSubdivisions);
  const rstl::vector< CVector2f >& positions = mVerticalSpacerPositions;
  // The first level's, also for the others.
  const float width = GetLevelElemDistance(level) * 4.0f;
  {
    const CVector2f& center = alignment.GetCurrentPosition(level);
    const float distance = GetLevelElemDistance(level);
    float offset = 0.0f;
    for (int i = 0; i < parts; ++i) {
      for (int j = 0; j < 2; ++j) {
        AddLatticeInstance(level, center.GetX() + distance * positions[j].GetX(),
                           center.GetY() + distance * (offset + positions[j].GetY()), width,
                           distance * height, counts.mType, counts);
      }
      offset += height;
    }
  }
  for (; level < mLevelCount; ++level) {
    const CVector2f& center = alignment.GetCurrentPosition(level);
    const float distance = GetLevelElemDistance(level);
    float offset = 0.0f;
    for (int i = 0; i < parts; ++i) {
      for (int j = 2; j < 4; ++j) {
        AddLatticeInstance(level, center.GetX() + distance * positions[j].GetX(),
                           center.GetY() + distance * (offset + positions[j].GetY()), width,
                           distance * height, counts.mType, counts);
      }
      offset += height;
    }
  }
  UpdateInstanceData(counts);
}

void CTerrainMesh::GenerateCenterInstance(int level, const CClipMapAlignment& alignment,
                                          const CFrustumPlanes&) {
  SShaderGroupLatticeCount counts(kLT_Center);
  const CVector2f& center = alignment.GetCurrentPosition(level);
  const float distance = GetLevelElemDistance(level);
  AddLatticeInstance(level, center.GetX() - distance, center.GetY() - distance, distance, distance,
                     counts.mType, counts);
  UpdateInstanceData(counts);
}

void CTerrainMesh::GenerateFillInstancesEast(int level, const CClipMapAlignment& alignment,
                                             const CFrustumPlanes&) {
  SShaderGroupLatticeCount counts(kLT_FillEast);
  for (; level < mLevelCount - 1; ++level) {
    if (alignment.GetFillRight(level)) {
      const float distance = GetLevelElemDistance(level);
      const CVector2f& center = alignment.GetCenterPosition(level);
      AddLatticeInstance(level,
                         center.GetX() + distance * (float(mVertexExtent) * 2.0f - 1.0f),
                         center.GetY(), 0.0f, 0.0f, counts.mType, counts);
    }
  }
  UpdateInstanceData(counts);
}

void CTerrainMesh::GenerateFillInstancesWest(int level, const CClipMapAlignment& alignment,
                                             const CFrustumPlanes&) {
  SShaderGroupLatticeCount counts(kLT_FillWest);
  for (; level < mLevelCount - 1; ++level) {
    if (!alignment.GetFillRight(level)) {
      const float distance = GetLevelElemDistance(level);
      const CVector2f& center = alignment.GetCenterPosition(level);
      AddLatticeInstance(level,
                         center.GetX() + distance * (float(mVertexExtent) * 2.0f + 1.0f),
                         center.GetY(), 0.0f, 0.0f, counts.mType, counts);
    }
  }
  UpdateInstanceData(counts);
}

void CTerrainMesh::GenerateFillInstancesNorth(int level, const CClipMapAlignment& alignment,
                                              const CFrustumPlanes&) {
  SShaderGroupLatticeCount counts(kLT_FillNorth);
  for (; level < mLevelCount - 1; ++level) {
    if (alignment.GetFillTop(level)) {
      const CVector2f& center = alignment.GetCurrentPosition(level);
      AddLatticeInstance(level, center.GetX(), center.GetY(), 0.0f, 0.0f, counts.mType, counts);
    }
  }
  UpdateInstanceData(counts);
}

void CTerrainMesh::GenerateFillInstancesSouth(int level, const CClipMapAlignment& alignment,
                                              const CFrustumPlanes&) {
  SShaderGroupLatticeCount counts(kLT_FillSouth);
  for (; level < mLevelCount - 1; ++level) {
    if (!alignment.GetFillTop(level)) {
      const CVector2f& center = alignment.GetCurrentPosition(level);
      AddLatticeInstance(level, center.GetX(), center.GetY(), 0.0f, 0.0f, counts.mType, counts);
    }
  }
  UpdateInstanceData(counts);
}

inline void
CTerrainMesh::RenderGroup(CGraphicsDeviceContext& context,
                          const CSceneRenderContext& renderContext, EShaderGroup group,
                          const rstl::reserved_vector< CMaterialInstance, 3 >& materials,
                          bool withFills) const {
  const SShaderInstanceGroup& instances = mGroups[group];
  if (instances.mInstances.empty()) {
    return;
  }
  const CGraphicsVertexBufferToken& buffer = *instances.mData.mBuffer;
  const CMaterialInstance& material = materials[group];
  if (!material.IsReady()) {
    return;
  }
  const rstl::vector< SModelInstancingInfo >& infos = instances.mData.mInfos;
  RenderInternal(context, renderContext, mMajorMeshes[mSubdivisions][mView], infos[kLT_Major],
                 material, buffer);
  RenderInternal(context, renderContext, mHorizontalSpacerMeshes[mSubdivisions][mView],
                 infos[kLT_HorizontalSpacer], material, buffer);
  RenderInternal(context, renderContext, mVerticalSpacerMeshes[mSubdivisions][mView],
                 infos[kLT_VerticalSpacer], material, buffer);
  RenderInternal(context, renderContext, mCenterMesh, infos[kLT_Center], material, buffer);
  if (withFills) {
    RenderInternal(context, renderContext, mFillEastMesh, infos[kLT_FillEast], material, buffer);
    RenderInternal(context, renderContext, mFillWestMesh, infos[kLT_FillWest], material, buffer);
    RenderInternal(context, renderContext, mFillNorthMesh, infos[kLT_FillNorth], material, buffer);
    RenderInternal(context, renderContext, mFillSouthMesh, infos[kLT_FillSouth], material, buffer);
  }
}

static inline void BindTerrainState(CGraphicsDeviceContext& context, const CTransform4f& xf) {
  context.TransformCache().BindModelToWorld(xf);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(EDepthMode(0)));
  state.SetCullMode(kCM_Back);
  context.BindState(state);
}

void CTerrainMesh::Render(CGraphicsDeviceContext& context,
                          const CSceneRenderContext& renderContext,
                          const rstl::reserved_vector< CMaterialInstance, 3 >& materials,
                          const CTransform4f& xf) const {
  BindTerrainState(context, xf);
  RenderGroup(context, renderContext, kSG_Near, materials, true);
  RenderGroup(context, renderContext, kSG_Blend, materials, true);
  RenderGroup(context, renderContext, kSG_Far, materials, true);
}

void CTerrainMesh::RenderInternal(CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext,
                                  const TMeshBuffers& mesh, const SModelInstancingInfo& instances,
                                  const CMaterialInstance& material,
                                  const CGraphicsVertexBufferToken& instanceBuffer) const {
  if (instances.mCount == 0) {
    return;
  }
  SMaterialDrawInfo info(renderContext.GetTechnique(), renderContext.GetPass(),
                         static_cast< const CGraphicsVertexBufferToken* >(nullptr), 1, 0);
  const CMaterial* applied = CMaterialExec::ApplyMaterial(context, material, info);
  if (applied != nullptr &&
      context.BindVertexBuffer(*mesh.first, instanceBuffer, uint(instances.mFirst)) &&
      context.BindIndexBuffer(*mesh.second)) {
    context.DrawInstancedIndexedPrimitives(kPrim_Triangles, 0, mesh.second->GetIndexCount(),
                                           uint(instances.mCount));
    applied->DetachMaterial(context, info);
  }
}

void CTerrainMesh::RenderDecalCustom(CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const rstl::reserved_vector< CMaterialInstance, 3 >& materials,
                                     const CTransform4f& xf) const {
  BindTerrainState(context, xf);
  RenderGroup(context, renderContext, kSG_Near, materials, false);
}

void CTerrainMesh::SetSplatBlendRange(float range) { mSplatBlendRange = range; }

float CTerrainMesh::GetSplatBlendRange() const { return mSplatBlendRange; }

void CTerrainMesh::AddLatticeInstance(int level, float x, float y, float width, float height,
                                      ELatticeType type, SShaderGroupLatticeCount& counts) {
  switch (type) {
  case kLT_Major:
    if (!mRenderFlags.Has(NTerrainUtils::kRF_Major)) {
      return;
    }
    break;
  case kLT_HorizontalSpacer:
  case kLT_VerticalSpacer:
    if (!mRenderFlags.Has(NTerrainUtils::kRF_Spacers)) {
      return;
    }
    break;
  case kLT_Center:
    if (!mRenderFlags.Has(NTerrainUtils::kRF_Center)) {
      return;
    }
    break;
  case kLT_FillEast:
    if (!mRenderFlags.Has(NTerrainUtils::kRF_FillEast)) {
      return;
    }
    break;
  case kLT_FillWest:
    if (!mRenderFlags.Has(NTerrainUtils::kRF_FillWest)) {
      return;
    }
    break;
  case kLT_FillNorth:
    if (!mRenderFlags.Has(NTerrainUtils::kRF_FillNorth)) {
      return;
    }
    break;
  case kLT_FillSouth:
    if (!mRenderFlags.Has(NTerrainUtils::kRF_FillSouth)) {
      return;
    }
    break;
  default:
    break;
  }

  const CVector4f instance(x, y, 0.0f, float(level));
  if (int(type) <= kLT_Center && level < 1 &&
      mRenderFlags.Has(NTerrainUtils::kRF_SplitByBlendRange)) {
    const CAABox2f bounds(x - mElemDistance, y, x + width + mElemDistance, y + height);
    if (bounds.Intersects(mBlendBounds)) {
      const EShaderGroup group = bounds.Inside(mNearBounds) ? kSG_Near : kSG_Blend;
      mGroups[group].mInstances.push_back(instance);
      ++counts.mCounts[group];
      return;
    }
  }

  auto& instances = mGroups[kSG_Far].mInstances;
  const ulong needed = ulong(long(instances.size())) + 1;
  if (ulong(long(instances.capacity())) < needed) {
    ulong capacity = ulong(long(instances.capacity() == 0 ? 1 : instances.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    instances.reserve(capacity);
  }
  mGroups[kSG_Far].mInstances.push_back(instance);
  ++counts.mCounts[kSG_Far];
}

int CTerrainMesh::AddOuterInstances(int level, int subdivision, int maxSubdivision, float extent,
                                    const CVector2f& position, SShaderGroupLatticeCount& counts) {
  const int parts = 1 << (maxSubdivision - subdivision);
  const float x = position.GetX();
  const float y = position.GetY();
  const float size = extent / float(parts);
  int count = 0;
  switch (mView) {
  case kV_North:
    for (int i = 0; i < parts; ++i) {
      for (int j = 0; j < parts; ++j) {
        AddLatticeInstance(level, size * float(j) + x, size * float(i) + y, size, size, kLT_Major,
                           counts);
        ++count;
      }
    }
    break;
  case kV_East:
    for (int i = 0; i < parts; ++i) {
      for (int j = 0; j < parts; ++j) {
        AddLatticeInstance(level, size * float(i) + x, size * float(j) + y, size, size, kLT_Major,
                           counts);
        ++count;
      }
    }
    break;
  case kV_South:
    for (int i = parts - 1; i >= 0; --i) {
      for (int j = 0; j < parts; ++j) {
        AddLatticeInstance(level, size * float(j) + x, size * float(i) + y, size, size, kLT_Major,
                           counts);
        ++count;
      }
    }
    break;
  case kV_West:
    for (int i = parts - 1; i >= 0; --i) {
      for (int j = 0; j < parts; ++j) {
        AddLatticeInstance(level, size * float(i) + x, size * float(j) + y, size, size, kLT_Major,
                           counts);
        ++count;
      }
    }
    break;
  default:
    break;
  }
  return count;
}

int CTerrainMesh::CullOuterInstances(int level, int subdivision, int maxSubdivision, float extent,
                                     const CVector2f& position, const CFrustumPlanes& frustum,
                                     SShaderGroupLatticeCount& counts) {
  const CAABox box(CVector3f(position.GetX(), position.GetY(), mElevationMid - mElevationRange),
                   CVector3f(position.GetX() + extent, position.GetY() + extent,
                             mElevationMid + mElevationRange));
  const CFrustumPlanes::EBoxCheck check = frustum.BoxFrustumPlanesCheck(box);
  if (maxSubdivision == subdivision && check != CFrustumPlanes::kBC_Outside) {
    return AddOuterInstances(level, maxSubdivision, maxSubdivision, extent, position, counts);
  }
  if (check == CFrustumPlanes::kBC_Crossing) {
    const float half = extent * 0.5f;
    const rstl::vector< int >& order = mQuarterOrders[mView];
    int count = 0;
    for (int i = 0; i < 4; ++i) {
      const CVector2f offset = mQuarterPositions[order[i]] * half;
      const CVector2f quarter(offset.GetX() + position.GetX(), offset.GetY() + position.GetY());
      count += CullOuterInstances(level, subdivision + 1, maxSubdivision, half, quarter, frustum,
                                  counts);
    }
    return count;
  }
  if (check == CFrustumPlanes::kBC_Inside) {
    return AddOuterInstances(level, subdivision, maxSubdivision, extent, position, counts);
  }
  return 0;
}

void CTerrainMesh::UpdateInstanceData(const SShaderGroupLatticeCount& counts) {
  for (int i = 0; i < kSG_Max; ++i) {
    rstl::vector< SModelInstancingInfo >& infos = mGroups[i].mData.mInfos;
    SModelInstancingInfo& info = infos[counts.mType];
    if (counts.mType == kLT_Major) {
      info.mFirst = 0;
    }
    info.mCount = counts.mCounts[i];
    if (counts.mType < kLT_Max - 1) {
      infos[counts.mType + 1].mFirst = info.mFirst + info.mCount;
    }
  }
}

template void rstl::vector< CTerrainMesh::SShaderInstanceGroup >::resize(ulong count);
template void rstl::vector< CTerrainMesh::SShaderInstanceGroup >::reserve(ulong capacity);
