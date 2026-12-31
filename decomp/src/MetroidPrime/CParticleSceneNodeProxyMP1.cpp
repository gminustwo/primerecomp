#include "MetroidPrime/CParticleSceneNodeProxyMP1.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CParticleSceneNodeMP1.hpp"
#include "MetroidPrime/CParticleRenderCommandsMP1.hpp"
#include "rstl/auto_ptr.hpp"

CParticleSceneNodeProxyMP1* CParticleSceneNodeProxyMP1::Build(const CParticleSceneNodeCreateData& data,
                                const rstl::ncrc_ptr< CSceneProxy >& scene, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CParticleSceneNodeMP1, CParticleSceneNodeCreateData, CParticleSceneNodeData > TBuilder;
  const rstl::ncrc_ptr< CParticleSceneNodeData > shared = rstl::allocate_ncrc_ptr< CParticleSceneNodeData >(
      rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(15) >());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(data, shared));
  return new CParticleSceneNodeProxyMP1(scene, builder, data, shared, active);
}

CParticleSceneNodeProxyMP1::~CParticleSceneNodeProxyMP1() { OnDelete(); }

void CParticleSceneNodeProxyMP1::EnableQueueForDepthPrePass() { mInDepthPrePass = true; }

CParticleSceneNodeProxyMP1::CParticleSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                         const CParticleSceneNodeCreateData& createData,
                         const rstl::ncrc_ptr< CParticleSceneNodeData >& data, bool active)
: CParticleSceneNodeProxy(scene, builder, createData, data, active)
, mLastGameFrame(-1)
, mLastGuiFrame(-1)
, mInDepthPrePass(createData.mDescription->GetRenderInDepthPass()) {
  Set92(10);
}

void CParticleSceneNodeProxyMP1::QueueRenderDefault_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  if (mInDepthPrePass) {
    state.AddDepthPrePassCommand< NCustomRender::CNormalParticleRenderCommandMP1 >(GetNode(), used);
  }
  state.AddUnsortedCommand< NCustomRender::CNormalParticleRenderCommandMP1 >(GetNode(), used);
}

void CParticleSceneNodeProxyMP1::RequestPreRenderIfFirstCommand(CGameRenderCommandState& state) {
  if (mLastGameFrame != state.GetFrameCount()) {
    mLastGameFrame = state.GetFrameCount();
    state.AddPreRenderHandle(GetNode());
  }
}

void CParticleSceneNodeProxyMP1::QueueRenderDefault_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedCommand< NCustomRender::CNormalParticleRenderCommandMP1 >(GetNode(), used);
}

void CParticleSceneNodeProxyMP1::QueueRenderThermal(CGameRenderCommandState& state, const CModelFlagsMPT& flags, float heat) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  const float& shown = heat;
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedThermalCommand< NCustomRender::CThermalParticleRenderCommandMP1 >(GetNode(), used, shown);
}

void CParticleSceneNodeProxyMP1::QueueRenderHUD_VisorEffect(CGuiRenderCommandState& state, const CModelFlagsMPT& flags) {
  RequestPreRenderIfFirstCommand(state);
  state.AddVisorEffectCommand< NCustomRender::CHUDParticleRenderCommandMP1 >(GetNode(), flags);
}

void CParticleSceneNodeProxyMP1::RequestPreRenderIfFirstCommand(CGuiRenderCommandState& state) {
  if (mLastGuiFrame != state.GetFrameCount()) {
    mLastGuiFrame = state.GetFrameCount();
    state.AddPreRenderHandle(GetNode());
  }
}
