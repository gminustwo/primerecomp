#include "Kyoto/Graphics/CShadowDecalManager.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CDecalMemoryManager.hpp"
#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/NMaterialDecalGeometryStreamOut.hpp"
#include "Kyoto/Materials/NMaterialDecalTrace.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialShadowDecalRender.hpp"
#include "Kyoto/Materials/NMaterialShadowDecalStreamOut.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CQuad.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

namespace NRenderDecal {

// ---- memory

rstl::optional_object< CDecalMemoryManager > gpDecalMemoryManager;

void pre_allocate_decal_memory() { gpDecalMemoryManager.assign(CDecalMemoryManager()); }

void release_decal_memory() { gpDecalMemoryManager.clear(); }

void pre_cache_decal_buffer(SBuildVertexBufferParams& params) {
  uint key = 0;
  CDecalMemoryManager::TBuffer buffer = gpDecalMemoryManager->BuildVertexBufferFromParams(params, key);
  gpDecalMemoryManager->AddToCache(rstl::move(buffer), key);
}

CDecalMemoryManager::TBuffer CDecalMemoryManager::BuildVertexBufferFromParams(SBuildVertexBufferParams& params,
                                                                              uint& key) {
  const ulong sizes = ulong(params.mVertexCount) << 31 | params.x24_;
  uint sum = CCRC32::Calculate(&sizes, sizeof(sizes), ~0u);
  for (const SVertexDataComponent& component : params.mComponents) {
    sum = CCRC32::Calculate(&component.mComponent, sizeof(component.mComponent), sum);
  }
  key = sum;
  TBuffers* const kept = mCache.find_sorted(sum);
  if (kept != nullptr && kept->size() != 0) {
    const TBuffer buffer = kept->back();
    kept->pop_back();
    return buffer;
  }
  return CGraphicsUtil::BuildVertexBufferFromParams(params);
}

void CDecalMemoryManager::AddToCache(TBuffer&& buffer, uint key) {
  TBuffers* const kept = mCache.find_sorted(key);
  if (kept != nullptr) {
    rstl::reserve_by_doubling_for_push_back(*kept);
    kept->push_back(rstl::move(buffer));
    return;
  }
  TBuffers buffers;
  buffers.reserve(4);
  buffers.push_back(rstl::move(buffer));
  mCache.insert_sorted(rstl::move(key), rstl::move(buffers));
}

// ---- commands

CDecalForwardRenderCommand::CDecalForwardRenderCommand()
: mBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(1.f, 1.f, 1.f)), mSetFrontFace(false) {}

CDecalForwardRenderCommand::~CDecalForwardRenderCommand() {}

CDecalStreamOutCommand::CDecalStreamOutCommand()
: mBox(CTransform4f::skIdentity, CVector3f(1.f, 1.f, 1.f))
, mPlanes{CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector,
          CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector}
, mBasePlane(CVector4f::skZeroVector)
, mOrigin(CVector4f::skZeroVector)
, mAxisU(CVector4f::skZeroVector)
, mAxisV(CVector4f::skZeroVector)
, mDecal(~0u)
, mAngle(CRelAngle::FromRadians(0.f)) {
  using namespace NMaterialDecalGeometryStreamOut;
  mGeometryMaterial.reset(build_instance(kDGSOM_GeometryOutput).release());
  mGpuParamsMaterial.reset(build_instance(kDGSOM_GeometryOutput_GPUParams).release());
  mMaterial = mGeometryMaterial;
}

CDecalStreamOutCommand::~CDecalStreamOutCommand() {}

SDecalTraceStats::SDecalTraceStats(float cpuTime, float gpuTime) : mCpuTime(cpuTime), mGpuTime(gpuTime) {}

CDecalTraceCommand::CDecalTraceCommand()
: mViewToWorld(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f), mBox(CTransform4f::skIdentity, CVector3f::skOneVector) {
  mMaterial.reset(NMaterialDecalTrace::build_instance().release());
  mSetFrontFace = true;
}

CDecalTraceCommand::~CDecalTraceCommand() {}

CDecalTraceCommand::SStatsCollection::SStatsCollection()
: mCpuTime(0.f), mProfile(CGraphicsTokenFactory::BuildProfileToken()) {
  mProfile->SetMetricMask(NGraphicsPerf::TMetricMask(1 << NGraphicsPerf::kM_GpuTime));
}

void CDecalTraceCommand::BeginStatTracking(CGraphicsDeviceContext& context, EDecalTracePhase phase) {
  mStats[phase].mStopwatch.Reset();
  mStats[phase].mProfile->Begin(context);
}

void CDecalTraceCommand::EndStatTracking(CGraphicsDeviceContext& context, EDecalTracePhase phase) {
  SStatsCollection& stats = mStats[phase];
  stats.mCpuTime = CStopwatch::ToSeconds(CStopwatch::Now() - stats.mStopwatch.GetStart()) * 1000.f;
  stats.mProfile->End(context);
}

rstl::optional_object< SDecalTraceStats > CDecalTraceCommand::GetCompletedStats(CGraphicsDeviceContext& context,
                                                                                EDecalTracePhase phase) const {
  rstl::optional_object< SDecalTraceStats > result;
  const SStatsCollection& stats = mStats[phase];
  if (stats.mProfile->IsComplete(context)) {
    result = SDecalTraceStats(stats.mCpuTime, NGraphicsPerf::get_gpu_time_in_milliseconds(*stats.mProfile));
  }
  return result;
}

CDecalDynamicForwardRenderCommand::CDecalDynamicForwardRenderCommand()
: mMaterial(nullptr), mBounds(CAABox::skInvertedBox) {}

