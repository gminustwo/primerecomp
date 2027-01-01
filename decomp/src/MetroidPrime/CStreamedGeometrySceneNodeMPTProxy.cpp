#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CStreamedGeometryRenderCommandsMPT.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPT.hpp"

using namespace NCustomRender;

CStreamedGeometrySceneNodeMPTData::CStreamedGeometrySceneNodeMPTData() : x78_(false) {}

CStreamedGeometrySceneNodeMPTProxy::~CStreamedGeometrySceneNodeMPTProxy() {}

CStreamedGeometrySceneNodeMPTProxy*
CStreamedGeometrySceneNodeMPTProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const char* name,
                                          const CTransform4f& xf, bool visible, ESortType sortType) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene<
      CStreamedGeometrySceneNodeMPT, CStreamedGeometrySceneNodeCreateData, CStreamedGeometrySceneNodeMPTData >
      TBuilder;
  const rstl::ncrc_ptr< CStreamedGeometrySceneNodeMPTData > data =
      rstl::make_ncrc_ptr< CStreamedGeometrySceneNodeMPTData >();
  const CRenderSceneNodeCreateData createData(name);
  const rstl::auto_ptr< ISceneNodeBuilder > builder(
      new TBuilder(CStreamedGeometrySceneNodeCreateData(createData), data));
  return new CStreamedGeometrySceneNodeMPTProxy(scene, builder, data, xf, visible, sortType);
}

void CStreamedGeometrySceneNodeMPTProxy::AddVertex(const CVector3f& position, const CVector2f& uv,
                                                   const CColor4f& color) {
  if (mSortType < kST_DepthSorted) {
    CStreamedGeometrySceneNodeProxy::AddVertex(position, uv, color);
  } else {
    mVertices.emplace_back(position, uv, color);
  }
}

void CStreamedGeometrySceneNodeMPTProxy::EndDrawRequest(CGameRenderCommandState& state, const int stage,
                                                        EUseFrameBufferTextureOverride useFrameBuffer,
                                                        EUseDamageTintMaterial useDamageTint) {
  CStreamedGeometrySceneNodeProxy::EndDrawRequest();
  if (mSortType < kST_DepthSorted) {
    return;
  }
  uint request = mDrawRequests.size() - 1;
  mDrawRequests[request].mRequestedBy = 1;
  const bool frameBufferTexture = useFrameBuffer == kUFBTO_Yes;
  const bool damageTint = useDamageTint == kUDTM_Yes;
  switch (mSortType) {
  case kST_DepthSorted:
    state.AddDepthSortedCommand< CStreamedGeometryPriorityRenderCommandMPT >(GetNode(), stage, request,
                                                                             frameBufferTexture, damageTint);
    break;
  case kST_DepthSortedThermal:
    state.AddDepthSortedThermalCommand< CStreamedGeometryPriorityRenderCommandMPT >(GetNode(), stage, request,
                                                                                    frameBufferTexture, damageTint);
    break;
  case kST_PrioritySorted:
    state.AddPrioritySortedCommand< CStreamedGeometryPriorityRenderCommandMPT >(GetNode(), stage, request,
                                                                                frameBufferTexture, damageTint);
    break;
  case kST_PostGUI:
    state.AddPostGUICommand< CStreamedGeometryPriorityRenderCommandMPT >(GetNode(), stage, request,
                                                                         frameBufferTexture, damageTint);
    break;
  default:
    break;
  }
}

void CStreamedGeometrySceneNodeMPTProxy::EndDrawRequest() {}

void CStreamedGeometrySceneNodeMPTProxy::RequestFullScreenFrameCapture(CGameRenderCommandState& state,
                                                                       const int stage) {
  const CStreamedGeometryFrameCaptureRenderCommandMPT::ECaptureCommandType type =
      CStreamedGeometryFrameCaptureRenderCommandMPT::kCCT_Capture;
  state.AddPrioritySortedCommand< CStreamedGeometryFrameCaptureRenderCommandMPT >(GetNode(), stage, type);
}

void CStreamedGeometrySceneNodeMPTProxy::RequestReleaseFrameCapture(CGameRenderCommandState& state,
                                                                    const int stage) {
  const CStreamedGeometryFrameCaptureRenderCommandMPT::ECaptureCommandType type =
      CStreamedGeometryFrameCaptureRenderCommandMPT::kCCT_Release;
  state.AddPrioritySortedCommand< CStreamedGeometryFrameCaptureRenderCommandMPT >(GetNode(), stage, type);
}

void CStreamedGeometrySceneNodeMPTProxy::RequestFullScreenBlur(CGameRenderCommandState& state, const int stage,
                                                               const float amount) {
  state.AddPrioritySortedCommand< CStreamedGeometryBlurFrameRenderCommandMPT >(GetNode(), stage, amount);
}

void CStreamedGeometrySceneNodeMPTProxy::RequestFullScreenInterference(CGameRenderCommandState& state,
                                                                       const int stage, const float strength,
                                                                       const CObjectTag& barTexture,
                                                                       const CObjectTag& cloudTexture) {
  state.AddPrioritySortedCommand< CStreamedGeometryInterferenceRenderCommandMPT >(
      GetNode(), stage, strength, mNormalizedRandom, mTime,
      CStreamedGeometryInterferenceRenderCommandMPT::kRM_FullScreen, barTexture, cloudTexture);
}

void CStreamedGeometrySceneNodeMPTProxy::RequestPauseScreenInterference(CGameRenderCommandState& state,
                                                                        const int stage, const float strength,
                                                                        const CObjectTag& barTexture,
                                                                        const CObjectTag& cloudTexture) {
  state.AddPrioritySortedCommand< CStreamedGeometryInterferenceRenderCommandMPT >(
      GetNode(), stage, strength, mNormalizedRandom, mTime,
      CStreamedGeometryInterferenceRenderCommandMPT::kRM_PauseScreen, barTexture, cloudTexture);
}

void CStreamedGeometrySceneNodeMPTProxy::RequestPlayerDeathEffect(CGameRenderCommandState& state, const int stage,
                                                                  const float strength) {
  state.AddPostGUICommand< CStreamedGeometryPlayerDeathRenderCommandMPT >(GetNode(), stage, strength);
}

void CStreamedGeometrySceneNodeMPTProxy::SetNormalizedRandom(float random) { mNormalizedRandom = random; }

void CStreamedGeometrySceneNodeMPTProxy::SetSortType(ESortType type) {
  if (mDrawRequests.empty()) {
    mSortType = type;
  }
}

CStreamedGeometrySceneNodeMPTProxy::CStreamedGeometrySceneNodeMPTProxy(
    const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
    const rstl::ncrc_ptr< CStreamedGeometrySceneNodeMPTData >& data, const CTransform4f& xf, bool visible,
    const ESortType& sortType)
: CStreamedGeometrySceneNodeProxy(scene, builder, data, xf, visible, kDS_Sort1)
, mSortType(sortType)
, mNormalizedRandom(0.f)
, mTime(0.f) {}
