#include "Kyoto/Graphics/CTerrainSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/CTerrainSceneNode.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "Kyoto/Terrain/CChannelBufferClutter.hpp"
#include "rstl/algorithm.hpp"

CTerrainSceneNodeCreateData::CTerrainSceneNodeCreateData(
    const CRenderSceneNodeCreateData& base, const STerrainMaterialCreateData& material,
    const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& clutter)
: mBase(base), mMaterial(material), mClutter(clutter) {}

CTerrainSceneNodeData::CTerrainSceneNodeData()
: mActiveLOD(0), mTerrainTransform(CTransform4f::skIdentity), mClutterInstanceCount(0) {}

CTerrainSceneNodeData::~CTerrainSceneNodeData() {}

CTerrainSceneNodeProxy* CTerrainSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                      const CTerrainSceneNodeCreateData& createData,
                                                      const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CTerrainSceneNode, CTerrainSceneNodeCreateData, CTerrainSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CTerrainSceneNodeData > data(new CTerrainSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CTerrainSceneNodeProxy(scene, builder, data, xf, createData.mMaterial, active);
}

void CTerrainSceneNodeProxy::SetActiveLOD(int level) { mActiveLOD = level; }

void CTerrainSceneNodeProxy::SetChannelBuffers(const rstl::rc_ptr< TTerrainChannelBuffers >& buffers) {
  mChannelBuffers = buffers;
}

void CTerrainSceneNodeProxy::SetClipMap(const rstl::rc_ptr< CClipMapAlignment >& clipMap) { mClipMap = clipMap; }

void CTerrainSceneNodeProxy::SetLODUpdateData(int level, uint channels, const CVector4f& uvOffset) {
  if (mLODUpdates.size() == mLODUpdates.capacity()) {
    mLODUpdates.reserve(mLODUpdates.capacity() + 16);
  }
  mLODUpdates.push_back(NTerrainUtils::SLODRenderUpdate(level, channels, uvOffset));
}

void CTerrainSceneNodeProxy::SetCameraFrustum(const CFrustumPlanes& frustum) { mFrustum = frustum; }

void CTerrainSceneNodeProxy::SetTransform(const CTransform4f& xf) { mTerrainTransform = xf; }

CTransform4f CTerrainSceneNodeProxy::GetTransform() const { return mTerrainTransform; }

const CObjectId& CTerrainSceneNodeProxy::GetResourceId() const { return mTerrain; }

const CObjectId& CTerrainSceneNodeProxy::GetRequesterId() const { return mRequester; }

NTerrainFormat::ETerrainLODMeshExtent CTerrainSceneNodeProxy::GetMeshExtent() const { return mMeshExtent; }

CTerrainSceneNodeProxy::~CTerrainSceneNodeProxy() {}

CTerrainSceneNodeProxy::CTerrainSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                               const rstl::ncrc_ptr< CTerrainSceneNodeData >& data,
                                               const CTransform4f& xf, const STerrainMaterialCreateData& material,
                                               bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mActiveLOD(0)
, mTerrainTransform(material.mTransform)
, mMeshExtent(material.mMeshExtent)
, mTerrain(material.mTerrain)
, mRequester(material.mRequester)
, mClutterInstanceCount(0) {
  mLODUpdates.reserve(NTerrainUtils::get_max_clip_level_count() * 16);
}

void CTerrainSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    CTerrainSceneNodeData& data = static_cast< CTerrainSceneNodeData& >(*GetSharedData());
    data.mActiveLOD = mActiveLOD;
    data.mFrustum = mFrustum;
    data.mChannelBuffers = mChannelBuffers;
    data.mClipMap = mClipMap;
    data.mLODUpdates = mLODUpdates;
    data.mTerrainTransform = mTerrainTransform;
    data.mClutterInstanceCount = mClutterInstanceCount;
    rstl::swap(data.mClutterInstances, mClutterInstances);
    data.mClutterCounts.swap(mClutterCounts);
  }
  mLODUpdates.clear();
}

void CTerrainSceneNodeProxy::SetClutterInstances(const CChannelBufferClutter& buffer) {
  if (mClutterInstances.get() == nullptr) {
    const int maxInstances = buffer.GetMaxModelInstances();
    mClutterInstances.reset(static_cast< uchar* >(__malloc_for_cache_line_private(
        uint(NTerrainClutter::get_clutter_source_instance_size() * maxInstances))));
    mClutterOffsets.resize(buffer.GetModelCount());
  }
  mClutterCounts = buffer.GetModelInstanceCounts();
  mClutterOffsets.clear();
  mClutterInstanceCount = 0;
  for (const NTerrainClutter::SModelInstanceCounts& counts : mClutterCounts) {
    mClutterOffsets.push_back(counts.mOffset);
    mClutterInstanceCount += counts.mCount;
  }
  uchar* const instances = mClutterInstances.get();
  for (const rstl::ncrc_ptr< NTerrainClutter::CClutterInstanceTile >& tile : buffer.GetClutterInstanceTiles()) {
    if (tile->GetIsVisible()) {
      tile->AppendInstances(mClutterOffsets, instances, mClutterInstanceCount);
    }
  }
}
