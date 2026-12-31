#include "MetroidPrime/CEnvFxContextSceneNodeMPTProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CEnvFxContextSceneNodeMPT.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxLooseData.hpp"

CEnvFxContextSceneNodeMPTCreateData::CEnvFxContextSceneNodeMPTCreateData(
    const CContextSceneNodeCreateData& base, IObjectStore* store, const rstl::ncrc_ptr< SLdrEnvFxLooseData >& data)
: mBase(base), mStore(store), mData(data) {}

CEnvFxContextSceneNodeMPTData::CEnvFxContextSceneNodeMPTData() {}

CEnvFxContextSceneNodeMPTProxy* CEnvFxContextSceneNodeMPTProxy::Build(
    const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
    const CEnvFxContextSceneNodeMPTCreateData& createData) {
  typedef CTemplatedContextNodeBuilder< CEnvFxContextSceneNodeMPT, CEnvFxContextSceneNodeMPTCreateData,
                                        CEnvFxContextSceneNodeMPTData >
      TBuilder;
  const rstl::ncrc_ptr< CEnvFxContextSceneNodeMPTData > data(rstl::make_rc_ptr< CEnvFxContextSceneNodeMPTData >());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CEnvFxContextSceneNodeMPTProxy(scene, builder, data, active, priority);
}

CEnvFxContextSceneNodeMPTProxy::CEnvFxContextSceneNodeMPTProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CEnvFxContextSceneNodeMPTData >& data, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, rstl::ncrc_ptr< CContextSceneNodeData >(data), active, priority) {}

CEnvFxContextSceneNodeMPTProxy::~CEnvFxContextSceneNodeMPTProxy() {}

void CEnvFxContextSceneNodeMPTProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  static_cast< CEnvFxContextSceneNodeMPTData* >(mData.get())->mRenderData = mRenderData;
}
