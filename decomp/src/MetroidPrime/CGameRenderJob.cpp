#include "MetroidPrime/CGameRenderJob.hpp"

#include "Kyoto/Graphics/CBakedLightingContextSceneNode.hpp"
#include "Kyoto/Graphics/CBakedLightingFrameDataCache.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CDrawState.hpp"
#include "Kyoto/Graphics/CDynamicResolutionContextSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // for the checker: what the console's context has
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CLightGatherLightingData.hpp"
#include "Kyoto/Graphics/CLightShaftsContextSceneNode.hpp"
#include "Kyoto/Graphics/CMeshDrawFilter.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CReflectionProbeManager.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CRenderManager.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneDecalManager.hpp"
#include "Kyoto/Graphics/CSceneLightCache.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/CSceneVertexBlendManager.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/CShadowDecalManager.hpp"
#include "Kyoto/Graphics/CTerrainClutterManager.hpp"
#include "Kyoto/Graphics/CTonemapContextSceneNode.hpp"
#include "Kyoto/Graphics/CVertexBlendContextSceneNode.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NGraphicsFormatConversion.hpp"
#include "Kyoto/Graphics/NModelLod.hpp"
#include "Kyoto/Graphics/NReflectionProbeUtil.hpp"
#include "Kyoto/Graphics/NRenderColorAccessibility.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CSSAOContextSceneNode.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/Graphics/TextureUtil.hpp"
#include "Kyoto/Materials/CDepthFxMaterialData.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/NMaterialFogParams.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Materials/NMaterialTextureReduce.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/NPostFX.hpp"
#include "rstl/new.hpp"
#include "rstl/pair.hpp"
#include "Reprimed.hpp"

const CGameRenderJob::TClearFlags CGameRenderJob::skDefaultClearFlags(uchar(7)); // all three

namespace {
const SGameRenderDepthRanges skDefaultDepthRanges = {{0.0390625f, 1.0f, 0.9609375f}, {0.0f, 0.0390625f, 0.0390625f}};

constexpr CColor4f skWhite(1.0f, 1.0f, 1.0f, 1.0f);

typedef TMaterialInstanceData_TypedSingle< CDepthFxSceneMaterialData > TDepthFxMaterial;
typedef TMaterialInstanceData_TypedSingle< CMaterialColorData > TColorMaterial;
typedef TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > TTextureMaterial;

// The numbers and letters of the messages; the names are guesses.
typedef TRenderJobMsg1< 0, CGameRenderJob::ERenderGroupPass, 'CHRG' > TRenderGroupPassMsg;
typedef TRenderJobMsg1< 1, CColor4f, 'CHCC' > TClearColorMsg;
typedef TRenderJobMsg1< 2, CGameRenderJob::TClearFlags, 'CHCF' > TClearFlagsMsg;
typedef TRenderJobMsg1< 3, rstl::pair< CGameRenderJob::TFlags, bool >, 'CHFL' > TFlagsMsg;
typedef TRenderJobMsg1< 4, SScissorTestState, 'CHSS' > TScissorMsg;
typedef TRenderJobMsg1< 6, NFXAA::EQuality, 'FXAA' > TFxaaQualityMsg;
typedef TRenderJobMsg1< 11, CColor4f, 'DFBC' > TDrawFrameBufferCopyMsg;
typedef TRenderJobMsg1< 12, rstl::pair< uchar, uchar >, 'GPID' > TCurrentGroupIdMsg;

enum { kMsg_RenderFxaa = 5, kMsg_CopyFrameBuffer = 10 };

inline CColor4f GetDefaultBacklight() {
  return CColor4f(NRenderDebugDefaults::skBacklightBack, NRenderDebugDefaults::skBacklightTop, 0.0f, 0.0f);
}

// Whether the lighting that counts has something to read it from.
inline bool has_baked_lighting(const CScene& scene) {
  if (!NRenderDebugDefaults::skEnableBakedLighting) {
    return false;
  }
  bool found = false;
  if (const auto* const nodes = scene.GetContextNodes(8)) {
    for (const CContextSceneNode* node = nodes->first(); node != nullptr; node = nodes->next(*node)) {
      if (!found && node->IsActive()) {
        found = static_cast< const CBakedLightingContextSceneNode* >(node)->GetStorage() != nullptr;
      }
    }
  }
  return found;
}

inline CRenderJobMsg BuildEmptyMsg(int msg) { return CRenderJobMsg(msg, rstl::rc_ptr< IRenderJobMsgData >()); }
} // namespace

float CGameRenderJob::sLastGameRenderTimeMS;

CGameRenderJob::CGameRenderJob(const SGameRenderDepthRanges* depthRanges)
: mContentColor(SScalableTextureDesc::RenderTarget())
, mDepthOnlyFrameBuffer(CGraphicsUtil::BuildEmptyFrameBuffer())
, mPass(kRGP_Game)
, mPostFX(NEW CRenderPass_PostFX())
, mFxaaQuality(NFXAA::EQuality(0))
, mDepthCopy(SScalableTextureDesc::RenderTarget())
, mRadianceBuffers()
, mLightGather(NEW CRenderPass_LightGather())
, mDeferred(NEW CRenderPass_Deferred())
, mDepthFxMaterial(rstl::make_ncrc_ptr< TDepthFxMaterial >(TDepthFxMaterial::SInPlace(), skUnknownMaterialId,
                                                           TMaterialFlags(), rstl::ncrc_ptr< CGraphicsTextureToken >(),
                                                           rstl::ncrc_ptr< CGraphicsTextureToken >()))
, x668_(SScalableTextureDesc::RenderTarget())
, x8e0_(SScalableTextureDesc::RenderTarget())
, mDepthRanges(depthRanges != nullptr ? *depthRanges : skDefaultDepthRanges)
, mClearColor(0.0f, 0.0f, 0.0f, 0.0f)
, mClearFlags(uchar(7))
, mScissor(SScissorTestState::Disabled())
, mTechnique(EMaterialTechnique(4)) {}

CGameRenderJob::~CGameRenderJob() {}

CRenderJobMsg CGameRenderJob::MakeChangeRenderGroupPassMsg(ERenderGroupPass pass) {
  return TRenderGroupPassMsg::Build(pass);
}