CDecalDynamicForwardRenderCommand::~CDecalDynamicForwardRenderCommand() {}

int CDecalForwardRenderCommand::GetId() const { return kId; }

int CDecalDynamicForwardRenderCommand::GetId() const { return kId; }

// ---- stream out

CDecalStreamOutManager::CDecalStreamOutManager(uint maximumVertices)
: mStatus(kSOS_Idle)
, mMaximumVertices(maximumVertices)
, mStreamOffset(0)
, mVertexStride(0)
, mCurrent(nullptr)
, mStatsQuery(CGraphicsTokenFactory::BuildStreamOutStatsQueryToken())
, mCpuTime(0.f)
, mProfile(CGraphicsTokenFactory::BuildProfileToken())
, xf0_(true)
, mComponents(0) {
  mProfile->SetMetricMask(NGraphicsPerf::TMetricMask(1 << NGraphicsPerf::kM_GpuTime));
}

CDecalStreamOutManager::~CDecalStreamOutManager() {
  for (SDecalGeometryBuffer& buffer : mBuffers) {
    gpDecalMemoryManager->AddToCache(rstl::move(buffer.mBuffer), buffer.mKey);
  }
}

void CDecalStreamOutManager::InitializeStreamOutBuffers(CGraphicsVertexComponentCollector&& components, int count) {
  mComponents = rstl::move(components);
  mComponents.Finalize();
  mVertexStride = mComponents.GetBufferStride(0);
  while (mBuffers.size() < count) {
    SDecalGeometryBuffer buffer;
    uint key = 0;
    buffer.mBuffer = BuildStreamOutBuffer(key);
    buffer.mKey = key;
    rstl::reserve_by_doubling_for_push_back(mBuffers);
    mBuffers.push_back(rstl::move(buffer));
  }
}

CDecalStreamOutManager::TBuffer CDecalStreamOutManager::BuildStreamOutBuffer(uint& key) const {
  SBuildVertexBufferParams params;
  params.mComponents = mComponents.GetComponents();
  params.mVertexCount = mMaximumVertices;
  params.x24_ = 1;
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(
      SVertexDataBuffer(0, EBufferType(2), rstl::auto_ptr< uchar >(), mMaximumVertices * mVertexStride));
  return gpDecalMemoryManager->BuildVertexBufferFromParams(params, key);
}

uint CDecalStreamOutManager::GetMaximumStreamOutVertices() const { return mMaximumVertices; }

CDecalStreamOutManager::EStreamOutStatus CDecalStreamOutManager::GetStreamOutStatus() const { return mStatus; }

rstl::optional_object< CDecalStreamOutManager::SCompletedResults >
CDecalStreamOutManager::GetCompletedResults(CGraphicsDeviceContext& context) const {
  rstl::optional_object< SCompletedResults > results;
  if (mStatus == kSOS_Submitted && mStatsQuery->IsComplete(context) && mProfile->IsComplete(context)) {
    const SStreamOutStats& stats = mStatsQuery->GetResults();
    results = SCompletedResults(&stats, mCpuTime, NGraphicsPerf::get_gpu_time_in_milliseconds(*mProfile));
  }
  return results;
}

void CDecalStreamOutManager::TransitionStatus(EStreamOutStatus status) { mStatus = status; }

void CDecalStreamOutManager::BeginStatTracking(CGraphicsDeviceContext& context) {
  mStatsQuery->Begin(context);
  mStopwatch.Reset();
  mProfile->Begin(context);
}

void CDecalStreamOutManager::EndStatTracking(CGraphicsDeviceContext& context) {
  mProfile->End(context);
  mCpuTime = CStopwatch::ToSeconds(CStopwatch::Now() - mStopwatch.GetStart()) * 1000.f;
  mStatsQuery->End(context);
}

void CDecalStreamOutManager::AdvanceStream(uint vertices) { mStreamOffset += mVertexStride * vertices; }

void CDecalStreamOutManager::RetireCurrentStreamBuffer() {
  if (mCurrent->mResidentCount != 0) {
    mCurrent->mState = kBS_Retired;
  }
  mCurrent = NextReadyGeometryBuffer();
  mStreamOffset = 0;
}

CDecalStreamOutManager::SDecalGeometryBuffer* CDecalStreamOutManager::NextReadyGeometryBuffer() {
  for (SDecalGeometryBuffer& buffer : mBuffers) {
    if (buffer.mState == kBS_Ready) {
      return &buffer;
    }
  }
  SDecalGeometryBuffer buffer;
  uint key = 0;
  buffer.mBuffer = BuildStreamOutBuffer(key);
  buffer.mKey = key;
  rstl::reserve_by_doubling_for_push_back(mBuffers);
  mBuffers.push_back(rstl::move(buffer));
  return &mBuffers.back();
}

uint CDecalStreamOutManager::GetStreamOffset() const { return mStreamOffset; }

uint CDecalStreamOutManager::GetCurrentGeometryBufferIndex() const { return uint(mCurrent - mBuffers.data()); }

uint CDecalStreamOutManager::GetCurrentVertIndex() const { return mStreamOffset / mVertexStride; }

CDecalStreamOutManager::SDecalGeometryBuffer* CDecalStreamOutManager::ActiveGeometryBuffer() {
  if (mCurrent == nullptr) {
    mCurrent = NextReadyGeometryBuffer();
    mStreamOffset = 0;
  }
  return mCurrent;
}

const CDecalStreamOutManager::SDecalGeometryBuffer* CDecalStreamOutManager::GetGeometryBuffer(uint index) const {
  return mBuffers.data() + index;
}

