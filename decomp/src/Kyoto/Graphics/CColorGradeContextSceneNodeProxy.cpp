#include "Kyoto/Graphics/CColorGradeContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CColorGradeContextSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CColorGradeContextSceneNode, CColorGradeContextSceneNodeCreateData,
                                      CColorGradeContextSceneNodeData >
    CColorGradeContextSceneNodeBuilder;

CColorGradeContextSceneNodeCreateData::CColorGradeContextSceneNodeCreateData(const char* name, const CToken& textureLut,
                                                                             float influenceWeight)
: CContextSceneNodeCreateData(name)
, mTextureLut(textureLut)
, mInfluenceWeight(influenceWeight) {
  mTextureLut.Lock();
}

CColorGradeContextSceneNodeCreateData::~CColorGradeContextSceneNodeCreateData() {}

CColorGradeContextSceneNodeData::CColorGradeContextSceneNodeData(float influenceWeight)
: mInfluenceWeight(influenceWeight) {}

CColorGradeContextSceneNodeProxy*
CColorGradeContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                        const CColorGradeContextSceneNodeCreateData& createData, ushort priority) {
  const rstl::ncrc_ptr< CColorGradeContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CColorGradeContextSceneNodeData >(createData.GetInfluenceWeight());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CColorGradeContextSceneNodeBuilder(createData, data));
  return new CColorGradeContextSceneNodeProxy(scene, builder, data, createData, active, priority);
}

CColorGradeContextSceneNodeProxy::~CColorGradeContextSceneNodeProxy() {}

void CColorGradeContextSceneNodeProxy::SetInfluenceWeight(float weight) { mInfluenceWeight = weight; }

float CColorGradeContextSceneNodeProxy::GetInfluenceWeight() const { return mInfluenceWeight; }

CColorGradeContextSceneNodeProxy::CColorGradeContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CColorGradeContextSceneNodeData >& data,
    const CColorGradeContextSceneNodeCreateData& createData, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority)
, mInfluenceWeight(createData.GetInfluenceWeight()) {}

void CColorGradeContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  static_cast< CColorGradeContextSceneNodeData* >(mData.get())->mInfluenceWeight = mInfluenceWeight;
}

CColorGradeContextSceneNode::CColorGradeContextSceneNode(CScene&, TNodeId id,
                                                         const CColorGradeContextSceneNodeCreateData& createData,
                                                         const rstl::ncrc_ptr< CColorGradeContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data)
, mInfluenceWeight(createData.GetInfluenceWeight())
, mTextureLut(createData.GetTextureLut()) {
  mTextureLut.Lock();
}

CColorGradeContextSceneNode::~CColorGradeContextSceneNode() {}

void CColorGradeContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  mInfluenceWeight = static_cast< const CColorGradeContextSceneNodeData* >(mData.get())->mInfluenceWeight;
}

float CColorGradeContextSceneNode::GetInfluenceWeight() const { return mInfluenceWeight; }

const CToken& CColorGradeContextSceneNode::GetTextureLutToken() const { return mTextureLut; }

CColorGradeContextSceneNodeData::~CColorGradeContextSceneNodeData() {}
