#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsStorageBufferToken;
class CGraphicsVertexBufferToken;
class CMaterialInstanceData;
class CRenderModel;
class CSceneRenderContext;
class CTransform4f;
class IObjectStore;

// Draws what grows on a terrain: the graphics card puts the instances on the ground first. The names of the fields
// are guesses.
class CTerrainClutterRenderer {
public:
  struct SInstanceBufferData {
    SInstanceBufferData();

    bool ShouldRender() const;

    rstl::rc_ptr< CGraphicsVertexBufferToken > mBuffer;
    int mCount;
    rstl::vector< NTerrainClutter::SModelInstanceCounts > mModelCounts;
    uint mStride;
  };

  CTerrainClutterRenderer(IObjectStore& store, const CObjectId& requester,
                          const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& data, uint maxTileInstances,
                          float tileDistance);
  ~CTerrainClutterRenderer();

  // Takes the counts and leaves the old ones.
  void UpdateInstances(CGraphicsDeviceContext& context, const rstl::single_ptr< uchar >& instances,
                       rstl::vector< NTerrainClutter::SModelInstanceCounts >& counts, int count);
  int GetMaxInstances() const;
  float GetClutterFadeOutDistance() const;
  float GetClutterFadeOutRange() const;
  float GetClutterFadeOutSinkDistance() const;
  float GetClutterFadeOutScale() const;
  void PreRenderForContext(CGraphicsDeviceContext& context);
  void GenerateStreamOutInstances(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                  const rstl::ncrc_ptr< CMaterialInstanceData >& material, const CTransform4f& xf);
  void RenderClutterModels(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext);

private:
  void BuildInputInstanceBuffer();
  void BuildStreamOutInstanceBuffer(SInstanceBufferData& data);
  void UpdateModelReadiness();

  rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData > mData;
  rstl::vector< TLockedToken< CRenderModel >,
                rstl::tracked_allocator< IAllocator::ECategory(33), IAllocator::EHint(0), 8 > >
      mModels;
  rstl::single_ptr< const CRenderModel* > mModelPointers; // when they are ready
  bool mIsReady;
  int mModelCount;
  int mModelRefCount;
  int mSourceInstanceSize;
  int mRenderInstanceSize;
  float mDistanceMax;
  float mFadeRange;
  CAABox mBounds;
  rstl::vector< int > mModelOffsets;
  uint mMaxInstances;
  SInstanceBufferData mRenderInstances;
  SInstanceBufferData mSourceInstances;
  rstl::ncrc_ptr< CGraphicsStorageBufferToken > mStorageBuffer;
  rstl::single_ptr< CMaterialInstanceData > mStreamOutMaterial;
};
CHECK_SIZEOF(CTerrainClutterRenderer, 0xf0);