void CDecalStreamOutManager::IncResidentCount(uint index) { ++mBuffers.data()[index].mResidentCount; }

void CDecalStreamOutManager::DecResidentCount(uint index) {
  SDecalGeometryBuffer& buffer = mBuffers.data()[index];
  if (--buffer.mResidentCount == 0 && buffer.mState == kBS_Retired) {
    buffer.mState = kBS_Ready;
  }
}

// ---- shadow decals

namespace NShadowDecalStreamOutPrivate {
// What the shader gets. The names of the fields are guesses.
struct SParams {
  inline SParams()
  : mPlanes{CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector,
            CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector}
  , mBaseNormal(CVector3f::skZeroVector)
  , mNormalThreshold(0.f) {}

  CVector4f mPlanes[6];
  CVector3f mBaseNormal;
  float mNormalThreshold; // a cosine
};
CHECK_SIZEOF(SParams, 0x70);
} // namespace NShadowDecalStreamOutPrivate

namespace NShadowDecalRenderPrivate {
struct SGeometryParams {
  inline SGeometryParams()
  : mPlanes{CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector,
            CVector4f::skZeroVector, CVector4f::skZeroVector, CVector4f::skZeroVector}
  , mAxisU(CVector3f::skZeroVector)
  , mFadeStart(0.f)
  , mAxisV(CVector3f::skZeroVector)
  , mFadeScale(0.f)
  , mOrigin(CVector3f::skZeroVector)
  , mNormalThreshold(0.f)
  , mOpacity(CVector4f::skZeroVector)
  , mWorldToShadow(CTransform4f::skIdentity) {}

  CVector4f mPlanes[6];
  CVector3f mAxisU;
  float mFadeStart; // the height
  CVector3f mAxisV;
  float mFadeScale;
  CVector3f mOrigin;
  float mNormalThreshold;
  CVector4f mOpacity;
  CTransform4f mWorldToShadow;
};
CHECK_SIZEOF(SGeometryParams, 0xd0);

struct SScreenSpaceParams {
  inline SScreenSpaceParams()
  : mClipToView(CMatrix4f::skIdentity), mViewToShadow(CMatrix4f::skIdentity), mOpacity(CVector4f::skOneVector) {}

  CMatrix4f mClipToView;
  CMatrix4f mViewToShadow;
  CVector4f mOpacity; // in x
};
CHECK_SIZEOF(SScreenSpaceParams, 0x90);

bool shadow_decal_mode_requires_shadow_map(EShadowDecalMode mode) { return uint(mode) - 1 < 2; }

bool is_shadow_decal_mode_geometry_based(EShadowDecalMode mode) { return uint(mode) < 2; }

bool is_shadow_decal_mode_screenspace(EShadowDecalMode mode) { return mode == kSDM_ScreenSpace; }

CGraphicsState build_shadow_map_render_state() {
  CGraphicsState state;
  state.SetDepthMode(kDM_TestAndWrite);
  state.SetBlendMode(kBM_Opaque);
  return state;
}
} // namespace NShadowDecalRenderPrivate

using namespace NShadowDecalRenderPrivate;

typedef TPODMaterialData< NShadowDecalStreamOutPrivate::SParams > TStreamOutParamsData;
typedef TPODMaterialData< SGeometryParams > TGeometryParamsData;
typedef TPODMaterialData< SScreenSpaceParams > TScreenSpaceParamsData;

// Triangles that face farther away from the decal get none of it. The name is a guess.
static inline float get_plane_normal_threshold() {
  static const float skThreshold =
      CMath::FastCosR(NRenderDebugDefaults::skShadowDecalPlaneNormalThreshold * 0.017453292f);
  return skThreshold;
}

// The name is a guess.
static inline float get_height_fade_scale() {
  static const float skScale = FastReciprocalF(NRenderDebugDefaults::skShadowDecalHeightFadeDistance);
  return skScale;
}

CShadowDecalManager::CShadowDecalManager()
: mStreamOut(0x20000)
, mPendingNode(NScene::kInvalidContextUniqueId)
, mRequest()
, mShadowMapCommand(NCustomRender::SShadowMapLodParams{0, 0, 0xff}) {
  {
    CGraphicsVertexComponentCollector components(1);
    components.Add(0, kVC_Position, kVDF_Float3);
    mStreamOut.InitializeStreamOutBuffers(rstl::move(components), 0);
  }
  mRequest.mCommand.mMaterial = rstl::make_rc_ptr< TMaterialInstanceData_TypedSingle< TStreamOutParamsData > >(
      NMaterialShadowDecalStreamOut::get_function_desc().mTypeId, TMaterialFlags(),
      NMaterialShadowDecalStreamOut::get_params_id(), NShadowDecalStreamOutPrivate::SParams());
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(NMaterialShadowDecalRender::get_mode_id(), 0)
        .AddTextureRaw(NMaterialShadowDecalRender::get_decal_texture_id(), rstl::ncrc_ptr< CGraphicsTextureToken >())
        .EmplaceComplexData< TGeometryParamsData >(NMaterialShadowDecalRender::get_geometry_params_id(),
                                                   SGeometryParams());
    mGeometryMaterial = builder.Finalize(NMaterialShadowDecalRender::get_function_desc().mTypeId, TMaterialFlags());
  }
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(NMaterialShadowDecalRender::get_mode_id(), 2)
        .AddTextureRaw(NMaterialShadowDecalRender::get_screen_depth_texture_id(),
                       rstl::ncrc_ptr< CGraphicsTextureToken >())
        .AddTextureRaw(NMaterialShadowDecalRender::get_decal_texture_id(), rstl::ncrc_ptr< CGraphicsTextureToken >())
        .EmplaceComplexData< TScreenSpaceParamsData >(NMaterialShadowDecalRender::get_screenspace_params_id(),
                                                      SScreenSpaceParams());
    mScreenSpaceMaterial =
        builder.Finalize(NMaterialShadowDecalRender::get_function_desc().mTypeId, TMaterialFlags());
  }
  AddToShadowReceiverQueryList(0);
}

