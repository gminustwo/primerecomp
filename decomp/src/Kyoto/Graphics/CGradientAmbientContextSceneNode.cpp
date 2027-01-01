#include "Kyoto/Graphics/CGradientAmbientContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

typedef CTemplatedContextNodeBuilder< CGradientAmbientContextSceneNode, CGradientAmbientContextSceneNodeCreateData,
                                      CGradientAmbientContextSceneNodeData >
    CGradientAmbientContextSceneNodeBuilder;

CGradientAmbientContextSceneNodeCreateData::CGradientAmbientContextSceneNodeCreateData(
    const char* name, const NAmbientLighting::SGradientAmbientData& gradient)
: CContextSceneNodeCreateData(name), mGradient(gradient) {}

CGradientAmbientContextSceneNodeData::CGradientAmbientContextSceneNodeData() {}

CGradientAmbientContextSceneNodeProxy*
CGradientAmbientContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort list,
                                             const CGradientAmbientContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CGradientAmbientContextSceneNodeData > data(NEW CGradientAmbientContextSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CGradientAmbientContextSceneNodeBuilder(createData, data));
  return new CGradientAmbientContextSceneNodeProxy(scene, builder, data, active, list, createData);
}

CGradientAmbientContextSceneNodeProxy::~CGradientAmbientContextSceneNodeProxy() {}

void CGradientAmbientContextSceneNodeProxy::SetTransform(const CTransform4f& xf) {
  mGradient.mUp = xf.GetColumn(2).AsNormalizedOrZero();
}

void CGradientAmbientContextSceneNodeProxy::SetData(const NAmbientLighting::SGradientAmbientData& gradient) {
  mGradient = gradient;
}

CGradientAmbientContextSceneNodeProxy::CGradientAmbientContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CGradientAmbientContextSceneNodeData >& data, bool active, ushort list,
    const CGradientAmbientContextSceneNodeCreateData& createData)
: CContextSceneNodeProxy(scene, builder, data, active, list), mGradient(createData.mGradient) {}

void CGradientAmbientContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CGradientAmbientContextSceneNodeData* >(mData.get())->mGradient = mGradient;
  }
}

CGradientAmbientContextSceneNode::CGradientAmbientContextSceneNode(
    CScene&, TNodeId id, const CGradientAmbientContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CGradientAmbientContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data), mGradient(createData.mGradient) {}

CGradientAmbientContextSceneNode::~CGradientAmbientContextSceneNode() {}

void CGradientAmbientContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    mGradient = static_cast< const CGradientAmbientContextSceneNodeData* >(mData.get())->mGradient;
    scene.SetAmbientList(mData->mListId);
  }
}
