#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelRenderCommandsMP1.hpp"
#include "MetroidPrime/CModelSceneNodeMP1.hpp"
#include "MetroidPrime/SModelGroundConformingParams.hpp"
#include "rstl/auto_ptr.hpp"

SModelGroundConformingParams::SModelGroundConformingParams(const CTransform4f& xf, const CVector4f& dimensions,
                                                           const CToken& texture)
: mTransform(xf), mDimensions(dimensions), mTexture(texture) {}

CModelSceneNodeProxyMP1* CModelSceneNodeProxyMP1::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& createData,
    const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CModelSceneNodeMP1, CModelSceneNodeCreateData, CModelSceneNodeData > TBuilder;
  rstl::ncrc_ptr< CModelSceneNodeData > data = rstl::make_ncrc_ptr< CModelSceneNodeData >();
  const CToken token = createData.mStore->GetObj(NModelFormat::build_model_tag(createData.mModel, createData.mArea));
  const bool sorted = NRenderSceneNodeProxyUtil::get_model_has_sorted_meshes(token);
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  TToken< CRenderModel > model(token);
  CModelSceneNodeProxyMP1* proxy =
      new CModelSceneNodeProxyMP1(scene, builder, createData, data, xf, rstl::move(model), active, sorted);
  if (NRenderSceneNodeProxyUtil::model_has_data_source(NRenderSceneNodeProxyUtil::kDataSourceAnimUv, *proxy)) {
    proxy->BuildAnimUvCommands();
  }
  return proxy;
}

void CModelSceneNodeProxyMP1::BuildAnimUvCommands() {
  mHasAnimUv = true;
  mAnimUvRateFlag = BuildDataSourceUpdate(mAnimUvRate);
  mAnimUvTimeFlag = BuildDataSourceUpdate(mAnimUvTime);
}

CModelSceneNodeProxyMP1::~CModelSceneNodeProxyMP1() {}

CModelSceneNodeProxyMP1::CModelSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const CModelSceneNodeCreateData& createData, const rstl::ncrc_ptr< CModelSceneNodeData >& data, const CTransform4f& xf,
    TToken< CRenderModel >&& model, bool active, bool hasTransparentParts)
: CModelSceneNodeProxy(scene, builder, createData, rstl::ncrc_ptr< CModelSceneNodeData >(data), xf, rstl::move(model),
                       active)
, mFrame(uint(-1))
, mHasTransparentParts(hasTransparentParts)
, mHasAnimUv(false) {}

void CModelSceneNodeProxyMP1::UpdateGroundConformingParams(const SModelGroundConformingParams& params) {
  SendMsg(CModelSceneNodeMP1::BuildSetGroundConformingParams(params));
}

void CModelSceneNodeProxyMP1::QueueCamera(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& position, const CVector3f& forward) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CCameraCommandMP1 >(GetNode(), projection, position, forward);
}

void CModelSceneNodeProxyMP1::RequestPreRenderIfFirstCommand(CGameRenderCommandState& state) {
  if (mFrame != state.GetFrameCount()) {
    mFrame = state.GetFrameCount();
    state.AddPreRenderHandle(GetNode());
  }
}

void CModelSceneNodeProxyMP1::QueueRenderDefault_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CNormalModelRenderCommandMP1 >(GetNode(), used, true);
}

void CModelSceneNodeProxyMP1::QueueRenderDefault_UnsortedWithProj(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& position, const CVector3f& forward, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthPrePassCommand< NCustomRender::CNormalModelRenderProjCommandMP1 >(GetNode(), projection, position, forward, used);
  state.AddUnsortedCommand< NCustomRender::CNormalModelRenderProjCommandMP1 >(GetNode(), projection, position, forward, used);
}

void CModelSceneNodeProxyMP1::QueueRenderDefault_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedCommand< NCustomRender::CNormalModelRenderCommandMP1 >(GetNode(), used);
}

void CModelSceneNodeProxyMP1::QueueRenderDefault_SortedWithProj(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& position, const CVector3f& forward, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedCommand< NCustomRender::CNormalModelRenderProjCommandMP1 >(GetNode(), projection, position, forward, used);
}