void CShadowDecalManager::AddToShadowReceiverQueryList(ushort list) {
  if (rstl::find(mReceiverLists.begin(), mReceiverLists.end(), list) == mReceiverLists.end()) {
    rstl::reserve_by_doubling_for_push_back(mReceiverLists);
    mReceiverLists.push_back(list);
  }
}

CShadowDecalManager::~CShadowDecalManager() {}

void CShadowDecalManager::RegisterShadowNode(CShadowDecalSceneNode* node) {
  if (node != nullptr && rstl::find(mNodes.begin(), mNodes.end(), node) == mNodes.end()) {
    rstl::reserve_by_doubling_for_push_back(mNodes);
    mNodes.push_back(node);
  }
}

void CShadowDecalManager::UnregisterShadowNode(CShadowDecalSceneNode* node) {
  if (node == nullptr) {
    return;
  }
  const TNodes::iterator at = rstl::find(mNodes.begin(), mNodes.end(), node);
  if (at == mNodes.end()) {
    return;
  }
  if (const SShadowDecalCache* const cache = node->GetDecalCache()) {
    mStreamOut.DecResidentCount(cache->mIndex);
  }
  node->SetDecalCache(nullptr);
  node->SetStreamOutPending(false);
  if (mPendingNode == node->GetId()) {
    mPendingNode = NScene::kInvalidContextUniqueId;
  }
  mNodes.erase(at);
}

void CShadowDecalManager::ResolveAndAppendShadowNodeHandles(
    CScene& scene, rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > handles, TNodes& nodes) {
  nodes.reserve(ulong(long(nodes.size())) + handles.size());
  for (const rstl::rc_ptr< ISceneNodeHandle >& handle : handles) {
    CShadowDecalSceneNode* const node = static_cast< CShadowDecalSceneNode* >(scene.ContextNodeByHandle(*handle));
    if (node != nullptr) {
      nodes.push_back(node);
    }
  }
}

void CShadowDecalManager::PrepareRenderData(CGraphicsDeviceContext& context, CScene& scene,
                                            CSceneRenderContext& renderContext, const TNodes& nodes) {
  GenerateDecalGeometry(context, scene, renderContext);
  RenderShadowMaps(context, scene, renderContext, nodes);
  for (const CShadowDecalSceneNode* node : nodes) {
    if (is_shadow_decal_mode_screenspace(node->GetMode())) {
      renderContext.mBins.Flags().Set(NSceneRenderContext::kF_ReadsDepth, true);
    }
  }
}

void CShadowDecalManager::GenerateDecalGeometry(CGraphicsDeviceContext& context, CScene& scene,
                                                CSceneRenderContext& renderContext) {
  QueueNewStreamOutRequests();
  ProcessPendingStreamOutRequests(context, scene);
  SubmitNewStreamOutRequests(context, scene, renderContext);
  ProcessDynamicGeometryRequests(scene);
}

void CShadowDecalManager::RenderShadowMaps(CGraphicsDeviceContext& context, CScene& scene,
                                           CSceneRenderContext& renderContext, const TNodes& nodes) {
  if (nodes.empty()) {
    return;
  }
  if (mShadowMapFrameBuffer.get() == nullptr) {
    mShadowMapFrameBuffer = static_cast< const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& >(
        CGraphicsUtil::BuildFrameBufferFromParams(SBuildFrameBufferParams::Empty()));
  }
  CGraphicsTransformCache& transforms = context.TransformCache();
  CGraphicsState previous;
  previous.SetClearDepth(context.GetBoundState().GetClearDepth());
  previous.SetColorMask(context.GetBoundState().GetColorMask());
  const CTransform4f previousView = transforms.GetRetroViewToWorld();
  const CMatrix4f previousProjection = transforms.GetViewToClip();
  CGraphicsFrameBufferToken* const previousFrameBuffer = context.GetBoundFrameBuffer();
  for (CShadowDecalSceneNode* node : nodes) {
    if (!shadow_decal_mode_requires_shadow_map(node->GetMode()) || node->GetCasterNodeHandles().size() == 0) {
      continue;
    }
    node->InitializeProjectedShadowTextures();
    mShadowMapFrameBuffer->ReplaceAttachments(rstl::ncrc_ptr< CGraphicsTextureToken >(),
                                              node->GetProjectedShadowDepth());
    CGraphicsState state;
    state.SetClearDepth(1.f);
    state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
    context.BindState(state);
    context.BindFrameBuffer(*mShadowMapFrameBuffer);
    context.ClearTarget(CClearTargets(1 << kCT_Depth));

    // From behind the caster's box to its other side.
    const SShadowDecalInfo& info = node->GetInfo();
    const COBBox& box = info.mCasterOBBox;
    const CTransform4f view = box.GetTransform().WithTranslation(
        box.GetTransform().GetTranslation() - box.GetTransform().GetColumn(2) * box.GetSize().GetZ());
    const float depth = box.GetSize().GetZ();
    transforms.BindRetroViewToWorld(view);
    transforms.BindProjectionState(SProjectionState::BuildOrthographic(
        box.GetSize().GetX(), -box.GetSize().GetX(), -box.GetSize().GetY(), box.GetSize().GetY(), 0.f, depth + depth));

    const float scale = FastReciprocalF(info.xcc_);
    const CTransform4f viewToClip = CTransform4f::From4x4(transforms.GetViewToClip());
    const CTransform4f scaling = CTransform4f::Scale(CVector3f(scale, scale, 1.f));
    const CTransform4f viewport = CTransform4f::From4x4(CGraphicsMath::BuildShadowMapViewportMatrix());
    node->SetWorldToShadowTransform(viewport * viewToClip * scaling * transforms.GetWorldToView());

    mShadowMapCommand.mLod = node->GetLodParams();
    for (const rstl::rc_ptr< ISceneNodeHandle >& handle : node->GetCasterNodeHandles()) {
      const CRenderSceneNode* const caster = scene.GetRenderNodeByHandle(*handle);
      if (caster == nullptr) {
        continue;
      }
      if (info.xd0_) {
        NCustomRender::render_unsorted_custom(*caster, scene, context, renderContext, &mShadowMapCommand);
      }
      if (info.xd1_) {
        NCustomRender::render_sorted_custom(*caster, scene, context, renderContext, &mShadowMapCommand);
      }
    }
    context.UnBindFrameBuffer();
  }
  context.InsertBarrier(kBT_WaitFor1);
  mShadowMapFrameBuffer->ClearAttachments();
  context.BindState(previous);
  transforms.BindRetroViewToWorld(previousView);
  transforms.BindProjection(previousProjection);
  if (previousFrameBuffer != nullptr) {
    context.BindFrameBuffer(*previousFrameBuffer);
  }
}

