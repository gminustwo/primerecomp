#include "Kyoto/Graphics/CProjectedSimpleShadowReceiverSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CProjectedSimpleShadowReceiverSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserve_by_doubling.hpp"

CProjectedSimpleShadowReceiverSceneNodeCreateData::CProjectedSimpleShadowReceiverSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, IObjectStore& store, const CObjectId& model, const CObjectId& requester,
    const SRenderDepthBiasOverrideData& depthBias)
: CRenderSceneNodeCreateData(data)
, mStore(&store)
, mModel(model)
, mRequester(requester)
, mDepthBias(depthBias) {}

SProjectedSimpleShadowCasterData::SProjectedSimpleShadowCasterData()
: mShadowBounds(CAABox::skInvertedBox)
, mVisibleBounds(CAABox::skInvertedBox)
, mOpacityMax(1.f)
, mOpacityAttenuation(SLightDistanceAttenuation::None())
, mSizeScaleMin(0.f)
, mSizeScaleAttenuation(SLightDistanceAttenuation::None()) {}

CProjectedSimpleShadowReceiverSceneNodeData::CProjectedSimpleShadowReceiverSceneNodeData() {}

CProjectedSimpleShadowReceiverSceneNodeData::~CProjectedSimpleShadowReceiverSceneNodeData() {}

CProjectedSimpleShadowReceiverSceneNodeProxy* CProjectedSimpleShadowReceiverSceneNodeProxy::Build(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const CProjectedSimpleShadowReceiverSceneNodeCreateData& createData,
    const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CProjectedSimpleShadowReceiverSceneNode,
                                            CProjectedSimpleShadowReceiverSceneNodeCreateData,
                                            CProjectedSimpleShadowReceiverSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CProjectedSimpleShadowReceiverSceneNodeData > data(
      new CProjectedSimpleShadowReceiverSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CProjectedSimpleShadowReceiverSceneNodeProxy(scene, builder, data, xf, active);
}

CProjectedSimpleShadowReceiverSceneNodeProxy::~CProjectedSimpleShadowReceiverSceneNodeProxy() {}

void CProjectedSimpleShadowReceiverSceneNodeProxy::ClearShadowCasters() { mCasters.clear(); }

void CProjectedSimpleShadowReceiverSceneNodeProxy::AddShadowCaster(const SProjectedSimpleShadowCasterData& caster) {
  rstl::reserve_by_doubling_for_push_back(mCasters);
  mCasters.push_back(caster);
}

CProjectedSimpleShadowReceiverSceneNodeProxy::CProjectedSimpleShadowReceiverSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CProjectedSimpleShadowReceiverSceneNodeData >& data, const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active) {}

void CProjectedSimpleShadowReceiverSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  static_cast< CProjectedSimpleShadowReceiverSceneNodeData& >(*GetSharedData()).mCasters = mCasters;
}
