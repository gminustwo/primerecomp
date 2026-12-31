#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"
#include "Kyoto/Graphics/CSkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelRenderCommandsMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeDataMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeMP1.hpp"
#include "MetroidPrime/SGunRenderParams.hpp"
#include "rstl/auto_ptr.hpp"

CSkinnedModelSceneNodeProxyMP1* CSkinnedModelSceneNodeProxyMP1::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& createData,
    const CTransform4f& xf, bool active, ESkinningType skinning,
    NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace) {
  typedef CTemplatedRenderSceneNodeBuilder< CSkinnedModelSceneNodeMP1, CModelSceneNodeCreateData, CSkinnedModelSceneNodeDataMP1 > TBuilder;
  const CToken token = createData.mStore->GetObj(NModelFormat::build_skinned_model_tag(createData.mModel, createData.mArea));
  const bool sorted = NRenderSceneNodeProxyUtil::get_skinned_model_has_sorted_meshes(token);
  rstl::ncrc_ptr< CSkinnedModelSceneNodeDataMP1 > data = rstl::make_ncrc_ptr< CSkinnedModelSceneNodeDataMP1 >();
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  TToken< CRenderSkinnedModel > model(createData.mStore->GetObj(NModelFormat::build_skinned_model_tag(createData.mModel, createData.mArea)));
  return new CSkinnedModelSceneNodeProxyMP1(scene, builder, createData, data, xf, rstl::move(model), active, skinning, sorted,
                 createData.mModel, boundsSpace);
}

CSkinnedModelSceneNodeProxyMP1::~CSkinnedModelSceneNodeProxyMP1() {}

CSkinnedModelSceneNodeProxyMP1::CSkinnedModelSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const CModelSceneNodeCreateData& createData, const rstl::ncrc_ptr< CSkinnedModelSceneNodeDataMP1 >& data, const CTransform4f& xf,
    TToken< CRenderSkinnedModel >&& model, bool active, ESkinningType skinning, bool hasTransparentParts, const CObjectId& modelId,
    NSkinnedModelSceneNode::ERenderBoundsSpace boundsSpace)
: CSkinnedModelSceneNodeProxy(scene, builder, createData, data, xf, rstl::move(model), active, skinning, boundsSpace)
, x131_(false)
, mHasTransparentParts(hasTransparentParts)
, mFrame(uint(-1))
, mModelId(modelId)
, mSurfaceState(0) {}

void CSkinnedModelSceneNodeProxyMP1::QueueCamera(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& position, const CVector3f& forward) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CCameraCommandMP1 >(GetNode(), projection, position, forward);
}