void CShadowDecalManager::QueueNewStreamOutRequests() {
  for (CShadowDecalSceneNode* node : mNodes) {
    if (node->IsStreamOutPending()) {
      continue;
    }
    const SShadowDecalCache* const cache = node->GetDecalCache();
    if (cache == nullptr ||
        (node->GetShadowOBBox().GetTransform().GetTranslation() - cache->mPosition).MagSquared() >= cache->mRadius) {
      node->SetStreamOutPending(true);
      rstl::reserve_by_doubling_for_push_back(mQueue);
      mQueue.push_back(node->GetId());
    }
  }
}

void CShadowDecalManager::ProcessPendingStreamOutRequests(CGraphicsDeviceContext& context, CScene& scene) {
  const rstl::optional_object< CDecalStreamOutManager::SCompletedResults > results =
      mStreamOut.GetCompletedResults(context);
  if (!results.valid()) {
    return;
  }
  CShadowDecalSceneNode* const node = static_cast< CShadowDecalSceneNode* >(scene.ContextNodeByNodeId(mPendingNode));
  if (node != nullptr) {
    const SStreamOutStats& stats = *results->mStats;
    if (!stats.mOverflowed) {
      const uint vertices = stats.mPrimitivesWritten * 3;
      const uint index = mStreamOut.GetCurrentGeometryBufferIndex();
      const uint first = mStreamOut.GetCurrentVertIndex();
      if (const SShadowDecalCache* const old = node->GetDecalCache()) {
        mStreamOut.DecResidentCount(old->mIndex);
      }
      const SShadowDecalCache cache(mRequest.mPosition, mRequest.mRadius, index, first, vertices);
      node->SetDecalCache(&cache);
      mStreamOut.IncResidentCount(index);
      mStreamOut.AdvanceStream(vertices);
      ClearPendingDecal(scene);
    } else if (mStreamOut.GetStreamOffset() != 0) {
      mStreamOut.RetireCurrentStreamBuffer(); // the same again, into another one
    } else {
      ClearPendingDecal(scene);
    }
  }
  mStreamOut.TransitionStatus(CDecalStreamOutManager::kSOS_Idle);
}

void CShadowDecalManager::SubmitNewStreamOutRequests(CGraphicsDeviceContext& context, CScene& scene,
                                                     CSceneRenderContext& renderContext) {
  if (mStreamOut.GetStreamOutStatus() != CDecalStreamOutManager::kSOS_Idle) {
    return;
  }
  while (mPendingNode == NScene::kInvalidContextUniqueId && !mQueue.empty()) {
    const CShadowDecalSceneNode* const node =
        static_cast< const CShadowDecalSceneNode* >(scene.ContextNodeByNodeId(mQueue.front()));
    mQueue.pop_front();
    if (node == nullptr) {
      continue;
    }
    // Somewhat more than the node needs now, so that it can move.
    const float factor = NRenderDebugDefaults::skShadowDecalExpansionFactor;
    const COBBox& box = node->GetShadowOBBox();
    const COBBox larger(box.GetTransform(), CVector3f(factor * box.GetSize().GetX(), factor * box.GetSize().GetY(),
                                                      box.GetSize().GetZ()));
    const CAABox bounds = larger.CalculateAABox();
    mRequest.mPosition = box.GetTransform().GetTranslation();
    const float margin = (factor + -1.f) * 0.5f;
    mRequest.mRadius = margin * margin * box.GetSize().MagSquared();
    initialize_decal_stream_out_cmd(mRequest.mCommand, kPA_Front, larger, bounds, 0);
    mPendingNode = node->GetId();
  }
  if (mPendingNode == NScene::kInvalidContextUniqueId) {
    return;
  }

  CSceneRenderQueryResult result;
  const CFrustumPlanes frustum = CFrustumPlanes::BuildOrthographicAroundBox(
      CTransform4f::skIdentity, mRequest.mCommand.mBounds, CFrustumPlanes::TPlaneMask(uchar(0xff)));
  CSceneRenderQuery query;
  query.SetDrawFilter(CDrawFilter::MakeInclude(TDrawFlags(1 << 4)));
  query.SetFrustum(frustum);
  for (ushort list : mReceiverLists) {
    scene.ProcessRenderQueryFromList(list, query, result);
  }
  if (result.GetNodes().empty()) {
    ClearPendingDecal(scene);
    return;
  }
  mStreamOut.BeginStatTracking(context);
  context.ClearBoundVertexBuffer();
  const CDecalStreamOutManager::SDecalGeometryBuffer* const buffer = mStreamOut.ActiveGeometryBuffer();
  context.BindVertexBufferForStreamOut(*buffer->mBuffer, mStreamOut.GetStreamOffset());
  CMaterialData* const data =
      mRequest.mCommand.mMaterial->ComplexData(NMaterialShadowDecalStreamOut::get_params_id());
  if (data != nullptr) {
    NShadowDecalStreamOutPrivate::SParams& params = static_cast< TStreamOutParamsData* >(data)->Get();
    for (int i = 0; i < 6; ++i) {
      params.mPlanes[i] = mRequest.mCommand.mPlanes[i];
    }
    const CVector4f& base = mRequest.mCommand.mBasePlane;
    params.mBaseNormal = CVector3f(base.GetX(), base.GetY(), base.GetZ());
    params.mNormalThreshold = get_plane_normal_threshold();
  }
  for (const CRenderSceneNode* node : result.GetNodes()) {
    NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, &mRequest.mCommand);
  }
  context.UnBindStreamOutVertexBuffer();
  mStreamOut.EndStatTracking(context);
  mStreamOut.TransitionStatus(CDecalStreamOutManager::kSOS_Submitted);
}

