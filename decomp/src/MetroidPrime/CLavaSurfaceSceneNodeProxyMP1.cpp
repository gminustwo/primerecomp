#include "MetroidPrime/CLavaSurfaceSceneNodeProxyMP1.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CLavaRenderCommandsMP1.hpp"
#include "MetroidPrime/CLavaSurfaceSceneNodeMP1.hpp"

CLavaSurfaceSceneNodeProxy* CLavaSurfaceSceneNodeProxyMP1::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                 const CLavaSurfaceSceneNodeCreateData& createData,
                                                                 const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CLavaSurfaceSceneNodeMP1, CLavaSurfaceSceneNodeCreateData,
                                            CLavaSurfaceSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData > data = rstl::make_ncrc_ptr< CLavaSurfaceSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CLavaSurfaceSceneNodeProxyMP1(scene, builder, data, xf, active);
}

CLavaSurfaceSceneNodeProxyMP1::~CLavaSurfaceSceneNodeProxyMP1() {}

CLavaSurfaceSceneNodeProxyMP1::CLavaSurfaceSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                             const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                             const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data,
                                                             const CTransform4f& xf, bool active)
: CLavaSurfaceSceneNodeProxy(scene, builder, data, xf, active), mLastFrame(-1) {}

void CLavaSurfaceSceneNodeProxyMP1::QueueRenderDefault(CGameRenderCommandState& state) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CNormalLavaRenderCommandMP1 >(GetNode());
}

void CLavaSurfaceSceneNodeProxyMP1::RequestPreRenderIfFirstCommand(CGameRenderCommandState& state) {
  if (mLastFrame != state.GetFrameCount()) {
    mLastFrame = state.GetFrameCount();
    state.AddPreRenderHandle(GetNode());
  }
}

void CLavaSurfaceSceneNodeProxyMP1::QueueRenderThermal(CGameRenderCommandState& state) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedThermalCommand< NCustomRender::CThermalLavaRenderCommandMP1 >(GetNode());
}
