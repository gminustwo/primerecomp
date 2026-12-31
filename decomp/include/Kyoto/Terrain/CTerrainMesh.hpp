#pragma once

#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "Kyoto/Terrain/NTerrainUtils.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CClipMapAlignment;
class CFrustumPlanes;
class CGraphicsDeviceContext;
class CMaterialInstance;
class CSceneRenderContext;
class CTransform4f;

// The meshes of terrain's levels and where they are drawn. A level is twice as coarse as the one
// inside it; seams go between them. The same few meshes make up all levels.
class CTerrainMesh {
public:
  typedef rstl::enum_bit_field< NTerrainUtils::ERenderFlag, ushort, NTerrainUtils::kRF_Max >
      TRenderFlags;

  // The names of the values are guesses.
  enum ELatticeType {
    kLT_Major,
    kLT_HorizontalSpacer,
    kLT_VerticalSpacer,
    kLT_Center,
    kLT_FillEast,
    kLT_FillWest,
    kLT_FillNorth,
    kLT_FillSouth,
    kLT_Max
  };

  // Which of a group's instances have one type of mesh.
  struct SModelInstancingInfo {
    SModelInstancingInfo();

    int mFirst;
    int mCount;
  };
  struct SModelInstancingData {
    SModelInstancingData();

    rstl::vector< SModelInstancingInfo > mInfos; // for each type
    rstl::ncrc_ptr< CGraphicsVertexBufferToken > mBuffer;
    int mStride;
  };
  struct SShaderInstanceGroup {
    SShaderInstanceGroup();

    SModelInstancingData mData;
    rstl::vector< CVector4f, rstl::tracked_allocator< IAllocator::ECategory(33), IAllocator::EHint(0), 8 > >
        mInstances; // X, Y, 0, level
  };
  // How many instances of one type were added to each group.
  struct SShaderGroupLatticeCount {
    inline SShaderGroupLatticeCount(ELatticeType type) : mType(type), mCounts(3, 0) {}

    ELatticeType mType;
    rstl::reserved_vector< int, 3 > mCounts;
  };

  CTerrainMesh(int levelCount, float elemDistance, float elevationMid, float elevationRange);
  ~CTerrainMesh();

  void RebuildTerrainMeshes(NTerrainFormat::ETerrainLODMeshExtent extent);
  void RebuildBlendRange(NTerrainFormat::ETerrainLODMeshExtent extent);

  // How many there are for the level and those around it.
  int GenerateInstances(int level, const CClipMapAlignment& alignment,
                        const CFrustumPlanes& frustum, TRenderFlags flags,
                        const CTransform4f& xf);

  void Render(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
              const rstl::reserved_vector< CMaterialInstance, 3 >& materials,
              const CTransform4f& xf) const;
  void RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const rstl::reserved_vector< CMaterialInstance, 3 >& materials,
                         const CTransform4f& xf) const;

  NTerrainFormat::ETerrainLODMeshExtent GetMeshExtent() const;
  NTerrainFormat::ETerrainLODMeshExtent GetBlendExtent() const;
  float GetSplatBlendStart() const;
  void SetSplatBlendRange(float range);
  float GetSplatBlendRange() const;