void CShadowDecalManager::ProcessDynamicGeometryRequests(CScene& scene) {
  for (CShadowDecalSceneNode* node : mNodes) {
    if (!node->GetInfo().xd2_) {
      continue;
    }
    const CAABox bounds = node->GetShadowOBBox().CalculateAABox();
    const CFrustumPlanes frustum = CFrustumPlanes::BuildOrthographicAroundBox(
        CTransform4f::skIdentity, bounds, CFrustumPlanes::TPlaneMask(uchar(0xff)));
    CSceneRenderQueryResult result;
    CSceneRenderQuery query;
    query.SetDrawFilter(CDrawFilter::MakeInclude(TDrawFlags(1 << 6)));
    query.SetFrustum(frustum);
    for (ushort list : mReceiverLists) {
      scene.ProcessRenderQueryFromList(list, query, result);
    }
    CShadowDecalSceneNode::TDynamicReceivers& receivers = node->DynamicReceivers();
    receivers.clear();
    receivers.reserve(ulong(long(result.GetNodes().size())));
    for (const CRenderSceneNode* receiver : result.GetNodes()) {
      receivers.push_back(receiver->GetId());
    }
  }
}

void CShadowDecalManager::RenderGeometryShadowDecals(CGraphicsDeviceContext& context, CScene& scene,
                                                     CSceneRenderContext& renderContext, const TNodes& nodes) {
  if (nodes.empty()) {
    return;
  }
  const CGraphicsState previous = context.GetBoundState();
  for (CShadowDecalSceneNode* node : nodes) {
    if (!is_shadow_decal_mode_geometry_based(node->GetMode())) {
      continue;
    }
    const SShadowDecalCache* const cache = node->GetDecalCache();
    if (cache == nullptr && node->DynamicReceivers().empty()) {
      continue;
    }
    const CScopedGraphicsDepthBias depthBias(context, node->GetCasterAABox().GetCenterBottom(),
                                             node->GetDepthBiasPushMeters());
    const CGraphicsVertexBufferToken* const vertexBuffer =
        cache != nullptr ? mStreamOut.GetGeometryBuffer(cache->mIndex)->mBuffer.get() : nullptr;
    mGeometryMaterial->BindIntData(NMaterialShadowDecalRender::get_mode_id(), node->GetMode() != kSDM_Unknown0);
    CMaterialData* const data = mGeometryMaterial->ComplexData(NMaterialShadowDecalRender::get_geometry_params_id());
    if (data != nullptr) {
      SGeometryParams& params = static_cast< TGeometryParamsData* >(data)->Get();
      const COBBox& box = node->GetShadowOBBox();
      const CAABox bounds = box.CalculateAABox();
      const CQuad front = box.GetFace(COBBox::kBF_Front);
      const float opacity = node->GetShadowOpacity();
      const float fadeStart = node->GetFadeOutStartPercentFromTop();
      params.mOpacity = CVector4f(opacity, opacity, opacity, 1.f);
      const CVector4f axisU = build_decal_axis(front.GetPoint(1), front.GetPoint(2));
      params.mAxisU = CVector3f(axisU.GetX(), axisU.GetY(), axisU.GetZ());
      const CVector4f axisV = build_decal_axis(front.GetPoint(1), front.GetPoint(0));
      params.mAxisV = CVector3f(axisV.GetX(), axisV.GetY(), axisV.GetZ());
      const float top = bounds.GetMaxPoint().GetY();
      const float bottom = bounds.GetMinPoint().GetY();
      const float fadeHeight = top + fadeStart * (bottom - top);
      params.mFadeStart = fadeHeight;
      params.mFadeScale = __builtin_fabsf(fadeStart) < 1e-5f
                              ? get_height_fade_scale()
                              : FastReciprocalF(rstl::max_val(fadeHeight - bottom, 0.001f));
      params.mOrigin = front.GetPoint(1);
      params.mNormalThreshold = get_plane_normal_threshold();
      params.mPlanes[0] = build_plane_equation_from_obbox_quad(box.GetFace(COBBox::kBF_Top));
      params.mPlanes[1] = build_plane_equation_from_obbox_quad(box.GetFace(COBBox::kBF_Right));
      params.mPlanes[2] = build_plane_equation_from_obbox_quad(box.GetFace(COBBox::kBF_Bottom));
      params.mPlanes[3] = build_plane_equation_from_obbox_quad(box.GetFace(COBBox::kBF_Left));
      params.mPlanes[4] = build_plane_equation_from_obbox_quad(box.GetFace(COBBox::kBF_Front));
      params.mPlanes[5] = build_plane_equation_from_obbox_quad(box.GetFace(COBBox::kBF_Back));
      if (node->GetMode() == kSDM_Unknown1) {
        params.mWorldToShadow = node->GetWorldToShadowTransform();
      }
    }
    if (!mGeometryMaterial->IsReady()) {
      continue;
    }

    CMaterialInstance material;
    rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > > shadowTexture;
    if (node->GetMode() == kSDM_Unknown1 && node->GetProjectedShadowDepth().get() != nullptr) {
      shadowTexture.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialShadowDecalRender::get_decal_texture_id(),
                            node->GetProjectedShadowDepth());
      material.Append(&*shadowTexture);
    } else if (node->GetMode() == kSDM_Unknown0) {
      material.Append(node->GetOverrideBlobShadowMtrl());
    }
    material.Append(mGeometryMaterial.get());
    context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
    CGraphicsState state;
    state.SetBlendMode(kBM_Multiply);
    state.SetDepthMode(kDM_Test);
    context.BindState(state);
    if (cache != nullptr) {
      CMaterialExec::DrawMesh(context, *vertexBuffer, material, kPrim_Triangles, cache->x14_, cache->x18_,
                              kMT_Invalid);
    }
    if (!node->DynamicReceivers().empty()) {
      const CMaterialInstanceData_NoData useGeometry(
          skUnknownMaterialId, TMaterialFlags(NMaterialShadowDecalRender::get_use_geometry_flag()));
      material.Append(&useGeometry);
      CDecalDynamicForwardRenderCommand command;
      command.mMaterial = &material;
      command.mBounds = node->GetShadowOBBox().CalculateAABox();
      for (CRenderSceneNode::TNodeId id : node->DynamicReceivers()) {
        const CRenderSceneNode* const receiver = scene.GetRenderNodeById(id);
        if (receiver != nullptr) {
          NCustomRender::render_unsorted_custom(*receiver, scene, context, renderContext, &command);
        }
      }
    }
  }
  context.BindState(previous);
}