CRenderJobMsg CGameRenderJob::MakeChangeClearColorMsg(const CColor4f& color) { return TClearColorMsg::Build(color); }

CRenderJobMsg CGameRenderJob::MakeChangeDefaultClearFlagsMsg(TClearFlags flags) { return TClearFlagsMsg::Build(flags); }

CRenderJobMsg CGameRenderJob::MakeChangeFlagsMsg(TFlags flags, bool on) {
  return TFlagsMsg::Build(rstl::pair< TFlags, bool >(flags, on));
}

CRenderJobMsg CGameRenderJob::MakeChangeScissorStateMsg(const SScissorTestState& scissor) {
  return TScissorMsg::Build(scissor);
}

CRenderJobMsg CGameRenderJob::MakeRenderFxaaMsg() { return BuildEmptyMsg(kMsg_RenderFxaa); }

CRenderJobMsg CGameRenderJob::MakeCaptureColorContentMsg(const CScreenShotCaptureParams&) { return CRenderJobMsg(); }

CRenderJobMsg CGameRenderJob::MakeCaptureDepthContentMsg(const CScreenShotCaptureParams&) { return CRenderJobMsg(); }

CRenderJobMsg CGameRenderJob::MakeCaptureReflectionProbeMsg(SReflectionProbeCaptureParams&&) { return CRenderJobMsg(); }

CRenderJobMsg CGameRenderJob::MakeCaptureLightingMsg(SLightingCaptureParams&&) { return CRenderJobMsg(); }

CRenderJobMsg CGameRenderJob::MakeSetFxaaParamsMsg(NFXAA::EQuality quality) { return TFxaaQualityMsg::Build(quality); }

CRenderJobMsg CGameRenderJob::MakeCopyFrameBufferMsg() { return BuildEmptyMsg(kMsg_CopyFrameBuffer); }

CRenderJobMsg CGameRenderJob::MakeDrawFrameBufferCopyMsg(const CColor4f& color) {
  return TDrawFrameBufferCopyMsg::Build(color);
}

CRenderJobMsg CGameRenderJob::MakeCurrentGroupIdMsg(uchar zone, uchar room) {
  return TCurrentGroupIdMsg::Build(rstl::pair< uchar, uchar >(zone, room));
}

void CGameRenderJob::Execute(CRenderManager& manager, CScene* scene) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  if (scene == nullptr) {
    return;
  }
  context.SystemValues().SetAbsoluteModularTime(scene->GetModularSimulationTime());
  switch (mPass) {
  case kRGP_Game:
    RenderGamePass(*scene, context, mClearFlags, manager);
    break;
  case kRGP_SpecialGroup: {
    const CScopedDepthRangeResetter depthRange(context, mDepthRanges.mGui.mMin, mDepthRanges.mGui.mMax);
    RenderSpecialGroupPass(*scene, context, TClearFlags(), 5);
    break;
  }
  case kRGP_HUD:
    RenderHUDPass(*scene, context, TClearFlags());
    break;
  }
}

void CGameRenderJob::RenderGamePass(CScene& scene, CGraphicsDeviceContext& context, TClearFlags clearFlags,
                                    CRenderManager& manager) {
  const CScopedDepthRangeResetter depthRange(context, mDepthRanges.mWorld.mMin, mDepthRanges.mWorld.mMax);
  scene.LightCache().SetHasBakedLightingData(has_baked_lighting(scene));

  const TFrameBuffer content = NRenderTargets::get_content_frame_buffer();
  rstl::ncrc_ptr< CGraphicsTextureToken > depth = content->GetDepthAttachment();
  CScalableRenderTargetTexture scaledDepth(depth, SScalableTextureDesc::RenderTarget());
  if (const CContextSceneNode* const node = scene.GetFirstActiveContextNodeByListId(15)) {
    mDynamicResolution.SetDesc(static_cast< const CDynamicResolutionContextSceneNode* >(node)->GetDesc());
  }
  mDynamicResolution.Update(manager.Timer(), PORT_TIME_STEP);
  const float scale = mDynamicResolution.GetResolutionScale();
  if (!close_enough(scale, 1.0f)) {
    const uint height = (uint(CMath::CeilingF(CMath::SqrtF(scale) * float(depth->GetHeight()))) + 3) & ~3u;
    const uint width = (uint(float(height) * (16.0f / 9.0f)) + 3) & ~3u;
    scaledDepth.InitializeScaledTexture(SScalableTextureDim(width, height, 1, 1), &depth);
  }
  const TFrameBuffer hdr = ResolveContentFrameBuffer(depth, GetHDRTextureFormat());
  RenderPrimaryPass(scene, context, hdr, content, clearFlags);
  sLastGameRenderTimeMS = manager.Timer().GetAverageTime(0.0f);
}

CGameRenderJob::TClearFlags CGameRenderJob::GetMainRenderClearFlags(const CScene&) const { return mClearFlags; }

float CGameRenderJob::GetMinGuiDepthRange() const { return mDepthRanges.mGui.mMin; }

float CGameRenderJob::GetMaxGuiDepthRange() const { return mDepthRanges.mGui.mMax; }

void CGameRenderJob::RenderHUDPass(CScene& scene, CGraphicsDeviceContext& context, TClearFlags clearFlags) {
  const CScopedDepthRangeResetter depthRange(context, mDepthRanges.mGui.mMin, mDepthRanges.mGui.mMax);
  const TFrameBuffer content = NRenderTargets::get_content_frame_buffer();
  RenderHUD(scene, context, content, clearFlags);
}

void CGameRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  switch (msg.GetMsg()) {
  case 0:
    mPass = TRenderGroupPassMsg::Get(msg);
    break;
  case 1:
    mClearColor = TClearColorMsg::Get(msg);
    break;
  case 2:
    mClearFlags = TClearFlagsMsg::Get(msg);
    break;
  case 3: {
    const rstl::pair< TFlags, bool >& change = TFlagsMsg::Get(msg);
    if (change.second) {
      mFlags = TFlags(uchar(mFlags.GetBits() | change.first.GetBits()));
    } else {
      mFlags = TFlags(uchar(mFlags.GetBits() & ~change.first.GetBits()));
    }
    break;
  }
  case 4:
    mScissor = TScissorMsg::Get(msg);
    break;
  case kMsg_RenderFxaa:
    RenderFXAA(CGraphicsServerDevice::DefaultContext(), mFxaaQuality);
    break;
  case 6:
    mFxaaQuality = TFxaaQualityMsg::Get(msg);
    break;
  case kMsg_CopyFrameBuffer:
    CopyFrameBuffer();
    break;
  case 11:
    DrawFrameBufferCopy(TDrawFrameBufferCopyMsg::Get(msg));
    break;
  case 12: {
    const rstl::pair< uchar, uchar >& ids = TCurrentGroupIdMsg::Get(msg);
    mZone = ids.first;
    mRoom = ids.second;
    break;
  }
  }
}

