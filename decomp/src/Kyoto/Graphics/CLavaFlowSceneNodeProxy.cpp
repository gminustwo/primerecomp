#include "Kyoto/Graphics/CLavaFlowSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CLavaFlowSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

CLavaFlowSceneNodeCreateData::CLavaFlowSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, IObjectStore* store, const CObjectId& areaId, const CObjectId& model,
    const CObjectId& patternMap, const CObjectId& flowMap, const CObjectId& gradientMap,
    const CObjectId& temperatureMap, float f1, float f2, float f3, float f4, float f5, float f6)
: mBase(data)
, mStore(store)
, mAreaId(areaId)
, mModel(model)
, mPatternMap(patternMap)
, mFlowMap(flowMap)
, mGradientMap(gradientMap)
, mTemperatureMap(temperatureMap)
, mPeriod(f1)
, x74_(f2)
, x78_(f3)
, x7c_(f4)
, x80_(f5)
, x84_(f6) {}

CLavaFlowSceneNodeData::CLavaFlowSceneNodeData() : mGradientMin(0.f), mGradientMax(1.f) {}

CLavaFlowSceneNodeProxy* CLavaFlowSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                        const CLavaFlowSceneNodeCreateData& createData,
                                                        const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CLavaFlowSceneNode, CLavaFlowSceneNodeCreateData, CLavaFlowSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CLavaFlowSceneNodeData > data(new CLavaFlowSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CLavaFlowSceneNodeProxy(scene, builder, data, xf, active);
}

CLavaFlowSceneNodeProxy::~CLavaFlowSceneNodeProxy() {}

void CLavaFlowSceneNodeProxy::SetGradientMinMax(float min, float max) {
  mGradientMin = min;
  mGradientMax = max;
}

CLavaFlowSceneNodeProxy::CLavaFlowSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                 const rstl::ncrc_ptr< CLavaFlowSceneNodeData >& data,
                                                 const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active), mGradientMin(0.f), mGradientMax(1.f) {}

void CLavaFlowSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  CLavaFlowSceneNodeData* const data = static_cast< CLavaFlowSceneNodeData* >(GetSharedData());
  data->mGradientMin = mGradientMin;
  data->mGradientMax = mGradientMax;
}