CVector4f build_decal_axis(const CVector3f& from, const CVector3f& to) {
  const CVector3f axis = to - from;
  const float squared = axis.MagSquared();
  const float scale = squared > 0.001f ? FastReciprocalF(squared) : 1.f;
  return CVector4f(axis.GetX() * scale, axis.GetY() * scale, axis.GetZ() * scale, 0.f);
}

CVector4f build_plane_equation_from_obbox_quad(const CQuad& quad) {
  const CPlane& plane = quad.GetPlane();
  return CVector4f(-plane.GetNormal().GetX(), -plane.GetNormal().GetY(), -plane.GetNormal().GetZ(),
                   -plane.GetConstant());
}

void CShadowDecalManager::RenderScreenSpaceShadowDecals(CGraphicsDeviceContext& context, CScene& scene,
                                                        CSceneRenderContext& renderContext, const TNodes& nodes) {
  if (nodes.empty()) {
    return;
  }
  const CGraphicsState previous = context.GetBoundState();
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CCameraSceneNode* const camera = scene.DrawCamera();
  const CTransform4f cameraToWorld = camera->GetCameraToWorld();
  transforms.BindRetroViewToWorld(cameraToWorld);
  transforms.BindProjectionState(camera->GetProjectionState());
  const CMatrix4f clipToView = NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context);
  const CTransform4f viewToWorld = transforms.GetViewToWorld();
  for (const CShadowDecalSceneNode* node : nodes) {
    if (!is_shadow_decal_mode_screenspace(node->GetMode())) {
      continue;
    }
    const rstl::ncrc_ptr< CGraphicsTextureToken >& depth = renderContext.mBuffers.x30_;
    if (depth.get() == nullptr) {
      return;
    }
    mScreenSpaceMaterial->BindTextureData(NMaterialShadowDecalRender::get_screen_depth_texture_id(), depth);
    mScreenSpaceMaterial->BindTextureData(NMaterialShadowDecalRender::get_decal_texture_id(),
                                          node->GetProjectedShadowDepth());
    CMaterialData* const data =
        mScreenSpaceMaterial->ComplexData(NMaterialShadowDecalRender::get_screenspace_params_id());
    if (data != nullptr) {
      SScreenSpaceParams& params = static_cast< TScreenSpaceParamsData* >(data)->Get();
      params.mClipToView = clipToView;
      params.mViewToShadow = CMatrix4f(node->GetWorldToShadowTransform() * viewToWorld);
      params.mOpacity.SetX(node->GetShadowOpacity());
    }
    if (mScreenSpaceMaterial->IsReady()) {
      CGraphicsState state;
      state.SetCullMode(kCM_None);
      state.SetBlendMode(kBM_Multiply);
      state.SetDepthMode(kDM_Always);
      state.SetStencilMode(kStM_Mode2);
      state.SetStencilMask(SStencilReadWriteMask(1, 1, 1));
      state.SetScissorTest(SScissorTestState::Disabled());
      context.BindExplicitState(state);
      CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *mScreenSpaceMaterial);
    }
  }
  mScreenSpaceMaterial->BindTextureData(NMaterialShadowDecalRender::get_screen_depth_texture_id(),
                                        rstl::ncrc_ptr< CGraphicsTextureToken >());
  mScreenSpaceMaterial->BindTextureData(NMaterialShadowDecalRender::get_decal_texture_id(),
                                        rstl::ncrc_ptr< CGraphicsTextureToken >());
  context.BindState(previous);
  transforms.BindProjectionState(camera->GetProjectionState());
  transforms.BindRetroViewToWorld(camera->GetCameraToWorld());
}