void CGameRenderJob::RenderFXAA(CGraphicsDeviceContext& context, NFXAA::EQuality quality) {
  if (!NRenderDebugDefaults::skEnableFXAA) {
    return;
  }
  if (CGraphicsServerDevice::GetHardwareMode() == 0 && !NRenderDebugDefaults::skEnableFXAAInHandheld) {
    return;
  }
  if (mFXAA.get() == nullptr) {
    mFXAA.reset(NEW CRenderPass_FXAA());
  }
  const TFrameBuffer content = NRenderTargets::get_content_frame_buffer();
  const uint width = content->GetColorAttachment(0)->GetWidth();
  const uint height = content->GetColorAttachment(0)->GetHeight();
  const ETextureFormat format = content->GetColorAttachment(0)->GetFormat();
  const rstl::ncrc_ptr< CGraphicsTextureToken > luma =
      NRenderTargets::alloc_target_texture_2D(NRenderTargets::SAllocRequest(
          NRenderTargets::SAllocDim::FullResolution(1), NRenderTargets::SAllocDim(width, height, 1), ETextureFormat(0),
          ETextureFilter(1), NRenderTargets::kAR_0));
  const rstl::ncrc_ptr< CGraphicsTextureToken > color =
      NRenderTargets::alloc_target_texture_2D(NRenderTargets::SAllocRequest(
          NRenderTargets::SAllocDim::FullResolution(1), NRenderTargets::SAllocDim(width, height, 1), format,
          ETextureFilter(1), NRenderTargets::kAR_0));
  mFXAA->Render(context, quality, mScissor, *content, luma, color);
}

void CGameRenderJob::CopyFrameBuffer() {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  if (context.GetBoundFrameBuffer() == nullptr) {
    context.BindFrameBuffer(*NRenderTargets::get_main_frame_buffer());
  }
  const rstl::ncrc_ptr< CGraphicsTextureToken > color = context.GetBoundFrameBuffer()->GetColorAttachment(0);
  const uint width = color->GetWidth();
  const uint height = color->GetHeight();
  const ETextureFormat format = color->GetFormat();
  if (mFrameCopy.get() == nullptr ||
      NTextureUtil::size_and_format_match_2D(*color, mFrameCopy->GetFormat(), mFrameCopy->GetWidth(),
                                             mFrameCopy->GetHeight())) {
    mFrameCopy = CGraphicsUtil::BuildTextureForRenderTarget(width, height, format);
  }
  context.CopyTexture(*color, 0, 0, *mFrameCopy, 0, 0);
}

float CGameRenderJob::GetLastFrameTimeMS() { return sLastGameRenderTimeMS; }

float CGameRenderJob::GetMinWorldDepthRange() const { return mDepthRanges.mWorld.mMin; }

float CGameRenderJob::GetMaxWorldDepthRange() const { return mDepthRanges.mWorld.mMax; }

CGameRenderJob::TFrameBuffer
CGameRenderJob::ResolveContentFrameBuffer(const rstl::ncrc_ptr< CGraphicsTextureToken >& depth, ETextureFormat format) {
  if (!mContentColor.IsInitialized() || mContentColor.GetFormat() != format) {
    mContentColor.InitializeMaximumTexture(SScalableTextureDim(1600, 900, 1, 1), format);
  }
  rstl::ncrc_ptr< CGraphicsTextureToken > color;
  mContentColor.InitializeScaledTexture(SScalableTextureDim(depth->GetWidth(), depth->GetHeight(), 1, 1), &color);
  if (mContentFrameBuffer.get() == nullptr) {
    mContentFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  }
  mContentFrameBuffer->ReplaceAttachments(color, depth);
  return mContentFrameBuffer;
}

bool CGameRenderJob::UseBloom(const CScene& scene) const { return !scene.GetLightCache().IsFullBright(); }

const SBloomData* CGameRenderJob::GetBloomData(const CScene& scene) const {
  return UseBloom(scene) ? NPostFX::get_bloom_data(scene, 1) : nullptr;
}

ETextureFormat CGameRenderJob::GetHDRTextureFormat() const {
  return NRenderUtil::convert_hdr_content_format_to_texture_format(NRenderDebugDefaults::skHdrContentFormat);
}

void CGameRenderJob::BindCameraTransforms(CGraphicsTransformCache& cache, const CCameraSceneNode& camera) const {
  cache.BindProjectionState(camera.GetProjectionState());
  cache.BindRetroViewToWorld(camera.GetCameraToWorld());
}

void CGameRenderJob::BindDefaultGraphicsState(CGraphicsDeviceContext& context) const {
  CGraphicsState state;
  state.SetClearColor(mClearColor);
  context.BindExplicitState(state);
}

CSceneTonemapParams CGameRenderJob::SetupTonemapParams(CGraphicsDeviceContext& context, const CScene& scene) const {
  return SetupTonemapParams(context, NPostFX::get_tonemap_node(scene, 2));
}

void CGameRenderJob::RenderHUD(CScene&, CGraphicsDeviceContext&, const TFrameBuffer&, TClearFlags) {}

CSceneTonemapParams CGameRenderJob::SetupTonemapParams(CGraphicsDeviceContext& context,
                                                       const CTonemapContextSceneNode* node) const {
  CSceneTonemapParams params;
  if (const STonemapParams* const data = NPostFX::get_tonemap_data(node)) {
    params = CSceneTonemapParams(*data);
  }
  NTonemap::set_inverse_exposure_system_value(context, params, kEU_Static);
  return params;
}

bool CGameRenderJob::EnableDelayedSorting(const CScene& scene) const {
  return scene.GetFirstActiveContextNodeByListId(1) != nullptr;
}

