#include "Kyoto/Graphics/CVertexBlendContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CVertexBlendContextSceneNode, CContextSceneNodeCreateData, CVertexBlendNodeData >
    CVertexBlendContextSceneNodeBuilder;

CVertexBlendContextSceneNode::CVertexBlendContextSceneNode(CScene&, TNodeId id,
                                                           const CContextSceneNodeCreateData& createData,
                                                           const rstl::ncrc_ptr< CVertexBlendNodeData >& data)
: CContextSceneNode(id, createData, data), mNodeData(data->GetPaletteType(), data->GetObjectStoreId()) {}

CVertexBlendContextSceneNode::~CVertexBlendContextSceneNode() {}

CVertexBlendNodeData& CVertexBlendContextSceneNode::NodeData() { return mNodeData; }

const CVertexBlendNodeData& CVertexBlendContextSceneNode::GetNodeData() const { return mNodeData; }

void CVertexBlendContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    CVertexBlendNodeData& data = *static_cast< CVertexBlendNodeData* >(mData.get());
    data.PushOwnedData(mNodeData);
    data.PullOtherData(mNodeData);
  }
}

CVertexBlendNodeData::CVertexBlendNodeData(NVertexBlend::EPaletteResourceType type, int objectStoreId)
: mObjectStoreId(objectStoreId)
, mRequesterId(CObjectId::Invalid())
, mPaletteIds(3, CObjectId::Invalid())
, mPaletteType(type) {}

void CVertexBlendNodeData::PushOwnedData(CVertexBlendNodeData& other) {
  other.mPaletteIds = mPaletteIds;
  other.mObjectStoreId = mObjectStoreId;
  other.mRequesterId = mRequesterId;
}

void CVertexBlendNodeData::PullOtherData(CVertexBlendNodeData&) {}

void CVertexBlendNodeData::SetActivePalette(const TPaletteIds& ids, const CObjectId& requester) {
  mPaletteIds = ids;
  mRequesterId = requester;
}

NVertexBlend::EPaletteResourceType CVertexBlendNodeData::GetPaletteType() const { return mPaletteType; }

int CVertexBlendNodeData::GetObjectStoreId() const { return mObjectStoreId; }

const CVertexBlendNodeData::TPaletteIds& CVertexBlendNodeData::GetPaletteIds() const { return mPaletteIds; }

const CObjectId& CVertexBlendNodeData::GetRequesterId() const { return mRequesterId; }

CVertexBlendContextSceneNodeProxy::~CVertexBlendContextSceneNodeProxy() {}

CVertexBlendContextSceneNodeProxy*
CVertexBlendContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name,
                                         NVertexBlend::EPaletteResourceType type, ushort priority, int objectStoreId) {
  const rstl::ncrc_ptr< CVertexBlendNodeData > data =
      rstl::make_ncrc_ptr< CVertexBlendNodeData >(type, objectStoreId);
  const CContextSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CVertexBlendContextSceneNodeBuilder(createData, data));
  return new CVertexBlendContextSceneNodeProxy(scene, builder, data, type, priority);
}

CVertexBlendContextSceneNodeProxy::CVertexBlendContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CVertexBlendNodeData >& data, NVertexBlend::EPaletteResourceType type, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, true, priority)
, mNodeData(type, static_cast< const CVertexBlendNodeData* >(mData.get())->GetObjectStoreId()) {}

CVertexBlendNodeData& CVertexBlendContextSceneNodeProxy::NodeData() { return mNodeData; }

const CVertexBlendNodeData& CVertexBlendContextSceneNodeProxy::GetNodeData() const { return mNodeData; }

void CVertexBlendContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    mNodeData.PushOwnedData(*static_cast< CVertexBlendNodeData* >(mData.get()));
  }
}
