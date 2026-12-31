#include "Kyoto/Graphics/CShadowDecalSceneNode.hpp"

#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CShadowDecalManager.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NShadowMap.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialShadowDecalRender.hpp"
#include "rstl/shared_ptr.hpp"

typedef CTemplatedContextNodeBuilder< CShadowDecalSceneNode, CShadowDecalSceneNodeCreateData,
                                      CShadowDecalSceneNodeData >
    CShadowDecalSceneNodeBuilder;

SShadowDecalCache::SShadowDecalCache(const CVector3f& position, float radius, uint index, uint x14, uint x18)
: mPosition(position), mRadius(radius), mIndex(index), x14_(x14), x18_(x18) {}

CShadowDecalSceneNode::CShadowDecalSceneNode(CScene& scene, TNodeId id,
                                             const CShadowDecalSceneNodeCreateData& createData,
                                             const rstl::ncrc_ptr< CShadowDecalSceneNodeData >& data)
: CContextSceneNode(id, createData.GetBase(), data)
, mResolution(createData.GetResolution())
, mWorldToShadow(CTransform4f::skIdentity)
, mStreamOutPending(false) {
  scene.GetShadowDecalManager()->RegisterShadowNode(this);
  if (!createData.GetBlobMaterial().valid()) {
    return;
  }
  const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(createData.GetStoreId()).lock();
  if (store.get() != nullptr) {
    mBlobMaterial.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialShadowDecalRender::get_decal_texture_id(),
                          TCachedToken< CGraphicsTextureToken >(store->GetObj(*createData.GetBlobMaterial())));
  }
}

CShadowDecalSceneNode::~CShadowDecalSceneNode() {}

void CShadowDecalSceneNode::RemovedFromScene(CScene& scene) {
  scene.GetShadowDecalManager()->UnregisterShadowNode(this);
}

void CShadowDecalSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  mInfo = static_cast< const CShadowDecalSceneNodeData* >(mData.get())->mInfo;
}

EShadowDecalMode CShadowDecalSceneNode::GetMode() const { return mInfo.mMode; }

float CShadowDecalSceneNode::GetShadowOpacity() const { return mInfo.mOpacity; }

float CShadowDecalSceneNode::GetFadeOutStartPercentFromTop() const { return mInfo.mFadeOutStart; }

float CShadowDecalSceneNode::GetDepthBiasPushMeters() const { return mInfo.mDepthBiasPush; }

const NCustomRender::SShadowMapLodParams& CShadowDecalSceneNode::GetLodParams() const { return mInfo.mLodParams; }

const COBBox& CShadowDecalSceneNode::GetShadowOBBox() const { return mInfo.mShadowBox; }

void CShadowDecalSceneNode::SetDecalCache(const SShadowDecalCache* cache) {
  if (cache != nullptr) {
    mDecalCache = *cache;
  } else {
    mDecalCache.clear();
  }
}

const SShadowDecalCache* CShadowDecalSceneNode::GetDecalCache() const {
  return mDecalCache.valid() ? &*mDecalCache : nullptr;
}

const SShadowDecalInfo::TCasters& CShadowDecalSceneNode::GetCasterNodeHandles() const { return mInfo.mCasters; }

const CAABox& CShadowDecalSceneNode::GetCasterAABox() const { return mInfo.mCasterBox; }

const CShadowDecalSceneNode::TBlobMaterial* CShadowDecalSceneNode::GetOverrideBlobShadowMtrl() const {
  return mBlobMaterial.valid() ? &*mBlobMaterial : nullptr;
}

void CShadowDecalSceneNode::InitializeProjectedShadowTextures() {
  if (mProjectedShadowDepth.get() != nullptr) {
    return;
  }
  mProjectedShadowDepth = CGraphicsUtil::BuildTexture(SBuildTextureParams(
      kTT_2D, ETextureFormat(0x11), EMultiSample(0), mResolution, mResolution, 1, 0xff, 3, 0,
      NShadowMap::skSamplerParams));
}

