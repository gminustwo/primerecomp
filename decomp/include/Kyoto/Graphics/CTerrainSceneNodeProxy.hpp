#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Materials/STerrainMaterialCreateData.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Terrain/CClipMapAlignment.hpp"
#include "Kyoto/Terrain/CTerrainChannelBuffer.hpp"
#include "Kyoto/Terrain/NTerrainClutter.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "Kyoto/Terrain/NTerrainUtils.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CChannelBufferClutter;

class CTerrainSceneNodeCreateData {
public:
  CTerrainSceneNodeCreateData(const CRenderSceneNodeCreateData& base, const STerrainMaterialCreateData& material,
                              const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter);

  CRenderSceneNodeCreateData mBase;
  STerrainMaterialCreateData mMaterial;
  rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData > mClutter;
};
CHECK_SIZEOF(CTerrainSceneNodeCreateData, 0xe0);

// The names of the fields are guesses.
class CTerrainSceneNodeData : public CRenderSceneNodeData {
public:
  CTerrainSceneNodeData();
  ~CTerrainSceneNodeData() override;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  int mActiveLOD;
  CFrustumPlanes mFrustum;
  rstl::rc_ptr< TTerrainChannelBuffers > mChannelBuffers;
  rstl::rc_ptr< CClipMapAlignment > mClipMap;
  rstl::vector< NTerrainUtils::SLODRenderUpdate > mLODUpdates;
  CTransform4f mTerrainTransform;
  rstl::single_ptr< uchar > mClutterInstances;
  rstl::vector< NTerrainClutter::SModelInstanceCounts > mClutterCounts; // for each model
  int mClutterInstanceCount;
};
CHECK_SIZEOF(CTerrainSceneNodeData, 0x190);

// The terrain. The names of the fields are guesses.
class CTerrainSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CTerrainSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                       const CTerrainSceneNodeCreateData& createData, const CTransform4f& xf,
                                       bool active);
  CTerrainSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                         const rstl::ncrc_ptr< CTerrainSceneNodeData >& data, const CTransform4f& xf,
                         const STerrainMaterialCreateData& material, bool active);
  ~CTerrainSceneNodeProxy() override;
  void PushTransferData() override;

  void SetActiveLOD(int level);
  void SetChannelBuffers(const rstl::rc_ptr< TTerrainChannelBuffers >& buffers);
  void SetClipMap(const rstl::rc_ptr< CClipMapAlignment >& clipMap);
  // The channels whose data has changed, one bit each, and where the level's data begins.
  void SetLODUpdateData(int level, uint channels, const CVector4f& uvOffset);
  void SetCameraFrustum(const CFrustumPlanes& frustum);
  void SetTransform(const CTransform4f& xf);
  CTransform4f GetTransform() const;
  const CObjectId& GetResourceId() const;
  const CObjectId& GetRequesterId() const;
  NTerrainFormat::ETerrainLODMeshExtent GetMeshExtent() const;
  void SetClutterInstances(const CChannelBufferClutter& buffer);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  int mActiveLOD;
  CFrustumPlanes mFrustum;
  CTransform4f mTerrainTransform;
  rstl::rc_ptr< TTerrainChannelBuffers > mChannelBuffers;
  rstl::rc_ptr< CClipMapAlignment > mClipMap;
  rstl::vector< NTerrainUtils::SLODRenderUpdate > mLODUpdates;
  NTerrainFormat::ETerrainLODMeshExtent mMeshExtent;
  CObjectId mTerrain;
  CObjectId mRequester;
  rstl::single_ptr< uchar > mClutterInstances;
  rstl::vector< NTerrainClutter::SModelInstanceCounts > mClutterCounts; // for each model
  int mClutterInstanceCount;
  rstl::vector< int > mClutterOffsets;
};
CHECK_SIZEOF(CTerrainSceneNodeProxy, 0x220);
