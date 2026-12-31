#include "Kyoto/Graphics/COcclusionContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< COcclusionContextSceneNode, CContextSceneNodeCreateData,
                                      COcclusionContextSceneNodeData >
    COcclusionContextSceneNodeBuilder;

COcclusionContextSceneNodeData::COcclusionContextSceneNodeData() {}

COcclusionContextSceneNodeProxy::~COcclusionContextSceneNodeProxy() {}

COcclusionContextSceneNodeProxy* COcclusionContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                        const char* name, bool active, ushort list) {
  const rstl::ncrc_ptr< COcclusionContextSceneNodeData > data = rstl::make_ncrc_ptr< COcclusionContextSceneNodeData >();
  const CContextSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new COcclusionContextSceneNodeBuilder(createData, data));
  return new COcclusionContextSceneNodeProxy(scene, builder, data, active, list);
}

COcclusionContextSceneNodeProxy::COcclusionContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< COcclusionContextSceneNodeData >& data, bool active, ushort list)
: CContextSceneNodeProxy(scene, builder, data, active, list) {}

void COcclusionContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  COcclusionNodeDataCollection& collection = static_cast< COcclusionContextSceneNodeData* >(mData.get())->mCollection;
  collection.PullData(mCollection);
  collection.PushData(mCollection);
}

const COcclusionBuffer& COcclusionContextSceneNodeProxy::GetOcclusionBuffer() const {
  return mCollection.GetOcclusionBuffer();
}

const COcclusionNodeDataCollection& COcclusionContextSceneNodeProxy::GetOcclusionNodeData() const {
  return mCollection;
}

COcclusionNodeDataCollection& COcclusionContextSceneNodeProxy::OcclusionNodeData() { return mCollection; }

COcclusionContextSceneNodeData::~COcclusionContextSceneNodeData() {}

COcclusionContextSceneNode::COcclusionContextSceneNode(CScene&, TNodeId id,
                                                       const CContextSceneNodeCreateData& createData,
                                                       const rstl::ncrc_ptr< COcclusionContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {}

COcclusionContextSceneNode::~COcclusionContextSceneNode() {}

void COcclusionContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  COcclusionNodeDataCollection& collection =
      static_cast< COcclusionContextSceneNodeData* >(mData.get())->mCollection;
  mCollection.PullData(collection);
  mCollection.PushData(collection);
}

const COcclusionNodeDataCollection& COcclusionContextSceneNode::GetNodeDataCollection() const { return mCollection; }

COcclusionNodeDataCollection& COcclusionContextSceneNode::NodeDataCollection() { return mCollection; }