bool CGameRenderJob::InitDepthBuffer(CScene& scene, CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                     TClearFlags clearFlags, CSceneRenderContext& renderContext,
                                     CSceneRenderQuery& query, const CCameraSceneNode&, IRenderZPassCustom* custom) {
  const TClearFlags depthFlags(uchar(clearFlags.GetBits() & 6));
  if (depthFlags.GetBits() != 0) {
    CGraphicsState state;
    state.SetClearDepth(1.0f);
    state.SetClearStencil(0);
    const NRenderUtil::CScopedGraphicsStateOverride stateOverride(
        context, state, NRenderUtil::CScopedGraphicsStateOverride::kBM_ExplicitState);
    context.BindFrameBuffer(target);
    context.ClearTarget(depthFlags);
    context.UnBindFrameBuffer();
  }
  const bool prepass = !mFlags.Has(kF_NoDepthPrepass) && NRenderDebugDefaults::skDepthPrePass == 1;
  if (prepass) {
    mDepthOnlyFrameBuffer->ReplaceAttachments(rstl::ncrc_ptr< CGraphicsTextureToken >(), target.GetDepthAttachment());
    context.BindFrameBuffer(*mDepthOnlyFrameBuffer);
    query.MeshDrawFilter().AppendInclusion(kMF_VertexBlend);
    if (custom == nullptr) {
      RenderZPass(scene, context, renderContext);
    } else {
      custom->RenderZPass(scene, context, renderContext);
    }
    query.MeshDrawFilter().RemoveInclusion(kMF_VertexBlend);
    context.UnBindFrameBuffer();
    mDepthOnlyFrameBuffer->ClearAttachments();
  }
  return prepass;
}

void CGameRenderJob::RenderOcclusionQueries(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                            const CCameraSceneNode& camera) {
  const rstl::memory_array< const NHardwareOcclusion::SQueryInfo > queries =
      renderContext.mBins.GetHardwareOcclusionQueries();
  if (queries.size() != 0) {
    BindCameraTransforms(context.TransformCache(), camera);
    NHardwareOcclusion::render_queries(context, mOcclusionQueries, queries);
    BindDefaultGraphicsState(context);
  }
}

void CGameRenderJob::RenderUnsorted(CScene& scene, CGraphicsDeviceContext& context,
                                    CSceneRenderContext& renderContext) {
  scene.RenderUnsorted(context, renderContext, mTechnique, nullptr);
}

void CGameRenderJob::RenderOpaqueDepthFx(CScene& scene, CGraphicsDeviceContext& context,
                                         CSceneRenderContext& renderContext) {
  renderContext.mBins.Sort(kSRS_DepthFxSorted).SortFarToNear();
  scene.RenderDepthFxSorted(context, renderContext, mTechnique);
}

void CGameRenderJob::FeedLastFrameAverageRadianceBackToGame(CGraphicsDeviceContext& context, CScene& scene) {
  const CGraphicsTextureToken* const smallest =
      mColorCopy.get() != nullptr ? NRenderUtil::get_smallest_color_copy_mip(*mColorCopy) : nullptr;
  if (smallest != nullptr) {
    if (!mRadianceBuffers.IsInit()) {
      mRadianceBuffers.InitForExpectedTexture(*smallest);
    }
    context.CopyTextureToBuffer(*smallest, *mRadianceBuffers.Acquire());
  }
  const rstl::ncrc_ptr< CGraphicsTextureBufferToken > last = mRadianceBuffers.RetrieveLastCompleted();
  CTonemapContextSceneNode* const node = NPostFX::tonemap_node(scene, 2);
  if (node == nullptr || last.get() == nullptr) {
    return;
  }
  STextureBufferMapping mapping;
  if (last->Map(context, CGraphicsTextureBufferToken::EMapType(0), mapping)) {
    const rstl::optional_object< CVector3f, false > radiance =
        NGraphicsFormatConversion::try_convert_float11_11_10_to_vector3f(*static_cast< const uint* >(mapping.mData));
    last->Unmap(context);
    if (radiance.valid()) {
      node->SetFrameAverageRadiance(CColor4f::FromVector3f(*radiance, 1.0f));
    }
  }
}

void CGameRenderJob::RenderDelayedSorted(CScene& scene, CGraphicsDeviceContext& context,
                                         CSceneRenderContext& renderContext) {
  if (renderContext.mBins.GetSort(kSRS_DelayedSorted).GetEntries().size() != 0) {
    renderContext.mBins.Sort(kSRS_DelayedSorted).SortFarToNear();
    scene.RenderDelayedSorted(context, renderContext, mTechnique);
  }
}

void CGameRenderJob::RenderZPass(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) {
  CGraphicsState noColor;
  noColor.SetColorMask(SColorMaskState::NoColorWrite(0xff));
  context.BindState(noColor);
  scene.RenderZPass(context, 0, renderContext);
  CGraphicsState fullColor;
  fullColor.SetColorMask(SColorMaskState::FullColorWrite(0xff));
  context.BindState(fullColor);
}

CGameRenderJob::SFogParamCache::SFogParamCache() : mWidth(0), mHeight(0) {}

bool CGameRenderJob::FogParametersNeedRedraw(const CSceneRenderContext& renderContext,
                                             const TFrameBuffer& target) const {
  const rstl::ncrc_ptr< CGraphicsTextureToken > color = target->GetColorAttachment(0);
  return renderContext.mBins.GetFlags().Has(NSceneRenderContext::EFlag(4)) || mFogCache.mWidth != color->GetWidth() ||
         mFogCache.mHeight != color->GetHeight() || !FogSourcesEqual(mFogCache, renderContext);
}

void CGameRenderJob::CacheFogParams(const CSceneRenderContext& renderContext, const TFrameBuffer& target) {
  const rstl::ncrc_ptr< CGraphicsTextureToken > color = target->GetColorAttachment(0);
  mFogCache.mWidth = short(color->GetWidth());
  mFogCache.mHeight = short(color->GetHeight());
  mFogCache.mNodes.clear();
  for (const SSceneRenderSortEntry& entry : renderContext.mBins.GetSort(kSRS_DepthFxSorted).GetEntries()) {
    mFogCache.mNodes.push_back(entry.mNode->GetId());
  }
}

