#include "Kyoto/Graphics/CFogShapeSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CFogShapeSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"

CFogShapeSceneNodeCreateData::CFogShapeSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                           NFogShape::EMode mode, const CColor4f& color,
                                                           const CMayaSpline& density, const CColorGradient& gradient)
: mBase(data), mMode(mode), mColor(color), mDensity(density), mGradient(gradient) {}

CFogShapeSceneNodeData::CFogShapeSceneNodeData() : mHeightRange(0.f, 0.f) {}

CFogShapeSceneNodeProxy* CFogShapeSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                        const CFogShapeSceneNodeCreateData& createData,
                                                        const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CFogShapeSceneNode, CFogShapeSceneNodeCreateData, CFogShapeSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CFogShapeSceneNodeData > data(new CFogShapeSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CFogShapeSceneNodeProxy(scene, builder, data, xf, active);
}

CFogShapeSceneNodeProxy::~CFogShapeSceneNodeProxy() {}

CFogShapeSceneNodeProxy::CFogShapeSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                 const rstl::ncrc_ptr< CFogShapeSceneNodeData >& data,
                                                 const CTransform4f& xf, bool active)
: CRenderSceneNodeProxy(scene, builder, data, xf, active), mHeightRange(0.f, 0.f) {}

void CFogShapeSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  static_cast< CFogShapeSceneNodeData* >(GetSharedData())->mHeightRange = mHeightRange;
}
