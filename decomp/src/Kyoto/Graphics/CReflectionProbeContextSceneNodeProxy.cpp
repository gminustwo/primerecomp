#include "Kyoto/Graphics/CReflectionProbeContextSceneNodeProxy.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "rstl/optional_object.hpp"

typedef CTemplatedContextNodeBuilder< CReflectionProbeContextSceneNode, CReflectionProbeContextSceneNodeCreateData,
                                      CReflectionProbeContextSceneNodeData >
    CReflectionProbeContextSceneNodeBuilder;

CReflectionProbeContextSceneNodeCreateData::CReflectionProbeContextSceneNodeCreateData(
    const char* name, int storeId, const CObjectId& areaId, const CObjectId& probeId, const CVector3f& capturePosition,
    const CAABox& bounds, float padding, int priority, float intensityMin, float intensityMax)
: CContextSceneNodeCreateData(name)
, mStoreId(storeId)
, mAreaId(areaId)
, mProbeId(probeId)
, mCapturePosition(capturePosition)
, mBounds(bounds)
, mPadding(padding)
, mPriority(priority)
, mIntensityMin(intensityMin)
, mIntensityMax(intensityMax) {}

CReflectionProbeContextSceneNodeData::CReflectionProbeContextSceneNodeData(const SReflectionProbeTransferData& data)
: mTransfer(data) {}

CReflectionProbeContextSceneNodeProxy*
CReflectionProbeContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                             const CReflectionProbeContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CReflectionProbeContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CReflectionProbeContextSceneNodeData >(
          SReflectionProbeTransferData(createData.mCapturePosition));
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CReflectionProbeContextSceneNodeBuilder(createData, data));
  return new CReflectionProbeContextSceneNodeProxy(scene, builder, data, active, priority);
}

CReflectionProbeContextSceneNodeProxy::~CReflectionProbeContextSceneNodeProxy() {}

void CReflectionProbeContextSceneNodeProxy::SetCapturePosition(const CVector3f& position) {
  mTransfer.mCapturePosition = position;
}

void CReflectionProbeContextSceneNodeProxy::SetDebugMask(TReflectionProbeDebugMask mask) {
  mTransfer.mDebugMask = mask;
}

CReflectionProbeContextSceneNodeProxy::CReflectionProbeContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CReflectionProbeContextSceneNodeData >& data, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority)
, mTransfer(data->mTransfer.mCapturePosition) {}

void CReflectionProbeContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  static_cast< CReflectionProbeContextSceneNodeData& >(*mData).mTransfer = mTransfer;
}

static inline TCachedToken< NBakedLighting::CReflectionProbeData > get_probe_data(const CObjectTag& tag, int storeId) {
  const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(storeId).lock();
  return TCachedToken< NBakedLighting::CReflectionProbeData >(store->GetObj(tag));
}

CReflectionProbeContextSceneNode::CReflectionProbeContextSceneNode(
    CScene& scene, TNodeId id, const CReflectionProbeContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CReflectionProbeContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data)
, mProbe(rstl::optional_object< CMaterialTextureTokenData >(), createData.mCapturePosition, createData.mPriority,
         createData.mBounds, createData.mPadding, 1.0f, createData.mIntensityMin, createData.mIntensityMax,
         createData.mProbeId)
, mRegistered(false)
, mProbeData(get_probe_data(NBakedLighting::build_reflection_probe_tag(createData.mProbeId, createData.mAreaId),
                            createData.mStoreId))
, mStoreId(createData.mStoreId)
, mAreaId(createData.mAreaId)
, mIntensityMin(createData.mIntensityMin)
, mIntensityMax(createData.mIntensityMax) {
  UpdateTokenReadiness();
  if (mActive) {
    RegisterProbe(scene);
  }
}

static inline rstl::optional_object< CMaterialTextureTokenData > build_cube_map(int storeId, const CObjectId& textureId,
                                                                                const CObjectId& areaId) {
  const STextureUsageInfo usage;
  rstl::optional_object< CMaterialTextureTokenData > cubeMap;
  const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(storeId).lock();
  if (store.get() != nullptr && textureId != CObjectId::Invalid()) {
    const TCachedToken< CGraphicsTextureToken > texture(
        store->GetObj(NTextureFormat::build_texture_tag(textureId, areaId)));
    cubeMap.emplace(EMaterialDataId(0xb), texture, usage);
  }
  return cubeMap;
}

void CReflectionProbeContextSceneNode::UpdateTokenReadiness() {
  if (mProbeData.mReady && mProbeData.mToken.GetLast() != nullptr) {
    return;
  }
  if (!mProbeData.mToken.TryToCache()) {
    return;
  }
  const NBakedLighting::CReflectionProbeData& probe = *mProbeData.mToken.GetLast();
  rstl::optional_object< CMaterialTextureTokenData > cubeMap = build_cube_map(mStoreId, probe.GetTextureId(), mAreaId);
  if (cubeMap.valid()) {
    const float intensity = probe.GetIntensity();
    mProbe.SetProbeIntensity(intensity);
    mProbe.SetProbeIntensityMin(intensity * mIntensityMin);
    mProbe.SetProbeIntensityMax(intensity * mIntensityMax);
    mProbe.SetProbeCubeMapMtrlData(static_cast< CMaterialTextureTokenData&& >(*cubeMap));
  }
  mProbeData.mReady = true;
}

void CReflectionProbeContextSceneNode::RegisterProbe(CScene& scene) {
  if (!mRegistered) {
    mHandle = scene.ReflectionProbeManager().RegisterReflectionProbe(mProbe);
    mRegistered = true;
  }
}

CReflectionProbeContextSceneNode::~CReflectionProbeContextSceneNode() {}

void CReflectionProbeContextSceneNode::RemovedFromScene(CScene& scene) { UnregisterProbe(scene); }

void CReflectionProbeContextSceneNode::UnregisterProbe(CScene& scene) {
  if (mRegistered) {
    scene.ReflectionProbeManager().UnRegisterReflectionProbe(mHandle);
    mRegistered = false;
  }
}

void CReflectionProbeContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mRegistered) {
    if (!mActive) {
      UnregisterProbe(scene);
    }
  } else if (mActive) {
    RegisterProbe(scene);
  }
  mProbe.SetCapturePosition(
      static_cast< const CReflectionProbeContextSceneNodeData& >(*mData).mTransfer.mCapturePosition);
}

void CReflectionProbeContextSceneNode::PostPullTransferData(CScene& scene) {
  CContextSceneNode::PostPullTransferData(scene);
  UpdateTokenReadiness();
}

CReflectionProbe& CReflectionProbeContextSceneNode::ReflectionProbe() { return mProbe; }

const CReflectionProbe& CReflectionProbeContextSceneNode::GetReflectionProbe() const { return mProbe; }

SReflectionProbeTransferData::SReflectionProbeTransferData() : mCapturePosition(CVector3f::skZeroVector) {}

SReflectionProbeTransferData::SReflectionProbeTransferData(const CVector3f& capturePosition)
: mCapturePosition(capturePosition) {}