bool CGameRenderJob::FogSourcesEqual(const SFogParamCache& cache, const CSceneRenderContext& renderContext) const {
  const CSceneRenderSort::TEntries& entries = renderContext.mBins.GetSort(kSRS_DepthFxSorted).GetEntries();
  if (entries.size() != cache.mNodes.size()) {
    return false;
  }
  for (int i = 0; i < entries.size(); ++i) {
    if (entries[i].mNode->GetId() != cache.mNodes[i]) {
      return false;
    }
  }
  return true;
}

void CGameRenderJob::RenderSpecialGroupPass(CScene& scene, CGraphicsDeviceContext& context, TClearFlags clearFlags,
                                            ushort list) {
  const CCameraSceneNode& cullCamera = *scene.GetCullCamera();
  BindCameraTransforms(context.TransformCache(), *scene.GetDrawCamera());
  BindDefaultGraphicsState(context);
  const TFrameBuffer content = NRenderTargets::get_content_frame_buffer();
  context.BindFrameBuffer(*content);
  if (clearFlags.GetBits() != 0) {
    context.ClearTarget(clearFlags);
  }
  {
    const CSceneRenderQuery query(cullCamera.GetFrustum());
    CSceneRenderContext renderContext(scene, cullCamera.GetCameraToWorld(), content->GetViewport(), nullptr, query,
                                      NModelLod::BuildParamsFromCameraAndViewport(cullCamera, content->GetViewport()),
                                      SetupTonemapParams(context, scene), CSceneRenderContext::kRP_Color,
                                      NSceneRenderContext::TFlags());
    const TColorMaterial intensity(skUnknownMaterialId, TMaterialFlags(), kMDI_BKGL, GetDefaultBacklight());
    const NRenderUtil::CScopedContextOverride intensityOverride(renderContext, &intensity,
                                                                NRenderUtil::CScopedContextOverride::kOM_Before);
    scene.PreRenderForContext(list, context, renderContext, nullptr);
    scene.RenderAll(context, renderContext, mTechnique);
  }
  context.UnBindFrameBuffer();
}

void CGameRenderJob::DrawFrameBufferCopy(const CColor4f& color) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  if (mFrameCopy.get() == nullptr) {
    return;
  }
  if (mFrameCopyMaterial.get() == nullptr) {
    mFrameCopyMaterial.reset(NMaterialSimpleTexture::build_texture_sample_mod_color_uniform_alpha_instance(
                                 rstl::ncrc_ptr< CGraphicsTextureToken >(), skWhite)
                                 .release());
  }
  if (context.GetBoundFrameBuffer() == nullptr) {
    context.BindFrameBuffer(*NRenderTargets::get_main_frame_buffer());
  }
  CGraphicsFrameBufferToken* const target = context.GetBoundFrameBuffer();
  CGraphicsState unused;
  const CGraphicsState previous = context.GetBoundState();
  const CGraphicsTransformCache transforms = context.TransformCache();
  const TTextureMaterial texture(
      skUnknownMaterialId, TMaterialFlags(), NMaterialSimpleTexture::get_texture_sample_data_id(), mFrameCopy,
      STextureUsageInfo(0, ETextureFilter(1), ETextureWrap(0), ETextureWrap(0), ETextureWrap(0), ETextureBorder(-1)));
  mFrameCopyMaterial->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), color);
  const CMaterialInstance material({&texture, mFrameCopyMaterial.get()});
  CRender2D::BindState(context, kBM_Alpha);
  CRender2D::SetupTransforms(context.TransformCache());
  CRender2D::DrawFullTarget_Transformed(context, *context.GetBoundFrameBuffer(), material);
  context.TransformCache() = transforms;
  context.BindState(previous);
  context.BindFrameBuffer(*target);
}

// How the ambient light is darkened in corners, if it is at all.
static inline const SSSAOData* GetObscuranceData(const CScene& scene) {
  if (NRenderDebugDefaults::skAllowSAO &&
      (CGraphicsServerDevice::GetHardwareMode() == NHardwareContext::kM_Console ||
       NRenderDebugDefaults::skAllowSAOInHandheld)) {
    if (const CContextSceneNode* const node = scene.GetFirstActiveContextNodeByListId(3)) {
      return &static_cast< const CSSAOContextSceneNode* >(node)->GetSSAOData();
    }
  }
  return nullptr;
}

