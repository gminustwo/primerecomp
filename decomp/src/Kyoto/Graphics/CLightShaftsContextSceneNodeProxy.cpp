#include "Kyoto/Graphics/CLightShaftsContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CLightShaftsContextSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"

CLightShaftsContextSceneNodeCreateData::CLightShaftsContextSceneNodeCreateData(
    const CContextSceneNodeCreateData& data, CVector2f size, float distance, CVector3f position, bool followCamera,
    uint passCount, float d, float e, const CColor4f& color, int storeId, const CObjectId& areaId,
    const CObjectId& textureId)
: CContextSceneNodeCreateData(data)
, mSize(size)
, mDistance(distance)
, mPosition(position)
, mFollowCamera(followCamera)
, mPassCount(passCount)
, x28_(d)
, x2c_(e)
, mColor(color)
, mStoreId(storeId)
, mAreaId(areaId)
, mTextureId(textureId) {}

CLightShaftsContextSceneNodeData::CLightShaftsContextSceneNodeData() {}

CLightShaftsContextSceneNodeProxy*
CLightShaftsContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, bool active, ushort priority,
                                         const CLightShaftsContextSceneNodeCreateData& createData) {
  typedef CTemplatedContextNodeBuilder< CLightShaftsContextSceneNode, CLightShaftsContextSceneNodeCreateData,
                                        CLightShaftsContextSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CLightShaftsContextSceneNodeData > data =
      rstl::make_ncrc_ptr< CLightShaftsContextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CLightShaftsContextSceneNodeProxy(scene, builder, data, active, priority);
}

CLightShaftsContextSceneNodeProxy::~CLightShaftsContextSceneNodeProxy() {}

CLightShaftsContextSceneNodeProxy::CLightShaftsContextSceneNodeProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CLightShaftsContextSceneNodeData >& data, bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, data, active, priority) {}

void CLightShaftsContextSceneNodeProxy::PushTransferData() { CContextSceneNodeProxy::PushTransferData(); }
