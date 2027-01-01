#include "Kyoto/Graphics/CCausticContextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CCausticContextSceneNode.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "rstl/auto_ptr.hpp"

CCausticContextSceneNodeCreateData::CCausticContextSceneNodeCreateData(
    const CContextSceneNodeCreateData& data, IObjectStore* store, const CObjectId& textureId, const CObjectId& areaId,
    const CAABox& box, const CVector3f& fadeStart, const CVector3f& fadeEnd, const CColor4f& color,
    const CVector3f& axisX, const CVector3f& axisY, const CVector2f& scroll)
: CContextSceneNodeCreateData(data)
, mStore(store)
, mTextureId(textureId)
, mAreaId(areaId)
, mBox(box)
, mFadeStart(fadeStart)
, mFadeEnd(fadeEnd)
, mColor(color)
, mAxisX(axisX)
, mAxisY(axisY)
, mScroll(scroll) {}

CCausticContextSceneNodeProxy::~CCausticContextSceneNodeProxy() {}

CCausticContextSceneNodeProxy* CCausticContextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                    const CCausticContextSceneNodeCreateData& createData,
                                                                    bool active, ushort priority) {
  typedef CTemplatedContextNodeBuilder< CCausticContextSceneNode, CCausticContextSceneNodeCreateData,
                                        CContextSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CContextSceneNodeData > data(NEW CContextSceneNodeData());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CCausticContextSceneNodeProxy(scene, builder, data, active, priority);
}

CCausticContextSceneNodeProxy::CCausticContextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                             const rstl::ncrc_ptr< CContextSceneNodeData >& data,
                                                             bool active, ushort priority)
: CContextSceneNodeProxy(scene, builder, rstl::ncrc_ptr< CContextSceneNodeData >(data), active, priority) {}