void CGameRenderJob::RenderPrimaryPass(CScene& scene, CGraphicsDeviceContext& context, const TFrameBuffer& hdr,
                                       const TFrameBuffer& content, TClearFlags clearFlags) {
  const CCameraSceneNode& cullCamera = *scene.GetCullCamera();
  const CCameraSceneNode& drawCamera = *scene.GetDrawCamera();
  BindCameraTransforms(context.TransformCache(), drawCamera);
  BindDefaultGraphicsState(context);

  CSceneRenderQuery query;
  query.SetFrustum(cullCamera.GetFrustum());
  query.SetDrawFilter(CDrawFilter::MakeExclude(TDrawFlags(uchar(1 << 2))));
  const CTonemapContextSceneNode* const tonemap = NPostFX::get_tonemap_node(scene, 2);
  const bool autoExposure = tonemap != nullptr && tonemap->GetEnableAutoExposure();
  const bool deferred = NRenderDebugDefaults::skEnableDeferredRenderer; // it isn't
  CSceneRenderContext renderContext(scene, cullCamera.GetCameraToWorld(), hdr->GetViewport(), nullptr, query,
                                    NModelLod::BuildParamsFromCameraAndViewport(cullCamera, hdr->GetViewport()),
                                    SetupTonemapParams(context, tonemap),
                                    deferred ? CSceneRenderContext::kRP_1 : CSceneRenderContext::kRP_Color,
                                    NSceneRenderContext::TFlags(1 << NSceneRenderContext::kF_Jobs));
  const TColorMaterial intensity(skUnknownMaterialId, TMaterialFlags(), kMDI_BKGL, GetDefaultBacklight());
  const NRenderUtil::CScopedContextOverride intensityOverride(renderContext, &intensity,
                                                              NRenderUtil::CScopedContextOverride::kOM_Before);
  renderContext.mBins.Flags().Set(NSceneRenderContext::kF_DelayedSorting, EnableDelayedSorting(scene));
  if (autoExposure) {
    renderContext.mBins.Flags().Set(NSceneRenderContext::kF_ReadsColor, true);
  }
  NReflectionProbeUtil::SReflectionProbeOverride probeOverride;
  NReflectionProbeUtil::resolve(probeOverride, scene.ReflectionProbeManager(), context, renderContext,
                                cullCamera.GetCameraToWorld().GetTranslation());
  NRenderUtil::CScopedFrameBufferCopyOverride copyOverride(renderContext, drawCamera.GetProjectionState().mNear);
  const NBakedLighting::CBakedLightingFrameDataCache bakedLighting(context, scene, drawCamera.GetCameraToWorld(),
                                                                   mRoom);
  renderContext.mBakedLighting = bakedLighting.GetManager();
  if (CContextSceneNode* const blend = scene.FirstActiveContextNodeByListId(6)) {
    scene.VertexBlendManager().Update(context, scene, *static_cast< CVertexBlendContextSceneNode* >(blend));
  }
  NHardwareOcclusion::update_and_bind_to_ctx(context, mOcclusionQueries, renderContext);
  scene.PreRenderForContext(context, renderContext, nullptr);
  const bool hasDepth = InitDepthBuffer(scene, context, *hdr, clearFlags, renderContext, query, drawCamera, nullptr);

  mLightGather->SetGatherMode(CRenderPass_LightGather::kGM_All);
  const TClearFlags colorFlags(uchar(clearFlags.GetBits() & ~6));
  CLightGatherLightingData lighting;
  rstl::optional_object< NGBuffer::STextures > gBuffer;
  if (deferred) {
    gBuffer = mDeferred->RenderGBuffer(context, *hdr, scene, renderContext, drawCamera);
    RenderOcclusionQueries(context, renderContext, drawCamera);
    lighting = mLightGather->Build(context, scene, renderContext, drawCamera, hdr->GetViewportDimensions(),
                                   hdr->GetDepthAttachment(), CRenderPass_LightGather::kALP_Yes);
  } else {
    lighting = mLightGather->Build(context, scene, renderContext, drawCamera, hdr->GetViewportDimensions(),
                                   hasDepth ? hdr->GetDepthAttachment() : rstl::ncrc_ptr< CGraphicsTextureToken >(),
                                   CRenderPass_LightGather::kALP_No);
  }
  const NRenderUtil::CScopedContextOverride lightingOverride(renderContext, &lighting,
                                                             NRenderUtil::CScopedContextOverride::kOM_Before);
  scene.DecalManager().PrepareForFrame(context, scene, renderContext);
  NRenderDecal::CShadowDecalManager& shadowDecals = *scene.GetShadowDecalManager();
  const NRenderDecal::CShadowDecalManager::TNodes& shadowDecalNodes = shadowDecals.GetNodes();
  shadowDecals.PrepareRenderData(context, scene, renderContext, shadowDecalNodes);
  scene.TerrainClutterManager().PrepareRenderData(context, renderContext);

  if (deferred) {
    const ETextureFormat format = GetHDRTextureFormat();
    const NLightBuffer::STextures light =
        mDeferred->RenderLightPrePass(context, *hdr, scene, renderContext, drawCamera, *gBuffer, lighting, format,
                                      format, GetObscuranceData(scene));
    mDeferred->RenderInstance(context, *hdr, scene, renderContext, drawCamera, colorFlags, *gBuffer, light);
  } else {
    context.BindFrameBuffer(*hdr);
    if (colorFlags.GetBits() != 0) {
      context.ClearTarget(colorFlags);
    }
    BindCameraTransforms(context.TransformCache(), drawCamera);
    BindDefaultGraphicsState(context);
    RenderUnsorted(scene, context, renderContext);
    context.UnBindFrameBuffer();
  }

  context.BindFrameBuffer(*hdr);
  BindCameraTransforms(context.TransformCache(), drawCamera);
  BindDefaultGraphicsState(context);
  scene.DecalManager().GenerateGeometryDecals(context, scene, renderContext);
  scene.DecalManager().RenderGeometryDecals(context, scene, renderContext);
  scene.GetShadowDecalManager()->RenderGeometryShadowDecals(context, scene, renderContext, shadowDecalNodes);
  RenderPostUnsorted(scene, context, renderContext, drawCamera, hdr->GetViewport());
  NCustomRender::render_skybox(scene, context, renderContext, 9, GetMaxWorldDepthRange());
  CopyOpaqueDepthBuffer(context, renderContext, hdr, nullptr, &copyOverride);
  scene.GetShadowDecalManager()->RenderScreenSpaceShadowDecals(context, scene, renderContext, shadowDecalNodes);
  RenderOpaqueDepthFx(scene, context, renderContext);
  RenderPostDepthFx(scene, context, renderContext, drawCamera, hdr->GetViewport());
  CopyOpaqueColorBuffer(
      context, renderContext, hdr, nullptr, mColorCopy, &copyOverride,
      NRenderUtil::TOpaqueColorBufferCopyFlags(uchar(1 << NRenderUtil::kOCF_Half | 1 << NRenderUtil::kOCF_Mips)));
  if (autoExposure) {
    FeedLastFrameAverageRadianceBackToGame(context, scene);
  }
  NTonemap::set_inverse_exposure_system_value(context, renderContext.mTonemapParams, kEU_Auto);
  PrepareTransparentDepthFx(scene, context, renderContext);
  BindDepthFxToContext(renderContext);
  BindDefaultGraphicsState(context);
  RenderSorted(scene, context, renderContext, *hdr);
  context.UnBindFrameBuffer();

  if (renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_DelayedSorting) &&
      renderContext.mBins.GetSort(kSRS_DelayedSorted).GetEntries().size() != 0) {
    BindCameraTransforms(context.TransformCache(), drawCamera);
    BindDefaultGraphicsState(context);
    context.BindFrameBuffer(*hdr);
    RenderDelayedSorted(scene, context, renderContext);
    context.UnBindFrameBuffer();
  }
  renderContext.mBufferMaterial = rstl::rc_ptr< CMaterialInstanceData >();
  renderContext.mBuffers.Clear();
  if (NRenderDebugDefaults::skEnableScreenSpaceLightShafts) {
    RenderScreenSpaceLightShafts(context, scene, drawCamera, hdr);
  }
  if (!NReflectionProbeUtil::is_capturing()) {
    RenderUberPost(scene, context, renderContext, hdr, content, TPostFxFlags());
  }
}

