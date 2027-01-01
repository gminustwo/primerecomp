#include "Kyoto/Graphics/CChromaticAberrationContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"

typedef CTemplatedContextNodeBuilder< CChromaticAberrationContextSceneNode,
                                      CChromaticAberrationContextSceneNodeCreateData,
                                      CChromaticAberrationContextSceneNodeData >
    CChromaticAberrationContextSceneNodeBuilder;

CChromaticAberrationContextSceneNodeCreateData::CChromaticAberrationContextSceneNodeCreateData(const char* name)
: CContextSceneNodeCreateData(name) {}

SChromaticAberrationParams::SChromaticAberrationParams()
: mStrength(NRenderDebugDefaults::skChromaticAbberationIntensity)
, mStart(NRenderDebugDefaults::skChromaticAbberationFadeStart)
, mRange(NRenderDebugDefaults::skChromaticAbberationFadeWidth)
, mPower(NRenderDebugDefaults::skChromaticAbberationFadeMin) {}

SChromaticAberrationParams::SChromaticAberrationParams(float strength, float start, float range, float power)
: mStrength(strength), mStart(start), mRange(range), mPower(power) {}

CChromaticAberrationContextSceneNodeData::CChromaticAberrationContextSceneNodeData() {}

CChromaticAberrationContextSceneNodeProxy*
CChromaticAberrationContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active,
                                                 ushort priority,
                                                 const CChromaticAberrationContextSceneNodeCreateData& createData) {
  const rstl::ncrc_ptr< CChromaticAberrationContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CChromaticAberrationContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CChromaticAberrationContextSceneNodeBuilder(createData, data));
  return new CChromaticAberrationContextSceneNodeProxy(scene, builder, data, active, priority);
}

CChromaticAberrationContextSceneNodeProxy::~CChromaticAberrationContextSceneNodeProxy() {}

CChromaticAberrationContextSceneNodeProxy::CChromaticAberrationContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CChromaticAberrationContextSceneNodeData >& data, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CChromaticAberrationContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    static_cast< CChromaticAberrationContextSceneNodeData* >(mData.get())->mParams = mParams;
  }
}

CChromaticAberrationContextSceneNode::CChromaticAberrationContextSceneNode(
    CScene&, TNodeId id, const CChromaticAberrationContextSceneNodeCreateData& createData,
    const rstl::ncrc_ptr< CChromaticAberrationContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {}

CChromaticAberrationContextSceneNode::~CChromaticAberrationContextSceneNode() {}

void CChromaticAberrationContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    mParams = static_cast< const CChromaticAberrationContextSceneNodeData* >(mData.get())->mParams;
  }
}

CChromaticAberrationContextSceneNodeData::~CChromaticAberrationContextSceneNodeData() {}