void CSkinnedModelSceneNodeProxyMP1::RequestPreRenderIfFirstCommand(CGameRenderCommandState& state) {
  if (mFrame != state.GetFrameCount()) {
    mFrame = state.GetFrameCount();
    state.AddPreRenderHandle(GetNode());
  }
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderDefault_Unsorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CNormalModelRenderCommandMP1 >(GetNode(), used, true);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderDefault_UnsortedWithProj(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& position, const CVector3f& forward, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthPrePassCommand< NCustomRender::CNormalModelRenderProjCommandMP1 >(GetNode(), projection, position, forward, used);
  state.AddUnsortedCommand< NCustomRender::CNormalModelRenderProjCommandMP1 >(GetNode(), projection, position, forward, used);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderHUD_FaceReflection(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& position, const CVector3f& forward, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  state.AddSamusFaceReflectionCommand< NCustomRender::CFaceReflectionRenderCommandMP1 >(GetNode(), projection, position, forward, used);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderDefault_Sorted(CGameRenderCommandState& state, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedCommand< NCustomRender::CNormalModelRenderCommandMP1 >(GetNode(), used);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderDefault_SortedWithProj(CGameRenderCommandState& state, const CMatrix4f& projection, const CVector3f& position, const CVector3f& forward, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthSortedCommand< NCustomRender::CNormalModelRenderProjCommandMP1 >(GetNode(), projection, position, forward, used);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderThermal(CGameRenderCommandState& state, const SModelThermalParams& params, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedThermalCommand< NCustomRender::CThermalModelRenderCommandMP1 >(GetNode(), params, used);
  state.AddDepthSortedThermalCommand< NCustomRender::CThermalModelRenderCommandMP1 >(GetNode(), params, used);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderXRay(CGameRenderCommandState& state, const CColor4f& color) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CXRayModelRenderCommandMP1 >(GetNode(), color);
  state.AddDepthSortedCommand< NCustomRender::CXRayModelRenderCommandMP1 >(GetNode(), color);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderAshy(CGameRenderCommandState& state, const CColor4f& color, const float amount, const CVector3f& position, const bool x, const NCustomRender::EAshType type) {
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CAshyModelRenderCommandMP1 >(GetNode(), color, amount, position, x, type);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderIcy(CGameRenderCommandState& state, const CVector3f& position, const float a, const float b) {
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthPrePassCommand< NCustomRender::CIcyModelRenderCommandMP1 >(GetNode(), position, a, b);
  state.AddUnsortedCommand< NCustomRender::CIcyModelRenderCommandMP1 >(GetNode(), position, a, b);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderSolid(CGameRenderCommandState& state, const CModelFlagsMPT& flags, bool unsortedOnly) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddUnsortedCommand< NCustomRender::CSolidModelRenderCommandMP1 >(GetNode(), used);
  if (!unsortedOnly) {
    state.AddDepthSortedCommand< NCustomRender::CSolidModelRenderCommandMP1 >(GetNode(), used);
  }
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderPauseScreenModel(CGameRenderCommandState& state, const CModelFlagsMPT& alpha, const CModelFlagsMPT& additive) {
  state.AddPauseScreenModelCommand< NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1 >(GetNode(), alpha, additive);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderGun(CGameRenderCommandState& state, const SGunRenderParams& params, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthPrePassCommand< NCustomRender::CGunRenderCommandMP1 >(GetNode(), params, used);
  state.AddUnsortedCommand< NCustomRender::CGunRenderCommandMP1 >(GetNode(), params, used);
  state.AddDepthSortedCommand< NCustomRender::CGunRenderCommandMP1 >(GetNode(), params, used);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderGunThermal(CGameRenderCommandState& state, const SGunRenderParams& params, const CModelFlagsMPT& flags) {
  const CModelFlagsMPT used = flags.WithOtherFlags(state.GetOverrideFlags());
  SModelThermalParams thermal =
      params.mHologram ? SModelThermalParams::DefaultOverride() : SModelThermalParams::DefaultOriginal();
  thermal.xc_ = params.mClipPlane;
  RequestPreRenderIfFirstCommand(state);
  state.AddDepthPrePassCommand< NCustomRender::CThermalModelRenderCommandMP1 >(GetNode(), thermal, used);
  state.AddUnsortedThermalCommand< NCustomRender::CThermalModelRenderCommandMP1 >(GetNode(), thermal, used);
  state.AddDepthSortedThermalCommand< NCustomRender::CThermalModelRenderCommandMP1 >(GetNode(), thermal, used);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderSilhouette(CGameRenderCommandState& state, NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags) {
  state.AddSilhouetteCommand< NCustomRender::CSilhouetteRenderCommandMP1 >(GetNode(), type, flags, 0.f);
}

void CSkinnedModelSceneNodeProxyMP1::QueueRenderSilhouette(CGameRenderCommandState& state, NRenderSilhouette::ESilhouetteType type, const CModelFlagsMPT& flags, const float width) {
  state.AddSilhouetteCommand< NCustomRender::CSilhouetteRenderCommandMP1 >(GetNode(), type, flags, width);
}

void CSkinnedModelSceneNodeProxyMP1::RequestSurfaceData(NModelSurfaceDataMPT::EGenerationState state) {
  mSurfaceState = static_cast< signed char >(state);
}

void CSkinnedModelSceneNodeProxyMP1::PushTransferData() {
  CSkinnedModelSceneNodeProxy::PushTransferData();
  CSkinnedModelSceneNodeDataMP1& data = static_cast< CSkinnedModelSceneNodeDataMP1& >(*GetSharedData());
  data.xdc_ = x131_;
  data.mProbePosition = mProbePosition;
  data.mSurfaceState = mSurfaceState;
  mSurfaceData = data.mSurfaceData;
  x131_ = false;
}

rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT >& CSkinnedModelSceneNodeProxyMP1::SurfaceData() { return mSurfaceData; }

void CSkinnedModelSceneNodeProxyMP1::SetLightProbeEvaluationWorldPosition(const rstl::optional_object< CVector3f >& pos) {
  mProbePosition = pos;
}