void CGameRenderJob::RenderPostUnsorted(CScene& scene, CGraphicsDeviceContext& context,
                                        const CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                        const CAABox2i& viewport) {
  if (scene.RenderListHasEntries(3)) {
    BindCameraTransforms(context.TransformCache(), camera);
    CSceneRenderContext listContext(
        scene, camera.GetCameraToWorld(), viewport, renderContext.mMaterialInstance, *renderContext.mQuery,
        NModelLod::BuildParamsFromCameraAndViewport(camera, viewport), SetupTonemapParams(context, scene),
        CSceneRenderContext::kRP_Color, NSceneRenderContext::TFlags());
    scene.PreRenderForContext(3, context, listContext, nullptr);
    scene.RenderAll(context, listContext, mTechnique);
  }
}

void CGameRenderJob::CopyOpaqueDepthBuffer(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                           const TFrameBuffer& target, NVariableRateShading::SData* shading,
                                           NRenderUtil::CScopedFrameBufferCopyOverride* override) {
  NRenderUtil::copy_opaque_depth_buffer_for_context(context, renderContext, *target, shading, mDepthCopy, override);
}

void CGameRenderJob::RenderPostDepthFx(CScene& scene, CGraphicsDeviceContext& context,
                                       const CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                       const CAABox2i& viewport) {
  if (scene.RenderListHasEntries(4)) {
    CSceneRenderContext listContext(
        scene, camera.GetCameraToWorld(), viewport, renderContext.mMaterialInstance, *renderContext.mQuery,
        NModelLod::BuildParamsFromCameraAndViewport(camera, viewport), SetupTonemapParams(context, scene),
        CSceneRenderContext::kRP_Color, NSceneRenderContext::TFlags());
    scene.PreRenderForContext(4, context, listContext, nullptr);
    scene.RenderAll(context, listContext, mTechnique);
  }
}

void CGameRenderJob::CopyOpaqueColorBuffer(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                           const TFrameBuffer& target, NVariableRateShading::SData* shading,
                                           rstl::single_ptr< NRenderUtil::IOpaqueColorCopy >& copy,
                                           NRenderUtil::CScopedFrameBufferCopyOverride* override,
                                           NRenderUtil::TOpaqueColorBufferCopyFlags flags) {
  uint bits = flags.GetBits();
  if (NRenderDebugDefaults::skFrameBufferCaptureSize == 1) {
    bits |= 1 << NRenderUtil::kOCF_Half;
  }
  if (NRenderDebugDefaults::skFrameBufferCaptureGenMipMaps) {
    bits |= 1 << NRenderUtil::kOCF_Mips;
  }
  NRenderUtil::copy_opaque_color_buffer_for_context(context, renderContext, *target, copy, shading,
                                                    NRenderUtil::TOpaqueColorBufferCopyFlags(uchar(bits)), override);
}

void CGameRenderJob::PrepareTransparentDepthFx(CScene& scene, CGraphicsDeviceContext& context,
                                               CSceneRenderContext& renderContext) {
  if (renderContext.mBins.GetSort(kSRS_DepthFxSorted).GetEntries().size() == 0 ||
      !renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_ReadsDepthFx)) {
    return;
  }
  CGraphicsFrameBufferToken* const bound = context.GetBoundFrameBuffer();
  if (!x668_.IsInitialized() || !x8e0_.IsInitialized()) {
    const SScalableTextureDim maximum(800, 450, 1, 1);
    x668_.InitializeMaximumTexture(maximum, ETextureFormat(13));
    x8e0_.InitializeMaximumTexture(maximum, ETextureFormat(31));
    xb58_ = CGraphicsUtil::BuildEmptyFrameBuffer();
  }
  const uint width = uint(bound->GetWidth()) / 2;
  const uint height = uint(bound->GetHeight()) / 2;
  rstl::ncrc_ptr< CGraphicsTextureToken > color;
  rstl::ncrc_ptr< CGraphicsTextureToken > depth;
  const SScalableTextureDim size(width, height, 1, 1);
  x668_.InitializeScaledTexture(size, &color);
  x8e0_.InitializeScaledTexture(size, &depth);
  {
    const rstl::ncrc_ptr< CGraphicsTextureToken > colors[] = {color, depth};
    CGraphicsFrameBufferToken& target = *xb58_;
    target.ReplaceAttachments(rstl::memory_array< const rstl::ncrc_ptr< CGraphicsTextureToken > >(colors, 2),
                              rstl::ncrc_ptr< CGraphicsTextureToken >());
  }
  if (FogParametersNeedRedraw(renderContext, xb58_)) {
    CacheFogParams(renderContext, xb58_);
    const CMaterialInstance* const previous = renderContext.mMaterialInstance;
    context.BindFrameBuffer(*xb58_);
    CGraphicsState state;
    state.SetClearColor(CDrawState::GetClearColorBlack());
    state.SetDepthMode(kDM_Always);
    state.SetBlendMode(kBM_Opaque);
    state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
    context.BindState(state);
    context.ClearTarget(TClearFlags(uchar(1 << kCT_Color)));
    CMaterialInstance material;
    {
      const rstl::single_ptr< CMaterialInstanceData > fogParams =
          NMaterialFogParams::build_fog_params_unknown_instance();
      material.Append(renderContext.mMaterialInstance);
      material.Append(fogParams.get());
      renderContext.mMaterialInstance = &material;
      scene.RenderDepthFxSorted(context, renderContext, mTechnique);
    }
    context.UnBindFrameBuffer();
    if (bound != nullptr) {
      context.BindFrameBuffer(*bound);
    }
    context.InsertBarrier(kBT_WaitFor0);
    BindDefaultGraphicsState(context);
    renderContext.mMaterialInstance = previous;
  }
  renderContext.mBuffers.x40_ = xb58_->GetColorAttachment(0);
  renderContext.mBuffers.x50_ = xb58_->GetColorAttachment(1);
}

