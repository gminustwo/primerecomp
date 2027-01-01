#include "Kyoto/Graphics/CBakedLightingContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CBakedLightingContextSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"

typedef CTemplatedContextNodeBuilder< CBakedLightingContextSceneNode, CBakedLightingContextSceneNodeCreateData,
                                      CBakedLightingContextSceneNodeData >
    CBakedLightingContextSceneNodeBuilder;

CBakedLightingContextSceneNodeCreateData::CBakedLightingContextSceneNodeCreateData(
    const char* name, const rstl::ncrc_ptr< CBakedLightingDataStorage >& storage, bool wholeZone,
    const CAABox& zoneBounds, const CColor4f& modulation, int priority)
: CContextSceneNodeCreateData(name)
, mStorage(storage)
, mWholeZone(wholeZone)
, mZoneBounds(zoneBounds)
, mModulationColor(modulation)
, mPriority(priority) {}

CBakedLightingContextSceneNodeCreateData::~CBakedLightingContextSceneNodeCreateData() {}

CBakedLightingContextSceneNodeData::CBakedLightingContextSceneNodeData()
: mModulationColor(1.f, 1.f, 1.f, 1.f), mPriority(0) {}

CBakedLightingContextSceneNodeProxy* CBakedLightingContextSceneNodeProxy::Build(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name, bool active, ushort priority,
    rstl::ncrc_ptr< CBakedLightingDataStorage >&& data, bool wholeZone, const CAABox& bounds,
    const CColor4f& modulation, int lightingPriority) {
  rstl::ncrc_ptr< CBakedLightingDataStorage > storage(rstl::move(data));
  const CBakedLightingContextSceneNodeCreateData createData(name, storage, wholeZone, bounds, modulation,
                                                            lightingPriority);
  const rstl::ncrc_ptr< CBakedLightingContextSceneNodeData > nodeData =
      rstl::make_ncrc_ptr< CBakedLightingContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new CBakedLightingContextSceneNodeBuilder(createData, nodeData));
  return new CBakedLightingContextSceneNodeProxy(scene, builder, nodeData, active, priority, rstl::move(storage),
                                                 modulation, lightingPriority);
}

void CBakedLightingContextSceneNodeProxy::SetModulationColor(const CColor4f& color) { mModulationColor = color; }

void CBakedLightingContextSceneNodeProxy::SetPriority(int priority) { mLightingPriority = priority; }

const IBakedLightingProbeStorage* CBakedLightingContextSceneNodeProxy::GetBakedLightingProbeStorage() const {
  return mLighting.get() != nullptr ? mLighting->GetBakedLightingProbeStorage() : nullptr;
}

CBakedLightingContextSceneNodeProxy::CBakedLightingContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CBakedLightingContextSceneNodeData >& nodeData, bool active, ushort priority,
    rstl::ncrc_ptr< CBakedLightingDataStorage >&& data, const CColor4f& modulation, int lightingPriority)
: CContextSceneNodeProxy(scene, builder, nodeData, active, priority)
, mLighting(rstl::move(data))
, mModulationColor(modulation)
, mLightingPriority(lightingPriority) {}

void CBakedLightingContextSceneNodeProxy::PushTransferData() {
  CContextSceneNodeProxy::PushTransferData();
  CBakedLightingContextSceneNodeData* const data = static_cast< CBakedLightingContextSceneNodeData* >(mData.get());
  data->mModulationColor = mModulationColor;
  data->mPriority = mLightingPriority;
}

CBakedLightingContextSceneNodeProxy::~CBakedLightingContextSceneNodeProxy() {}