private:
  // Which way the camera looks, so that near triangles come first. The names are guesses.
  enum EView { kV_North, kV_East, kV_South, kV_West, kV_Max };
  // Which material a part of the terrain has.
  enum EShaderGroup { kSG_Near, kSG_Blend, kSG_Far, kSG_Max };

  typedef NTerrainUtils::TMeshBuffers TMeshBuffers;
  typedef rstl::vector< rstl::reserved_vector< TMeshBuffers, 4 >,
                        rstl::tracked_allocator< IAllocator::ECategory(33), IAllocator::EHint(0),
                                                 8 > >
      TViewMeshes;
  typedef rstl::reserved_vector< rstl::vector< int >, 4 > TViewOrders;

  void GenerateMajorInstances(int level, const CClipMapAlignment& alignment,
                              const CFrustumPlanes& frustum);
  void GenerateHorizontalSpacerInstances(int level, const CClipMapAlignment& alignment,
                                         const CFrustumPlanes& frustum);
  void GenerateVerticalSpacerInstances(int level, const CClipMapAlignment& alignment,
                                       const CFrustumPlanes& frustum);
  void GenerateCenterInstance(int level, const CClipMapAlignment& alignment,
                              const CFrustumPlanes& frustum);
  void GenerateFillInstancesEast(int level, const CClipMapAlignment& alignment,
                                 const CFrustumPlanes& frustum);
  void GenerateFillInstancesWest(int level, const CClipMapAlignment& alignment,
                                 const CFrustumPlanes& frustum);
  void GenerateFillInstancesNorth(int level, const CClipMapAlignment& alignment,
                                  const CFrustumPlanes& frustum);
  void GenerateFillInstancesSouth(int level, const CClipMapAlignment& alignment,
                                  const CFrustumPlanes& frustum);

  void AddLatticeInstance(int level, float x, float y, float width, float height,
                          ELatticeType type, SShaderGroupLatticeCount& counts);
  int AddOuterInstances(int level, int subdivision, int maxSubdivision, float extent,
                        const CVector2f& position, SShaderGroupLatticeCount& counts);
  // Divides a square until its parts are inside the frustum or as small as they get.
  int CullOuterInstances(int level, int subdivision, int maxSubdivision, float extent,
                         const CVector2f& position, const CFrustumPlanes& frustum,
                         SShaderGroupLatticeCount& counts);
  void UpdateInstanceData(const SShaderGroupLatticeCount& counts);

  inline float GetLevelElemDistance(int level) const { return mElemDistance * float(1 << level); }
  [[gnu::always_inline]] inline uint UploadInstances(EShaderGroup group);

  void RenderInternal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      const TMeshBuffers& mesh, const SModelInstancingInfo& instances,
                      const CMaterialInstance& material,
                      const CGraphicsVertexBufferToken& instanceBuffer) const;
  [[gnu::always_inline]] inline void
  RenderGroup(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
              EShaderGroup group, const rstl::reserved_vector< CMaterialInstance, 3 >& materials,
              bool withFills) const;

  TRenderFlags mRenderFlags;
  int mLevelCount;
  int mVertexExtent;
  int mSubdivisions; // how many times a major square can be divided
  float mElemDistance;
  float mElevationMid;
  float mElevationRange;
  float mFullExtent; // of two major squares next to each other
  // For each subdivision and view.
  TViewMeshes mMajorMeshes;
  // Positions are in elements; the orders are from near to far.
  rstl::vector< CVector2f > mMajorPositions; // around the center of the innermost level
  TViewOrders mMajorOrders;
  rstl::vector< CVector2f > mOuterPositions; // the ring that the other levels are
  TViewOrders mOuterOrders;
  rstl::vector< CVector2f > mQuarterPositions; // of a square
  TViewOrders mQuarterOrders;
  TViewMeshes mHorizontalSpacerMeshes;
  rstl::vector< CVector2f > mHorizontalSpacerPositions;
  TViewMeshes mVerticalSpacerMeshes;
  rstl::vector< CVector2f > mVerticalSpacerPositions;
  TMeshBuffers mCenterMesh;
  TMeshBuffers mFillEastMesh;
  TMeshBuffers mFillWestMesh;
  TMeshBuffers mFillNorthMesh;
  TMeshBuffers mFillSouthMesh;
  rstl::vector< SShaderInstanceGroup > mGroups;
  int mMaxInstances;
  EView mView;
  CVector2f mCenter;
  NTerrainFormat::SLODMeshMetaData mMesh;
  NTerrainFormat::SLODMeshMetaData mBlendMesh;
  float mSplatBlendDistance;
  float mSplatBlendRange;
  CAABox2f mNearBounds; // where the ground's detailed textures are drawn alone
  CAABox2f mBlendBounds;
};
CHECK_SIZEOF(CTerrainMesh, 0x290);