void CGameRenderJob::BindDepthFxToContext(CSceneRenderContext& renderContext) {
  if (renderContext.mBins.GetSort(kSRS_DepthFxSorted).GetEntries().size() != 0) {
    if (CMaterialData* const data = mDepthFxMaterial->ComplexData(CDepthFxSceneMaterialData::GetDataId())) {
      CDepthFxSceneMaterialData& depthFx = *static_cast< CDepthFxSceneMaterialData* >(data);
      depthFx.SetColorDensityMap(renderContext.mBuffers.x40_);
      depthFx.SetDepthMap(renderContext.mBuffers.x50_);
      renderContext.mBufferMaterial = mDepthFxMaterial;
      return;
    }
  }
  renderContext.mBufferMaterial = rstl::rc_ptr< CMaterialInstanceData >();
}

void CGameRenderJob::RenderSorted(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                  CGraphicsFrameBufferToken& target) {
  CSceneRenderSort& sort = renderContext.mBins.Sort(kSRS_Sorted);
  if (sort.GetEntries().size() == 0) {
    return;
  }
  if (!NRenderDebugDefaults::skEnabledMixedResolutionTransparency) {
    sort.SortFarToNear();
    scene.RenderSorted(context, renderContext, mTechnique);
    return;
  }

  // Draws them in half the size.
  const CVector2i size = target.GetViewportDimensions();
  const uint width = size.GetX() / 2;
  const uint height = size.GetY() / 2;
  const rstl::ncrc_ptr< CGraphicsTextureToken > color = CGraphicsUtil::BuildTextureForRenderTarget(
      width, height, target.GetColorAttachment(0)->GetFormat(), ETextureFilter(0), ETextureWrap(0), ETextureBorder(-1));
  const rstl::ncrc_ptr< CGraphicsTextureToken > depth = CGraphicsUtil::BuildTextureForRenderTarget(
      width, height, target.GetDepthAttachment()->GetFormat(), ETextureFilter(0), ETextureWrap(0), ETextureBorder(-1));
  const TFrameBuffer depthOnly = CGraphicsUtil::BuildFrameBufferFromTextures({depth});
  const TFrameBuffer half = CGraphicsUtil::BuildFrameBufferFromTextures({color, depth});
  {
    const TTextureMaterial reduce(NMaterialTextureReduce::get_function_desc().mTypeId, TMaterialFlags(),
                                  NMaterialTextureReduce::get_texture_id(), target.GetDepthAttachment());
    CGraphicsState depthState;
    depthState.SetColorMask(SColorMaskState::NoColorWrite(0xff));
    depthState.SetDepthMode(kDM_Write);
    depthState.SetCullMode(kCM_None);
    context.BindState(depthState);
    CRender2D::DrawFullTarget_Untransformed(context, *depthOnly, reduce);
    CGraphicsState state;
    state.SetColorMask(SColorMaskState::FullColorWrite(0xff));
    state.SetDepthMode(kDM_TestAndWrite);
    state.SetCullMode(kCM_Back);
    context.BindState(state);
  }
  context.BindFrameBuffer(*half);
  context.ClearTarget(TClearFlags(uchar(1 << kCT_Color)));
  sort.SortFarToNear();
  scene.RenderSorted(context, renderContext, mTechnique);
  context.UnBindFrameBuffer();
  context.InsertBarrier(kBT_WaitFor1);
  {
    const rstl::single_ptr< CMaterialInstanceData > material(
        NMaterialSimpleTexture::build_texture_sample_untransformed_instance(half->GetColorAttachment(0)).release());
    __builtin_assume(material.get() != nullptr); // the game gives it back without asking
    CGraphicsState blendState;
    blendState.SetDepthMode(kDM_Always);
    blendState.SetBlendMode(kBM_PremultipliedAlpha);
    context.BindState(blendState);
    CRender2D::DrawFullTarget_Untransformed(context, target, *material);
    CGraphicsState state;
    state.SetDepthMode(kDM_TestAndWrite);
    state.SetBlendMode(kBM_Alpha);
    context.BindState(state);
  }
}

void CGameRenderJob::RenderScreenSpaceLightShafts(CGraphicsDeviceContext& context, const CScene& scene,
                                                  const CCameraSceneNode& camera, const TFrameBuffer& target) {
  rstl::reserved_vector< const CLightShaftsContextSceneNode*, 4 > active;
  if (const auto* const nodes = scene.GetContextNodes(7)) {
    for (const CContextSceneNode* node = nodes->first(); node != nullptr; node = nodes->next(*node)) {
      if (active.size() != active.capacity() && node->IsActive()) {
        active.push_back(static_cast< const CLightShaftsContextSceneNode* >(node));
      }
    }
  }
  if (active.size() == 0) {
    return;
  }
  if (mLightShafts.get() == nullptr) {
    mLightShafts.reset(NEW CRenderPass_LightShafts());
  }
  mLightShafts->Render(context, camera, target,
                       rstl::memory_array< const CLightShaftsContextSceneNode* >(active.data(), active.size()));
}

void CGameRenderJob::RenderUberPost(const CScene& scene, CGraphicsDeviceContext& context,
                                    const CSceneRenderContext& renderContext, const TFrameBuffer& source,
                                    const TFrameBuffer& target, TPostFxFlags flags) {
  SPostFXData data = {};
  SetupUberPost(data, scene, renderContext, flags);
  const NRenderColorAccessibility::CScopedColorBlindRenderState colorBlind(
      flags.Has(kPFF_NoColorBlindLut) ? NRenderColorAccessibility::kCBR_Off : NRenderColorAccessibility::kCBR_On);
  mPostFX->Render(context, data, mScissor, source, target);
}

void CGameRenderJob::SetupUberPost(SPostFXData& data, const CScene& scene, const CSceneRenderContext& renderContext,
                                   TPostFxFlags flags) {
  if (!renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_NoBloom)) {
    data.mBloom = GetBloomData(scene);
  }
  data.mHeatDistortion = NPostFX::get_heat_distortion_data(scene, 11, mRoom);
  if (data.mHeatDistortion == nullptr) {
    data.mHeatDistortion = NPostFX::get_heat_distortion_data(scene, 11, mZone);
  }
  data.mTonemap = NPostFX::get_tonemap_data(scene, 2);
  if (!flags.Has(kPFF_NoColorGrade)) {
    data.mColorGrade = NPostFX::get_color_grade_data(scene, 12);
  }
  data.mChromaticAberration = NPostFX::get_chromatic_aberration_data(scene, 14);
}