void CShadowDecalManager::ClearPendingDecal(CScene& scene) {
  CShadowDecalSceneNode* const node = static_cast< CShadowDecalSceneNode* >(scene.ContextNodeByNodeId(mPendingNode));
  if (node != nullptr) {
    node->SetStreamOutPending(false);
  }
  mPendingNode = NScene::kInvalidContextUniqueId;
}

// ---- helpers

void initialize_decal_stream_out_cmd(CDecalStreamOutCommand& command, EProjectionAxis axis, const COBBox& box,
                                     const CAABox& bounds, uint decal) {
  command.mDecal = decal;
  command.mBox = box;
  command.mBounds = bounds;
  COBBox::EBoxFaceId faces[6];
  if (axis == kPA_Front) {
    const CQuad base = box.GetFace(COBBox::kBF_Front);
    command.mBasePlane = build_plane_equation_from_obbox_quad(base);
    const CVector3f& origin = base.GetPoint(1);
    command.mOrigin = CVector4f(origin.GetX(), origin.GetY(), origin.GetZ(), 1.f);
    command.mAxisU = build_decal_axis(base.GetPoint(1), base.GetPoint(2));
    command.mAxisV = build_decal_axis(base.GetPoint(1), base.GetPoint(0));
    faces[0] = COBBox::kBF_Top;
    faces[1] = COBBox::kBF_Right;
    faces[2] = COBBox::kBF_Bottom;
    faces[3] = COBBox::kBF_Left;
    faces[4] = COBBox::kBF_Front;
    faces[5] = COBBox::kBF_Back;
  } else if (axis == kPA_Bottom) {
    const CQuad base = box.GetFace(COBBox::kBF_Bottom);
    command.mBasePlane = build_plane_equation_from_obbox_quad(base);
    const CVector3f& origin = base.GetPoint(0);
    command.mOrigin = CVector4f(origin.GetX(), origin.GetY(), origin.GetZ(), 1.f);
    command.mAxisU = build_decal_axis(base.GetPoint(0), base.GetPoint(3));
    command.mAxisV = build_decal_axis(base.GetPoint(0), base.GetPoint(1));
    faces[0] = COBBox::kBF_Left;
    faces[1] = COBBox::kBF_Front;
    faces[2] = COBBox::kBF_Right;
    faces[3] = COBBox::kBF_Back;
    faces[4] = COBBox::kBF_Top;
    faces[5] = COBBox::kBF_Bottom;
  } else {
    return;
  }
  for (int i = 0; i < 6; ++i) {
    command.mPlanes[i] = build_plane_equation_from_obbox_quad(box.GetFace(faces[i]));
  }
}

void initialize_decal_stream_out_mtrl(CDecalStreamOutCommand& command, CRelAngle angle) {
  NMaterialDecalGeometryStreamOut::SDecalStreamOutParams* const params =
      NMaterialDecalGeometryStreamOut::params(*command.mMaterial);
  if (params == nullptr) {
    return;
  }
  for (int i = 0; i < 6; ++i) {
    params->mPlanes[i] = command.mPlanes[i];
  }
  params->mBasePlane = command.mBasePlane;
  params->mOrigin = command.mOrigin;
  params->mAxisU = command.mAxisU;
  params->mAxisV = command.mAxisV;
  params->mNormalThreshold = CMath::FastCosR(angle.AsRadians());
}

void bind_material_instance_gfx_state(CGraphicsDeviceContext& context,
                                      const NMaterialInstance::CMaterialInstanceResource& material) {
  const EBlendMode blendMode = material.GetBlendMode();
  CGraphicsState state;
  state.SetCullMode(material.HasCullMode() ? material.GetCullMode() : kCM_Back);
  state.SetBlendMode(blendMode != EBlendMode(-1) ? blendMode : kBM_Alpha);
  state.SetDepthMode(kDM_Test);
  context.BindState(state);
}

EMaterialDataId get_shadow_decal_stream_out_params_id() { return NMaterialShadowDecalStreamOut::get_params_id(); }

void calc_decal_attn_box_params(const COBBox& box, CColor4f& plane, CColor4f& extents, float distance) {
  const CVector3f normal = box.GetTransform().GetColumn(2).AsNormalizedOrZero();
  plane = CColor4f::FromVector3f(normal, CVector3f::Dot(normal, box.GetTransform().GetTranslation()));
  extents = CColor4f::FromVector3f(box.GetSize(), 1.f);
  extents.SetAlpha(distance / box.GetSize().GetZ());
}

} // namespace NRenderDecal

// The game has these on their own.
template void rstl::reserve_by_doubling_for_push_back(
    rstl::growable_reserved_vector< NRenderDecal::CDecalStreamOutManager::SDecalGeometryBuffer, 4,
                                    rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > >&, ulong);
typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > TDecalMemoryAllocator;
typedef rstl::vector< NRenderDecal::CDecalMemoryManager::TBuffer, TDecalMemoryAllocator > TDecalMemoryBuffers;
template TDecalMemoryBuffers& rstl::key_value_vector< uint, TDecalMemoryBuffers, rstl::less< uint >,
                                      TDecalMemoryAllocator >::insert_sorted(uint&&, TDecalMemoryBuffers&&);