const rstl::ncrc_ptr< CGraphicsTextureToken >& CShadowDecalSceneNode::GetProjectedShadowDepth() const {
  return mProjectedShadowDepth;
}

void CShadowDecalSceneNode::SetWorldToShadowTransform(const CTransform4f& xf) { mWorldToShadow = xf; }

const CTransform4f& CShadowDecalSceneNode::GetWorldToShadowTransform() const { return mWorldToShadow; }

CShadowDecalSceneNodeCreateData::CShadowDecalSceneNodeCreateData(const CContextSceneNodeCreateData& base,
                                                                 const rstl::optional_object< CObjectTag >& blobMaterial,
                                                                 int storeId, uint resolution)
: mBase(base), mBlobMaterial(blobMaterial), mStoreId(storeId), mResolution(resolution) {}

SShadowDecalInfo::SShadowDecalInfo()
: SShadowDecalInfo(kSDM_Unknown0, COBBox(CTransform4f::skIdentity, CVector3f::skOneVector), 1.f, 0.5f, 0.f,
                   NCustomRender::SShadowMapLodParams{0, 0, 0xff}, TCasters(), CAABox::skInvertedBox,
                   COBBox(CTransform4f::skIdentity, CVector3f::skOneVector), 1.f, false, false, false) {}

SShadowDecalInfo::SShadowDecalInfo(EShadowDecalMode mode, const COBBox& shadowBox, float opacity, float fadeOutStart,
                                   float depthBiasPush, const NCustomRender::SShadowMapLodParams& lodParams,
                                   TCasters&& casters, const CAABox& casterBox, const COBBox& casterOBBox, float xcc,
                                   bool xd0, bool xd1, bool xd2)
: mMode(mode)
, mShadowBox(shadowBox)
, mOpacity(opacity)
, mFadeOutStart(fadeOutStart)
, mDepthBiasPush(depthBiasPush)
, mLodParams(lodParams)
, mCasters(rstl::move(casters))
, mCasterBox(casterBox)
, mCasterOBBox(casterOBBox)
, xcc_(xcc)
, xd0_(xd0)
, xd1_(xd1)
, xd2_(xd2) {}

CShadowDecalSceneNodeData::CShadowDecalSceneNodeData() {}

CShadowDecalSceneNodeProxy* CShadowDecalSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                              ushort priority,
                                                              const CShadowDecalSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CShadowDecalSceneNodeData > data = rstl::make_ncrc_ptr< CShadowDecalSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CShadowDecalSceneNodeBuilder(createData, data));
  return new CShadowDecalSceneNodeProxy(scene, builder, data, active, priority);
}

CShadowDecalSceneNodeProxy::~CShadowDecalSceneNodeProxy() {}

void CShadowDecalSceneNodeProxy::SetShadowInfo(const SShadowDecalInfo& info) { mInfo = info; }

void CShadowDecalSceneNodeProxy::SetShadowAlpha(float alpha) { mInfo.mOpacity = alpha; }

void CShadowDecalSceneNodeProxy::SetFadeOutStartPercentFromTop(float percent) {
  mInfo.mOpacity = percent; // the game's own mistake
}

void CShadowDecalSceneNodeProxy::SetDepthBiasPushMeters(float push) { mInfo.mDepthBiasPush = push; }

void CShadowDecalSceneNodeProxy::SetLodParams(const NCustomRender::SShadowMapLodParams& params) {
  mInfo.mLodParams = params;
}

CShadowDecalSceneNodeProxy::CShadowDecalSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                       const rstl::ncrc_ptr< CShadowDecalSceneNodeData >& data,
                                                       bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CShadowDecalSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  static_cast< CShadowDecalSceneNodeData* >(mData.get())->mInfo = mInfo;
  mInfo.xd2_ = false;
}

CShadowDecalSceneNodeData::~CShadowDecalSceneNodeData() {}