void CModelSceneNodeProxyMP1::QueueRenderThermal(CGameRenderCommandState& state, const SModelThermalParams& params, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedThermalCommand< NCustomRender::CThermalModelRenderCommandMP1 >(GetNode(), params, used);
  state.AddDepthSortedThermalCommand< NCustomRender::CThermalModelRenderCommandMP1 >(GetNode(), params, used);
}

void CModelSceneNodeProxyMP1::QueueRenderXRay(CGameRenderCommandState& state, const CColor4f& color) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CXRayModelRenderCommandMP1 >(GetNode(), color);
  state.AddDepthSortedCommand< NCustomRender::CXRayModelRenderCommandMP1 >(GetNode(), color);
}

void CModelSceneNodeProxyMP1::QueueRenderAshy(CGameRenderCommandState& state, const CColor4f& color, const float amount, const CVector3f& position, const bool x, const NCustomRender::EAshType type) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CAshyModelRenderCommandMP1 >(GetNode(), color, amount, position, x, type);
  state.AddDepthSortedCommand< NCustomRender::CAshyModelRenderCommandMP1 >(GetNode(), color, amount, position, x, type);
}

void CModelSceneNodeProxyMP1::QueueRenderIcy(CGameRenderCommandState& state, const CVector3f& position, const float a, const float b) {
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthPrePassCommand< NCustomRender::CIcyModelRenderCommandMP1 >(GetNode(), position, a, b);
  state.AddUnsortedCommand< NCustomRender::CIcyModelRenderCommandMP1 >(GetNode(), position, a, b);
}

void CModelSceneNodeProxyMP1::QueueRenderSolid(CGameRenderCommandState& state, const CModelFlagsMPT& flags, bool unsortedOnly) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CSolidModelRenderCommandMP1 >(GetNode(), used);
  if (!unsortedOnly) {
    state.AddDepthSortedCommand< NCustomRender::CSolidModelRenderCommandMP1 >(GetNode(), used);
  }
}

void CModelSceneNodeProxyMP1::QueueRenderPauseScreenModel(CGameRenderCommandState& state, const CModelFlagsMPT& alpha, const CModelFlagsMPT& additive) {
  state.AddPauseScreenModelCommand< NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1 >(GetNode(), alpha, additive);
}

void CModelSceneNodeProxyMP1::QueueRenderSilhouette(CGameRenderCommandState& state, NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags) {
  state.AddSilhouetteCommand< NCustomRender::CSilhouetteRenderCommandMP1 >(GetNode(), type, flags, 0.f);
}

void CModelSceneNodeProxyMP1::QueueRenderSilhouette(CGameRenderCommandState& state, NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags, const float width) {
  state.AddSilhouetteCommand< NCustomRender::CSilhouetteRenderCommandMP1 >(GetNode(), type, flags, width);
}

void CModelSceneNodeProxyMP1::QueueRenderDecal_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags()).DepthCompareUpdate(true, false);
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedDecalCommand< NCustomRender::CNormalModelRenderCommandMP1 >(GetNode(), used);
}

void CModelSceneNodeProxyMP1::QueueRenderDecal_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags()).DepthCompareUpdate(true, false);
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedDecalCommand< NCustomRender::CNormalModelRenderCommandMP1 >(GetNode(), used);
}

void CModelSceneNodeProxyMP1::ClearAnimUvCommands() {
  mHasAnimUv = false;
  mAnimUvRate.reset();
  mAnimUvTime.reset();
  mAnimUvRateFlag = TDataSourceDirtyFlags();
  mAnimUvTimeFlag = TDataSourceDirtyFlags();
}

void CModelSceneNodeProxyMP1::SetAnimUvTime(float time) {
  if (const rstl::strong_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvTimeCommand > command = mAnimUvTime.lock();
      command.get() != nullptr) {
    command->mValue = time;
    SignalDataSourceUpdate(mAnimUvTimeFlag);
  }
}

void CModelSceneNodeProxyMP1::SetAnimUvRate(float rate) {
  if (const rstl::strong_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand > command = mAnimUvRate.lock();
      command.get() != nullptr) {
    command->mValue = rate;
    SignalDataSourceUpdate(mAnimUvRateFlag);
  }
}
