#include "Kyoto/Graphics/CTonemapContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CTonemapContextSceneNode, CTonemapContextSceneNodeCreateData,
                                      CTonemapContextSceneNodeData >
    CTonemapContextSceneNodeBuilder;

CTonemapContextSceneNodeCreateData::CTonemapContextSceneNodeCreateData(const char* name, const STonemapParams& params)
: CContextSceneNodeCreateData(name)
, mParams(params) {}

CTonemapContextSceneNodeData::CTonemapContextSceneNodeData()
: mChanges()
, mAutoExposure(false)
, mAverageRadiance(-1.0f, -1.0f, -1.0f, -1.0f) {}

CTonemapContextSceneNodeProxy*
CTonemapContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                     const CTonemapContextSceneNodeCreateData& createData, ushort priority) {
  const rstl::ncrc_ptr< CTonemapContextSceneNodeData > data(NEW CTonemapContextSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CTonemapContextSceneNodeBuilder(createData, data));
  return new CTonemapContextSceneNodeProxy(scene, builder, data, active, createData.mParams, priority);
}

CTonemapContextSceneNodeProxy::~CTonemapContextSceneNodeProxy() {}

STonemapParams& CTonemapContextSceneNodeProxy::TonemapParams() {
  mChanges.Set(kTC_Params, true);
  return mParams;
}

const STonemapParams& CTonemapContextSceneNodeProxy::GetTonemapParams() const { return mParams; }

void CTonemapContextSceneNodeProxy::SetTonemapParams(const STonemapParams& params) {
  mChanges.Set(kTC_Params, true);
  mParams = params;
}

bool CTonemapContextSceneNodeProxy::GetEnableAutoExposure() const { return mAutoExposure; }

void CTonemapContextSceneNodeProxy::SetEnableAutoExposure(bool enable) {
  mChanges.Set(kTC_AutoExposure, true);
  mAutoExposure = enable;
}

const CColor4f& CTonemapContextSceneNodeProxy::GetFrameAverageRadiance() { return mAverageRadiance; }

CTonemapContextSceneNodeProxy::CTonemapContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                             const rstl::ncrc_ptr< CTonemapContextSceneNodeData >& data,
                                                             bool active, const STonemapParams& params, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority)
, mChanges()
, mParams(params)
, mAutoExposure(false)
, mAverageRadiance(-1.0f, -1.0f, -1.0f, -1.0f) {}

void CTonemapContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    CTonemapContextSceneNodeData* const data = static_cast< CTonemapContextSceneNodeData* >(mData.get());
    if (mChanges.GetBits() != 0) {
      data->mChanges = mChanges;
      if (mChanges.Has(kTC_Params)) {
        data->mParams = mParams;
      }
      if (mChanges.Has(kTC_AutoExposure)) {
        data->mAutoExposure = mAutoExposure;
      }
      mChanges = TTonemapChanges();
    }
    mAverageRadiance = data->mAverageRadiance;
  }
}

CTonemapContextSceneNode::CTonemapContextSceneNode(CScene&, TNodeId id,
                                                   const CTonemapContextSceneNodeCreateData& createData,
                                                   const rstl::ncrc_ptr< CTonemapContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data)
, mParams(createData.mParams)
, mAutoExposure(false)
, mAverageRadiance(-1.0f, -1.0f, -1.0f, -1.0f) {}

CTonemapContextSceneNode::~CTonemapContextSceneNode() {}

void CTonemapContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    CTonemapContextSceneNodeData* const data = static_cast< CTonemapContextSceneNodeData* >(mData.get());
    if (data->mChanges.GetBits() != 0) {
      if (data->mChanges.Has(kTC_Params)) {
        mParams = data->mParams;
      }
      if (data->mChanges.Has(kTC_AutoExposure)) {
        mAutoExposure = data->mAutoExposure;
      }
      data->mChanges = TTonemapChanges();
    }
    data->mAverageRadiance = mAverageRadiance;
  }
}
