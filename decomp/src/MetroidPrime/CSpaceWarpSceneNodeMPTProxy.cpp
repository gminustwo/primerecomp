#include "MetroidPrime/CSpaceWarpSceneNodeMPTProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CSpaceWarpRenderCommandMPT.hpp"
#include "MetroidPrime/CSpaceWarpSceneNodeMPT.hpp"

CSpaceWarpSceneNodeMPTCreateData::CSpaceWarpSceneNodeMPTCreateData(const CRenderSceneNodeCreateData& data)
: mBase(data) {}

CSpaceWarpSceneNodeMPTData::CSpaceWarpSceneNodeMPTData() {}

CSpaceWarpSceneNodeMPTProxy::~CSpaceWarpSceneNodeMPTProxy() {}

CSpaceWarpSceneNodeMPTProxy* CSpaceWarpSceneNodeMPTProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                const char* name, bool visible) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CSpaceWarpSceneNodeMPT, CSpaceWarpSceneNodeMPTCreateData,
                                                    CSpaceWarpSceneNodeMPTData >
      TBuilder;
  const rstl::ncrc_ptr< CSpaceWarpSceneNodeMPTData > data = rstl::make_ncrc_ptr< CSpaceWarpSceneNodeMPTData >();
  const CRenderSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(
      new TBuilder(CSpaceWarpSceneNodeMPTCreateData(createData), data));
  return new CSpaceWarpSceneNodeMPTProxy(scene, builder, data, visible);
}

void CSpaceWarpSceneNodeMPTProxy::DrawSpaceWarp(CGameRenderCommandState& state, const CVector3f& pos,
                                                float strength) {
  state.AddDepthSortedCommand< NCustomRender::CSpaceWarpRenderCommandMPT, const rstl::rc_ptr< ISceneNodeHandle >&,
                               const CVector3f&, const float& >(GetNode(), pos, strength);
}

CSpaceWarpSceneNodeMPTProxy::CSpaceWarpSceneNodeMPTProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                         const rstl::ncrc_ptr< CSpaceWarpSceneNodeMPTData >& data,
                                                         bool visible)
: CRenderSceneNodeProxy(scene, builder, data, CTransform4f::skIdentity, visible) {}
