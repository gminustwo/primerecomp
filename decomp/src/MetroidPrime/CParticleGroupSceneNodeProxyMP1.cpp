#include "MetroidPrime/CParticleGroupSceneNodeProxyMP1.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CParticleGroupSceneNodeMP1.hpp"
#include "MetroidPrime/CParticleRenderCommandsMP1.hpp"
#include "rstl/auto_ptr.hpp"

CParticleGroupSceneNodeProxyMP1* CParticleGroupSceneNodeProxyMP1::Build(const CParticleGroupSceneNodeCreateData& data,
                                const rstl::ncrc_ptr< CSceneProxy >& scene, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CParticleGroupSceneNodeMP1, CParticleGroupSceneNodeCreateData, CParticleGroupSceneNodeData > TBuilder;
  const rstl::ncrc_ptr< CParticleGroupSceneNodeData > shared = rstl::allocate_ncrc_ptr< CParticleGroupSceneNodeData >(
      rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(15) >());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(data, shared));
  return new CParticleGroupSceneNodeProxyMP1(scene, builder, data, shared, active);
}

CParticleGroupSceneNodeProxyMP1::~CParticleGroupSceneNodeProxyMP1() { OnDelete(); }

void CParticleGroupSceneNodeProxyMP1::EnableQueueForDepthPrePass() { mInDepthPrePass = true; }

CParticleGroupSceneNodeProxyMP1::CParticleGroupSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                         const CParticleGroupSceneNodeCreateData& createData,
                         const rstl::ncrc_ptr< CParticleGroupSceneNodeData >& data, bool active)
: CParticleGroupSceneNodeProxy(scene, builder, data, active)
, mLastGameFrame(-1)
, mLastGuiFrame(-1)
, mInDepthPrePass(createData.mDescription->GetRenderInDepthPass()) {
  Set92(10);
}

void CParticleGroupSceneNodeProxyMP1::QueueRenderDefault_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  if (mInDepthPrePass) {
    state.AddDepthPrePassCommand< NCustomRender::CNormalParticleRenderCommandMP1 >(GetNode(), used);
  }
  state.AddUnsortedCommand< NCustomRender::CNormalParticleRenderCommandMP1 >(GetNode(), used);
}

void CParticleGroupSceneNodeProxyMP1::RequestPreRenderIfFirstCommand(CGameRenderCommandState& state) {
  if (mLastGameFrame != state.GetFrameCount()) {
    mLastGameFrame = state.GetFrameCount();
    state.AddPreRenderHandle(GetNode());
  }
}

void CParticleGroupSceneNodeProxyMP1::QueueRenderDefault_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedCommand< NCustomRender::CNormalParticleRenderCommandMP1 >(GetNode(), used);
}

void CParticleGroupSceneNodeProxyMP1::QueueRenderThermal(CGameRenderCommandState& state, const CModelFlagsMPT& flags, float heat) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  const float& shown = heat;
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedThermalCommand< NCustomRender::CThermalParticleRenderCommandMP1 >(GetNode(), used, shown);
  state.AddDepthSortedThermalCommand< NCustomRender::CThermalParticleRenderCommandMP1 >(GetNode(), used, shown);
}

void CParticleGroupSceneNodeProxyMP1::QueueRenderHUD_VisorEffect(CGuiRenderCommandState& state, const CModelFlagsMPT& flags) {
  RequestPreRenderIfFirstCommand(state);
  state.AddVisorEffectCommand< NCustomRender::CHUDParticleRenderCommandMP1 >(GetNode(), flags);
}

void CParticleGroupSceneNodeProxyMP1::RequestPreRenderIfFirstCommand(CGuiRenderCommandState& state) {
  if (mLastGuiFrame != state.GetFrameCount()) {
    mLastGuiFrame = state.GetFrameCount();
    state.AddPreRenderHandle(GetNode());
  }
}
