#include "MetroidPrime/NRenderDecalMPT.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CDecalMemoryManager.hpp"
#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneDecalManager.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/CScopedRasterizerDiscard.hpp"
#include "Kyoto/Graphics/CShadowDecalManager.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NDecal.hpp"
#include "Kyoto/Graphics/NGraphicsPerf.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"
#include "Kyoto/Materials/NMaterialDecalGeometryStreamOut.hpp"
#include "Kyoto/Materials/NMaterialDecalTraceParams.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "MetroidPrime/CDecalContextSceneNodeMPT.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

typedef TPODMaterialData< SDecalSystemParams > TDecalSystemParamsData;

namespace NRenderDecalMPT {
namespace {
// What the shader that looks for the surface gets. The names of these are guesses.
struct SDecalTraceParams {
  inline SDecalTraceParams()
  : mClipToView(CMatrix4f::skIdentity)
  , mViewToWorld(CTransform4f::skIdentity)
  , mViewToWorldInverseTranspose(CTransform4f::skIdentity)
  , mRotation(CTransform4f::skIdentity)
  , mBoxSize(CVector4f::skOneVector) {}

  CMatrix4f mClipToView;
  CTransform4f mViewToWorld;
  CTransform4f mViewToWorldInverseTranspose;
  CTransform4f mRotation;
  CVector4f mBoxSize;
};
CHECK_SIZEOF(SDecalTraceParams, 0xe0);
typedef TPODMaterialData< SDecalTraceParams > TDecalTraceParamsData;

// What it answers.
struct SDecalTraceResult {
  uchar x0_[0xa0];
  CVector4f mTranslation; // of the decal's box
  CVector4f mColumns[3];
};
CHECK_SIZEOF(SDecalTraceResult, 0xe0);
} // namespace

static const uint skMaximumVertices = 0x8000;
static const CColor4f skClearColor(0.f, 0.f, 0.f, 1.f);

static inline CVector3f xyz(const CVector4f& v) { return CVector3f(v.GetX(), v.GetY(), v.GetZ()); }

static inline void add_decal_components(CGraphicsVertexComponentCollector& components) {
  components.Add(0, kVC_Position, kVDF_Float3);
  components.Add(0, kVC_TexCoord0, kVDF_Float2);
  components.Add(0, kVC_11, kVDF_Float4);
  components.Add(0, kVC_10, kVDF_Float2);
}

// Room for that many T.
template < typename T >
static inline rstl::ncrc_ptr< CGraphicsStorageBufferToken > BuildStorageBufferOf(uint count, CStorageBufferFlags flags) {
  const SBuildStorageBufferParams params(count, sizeof(T), flags);
  return CGraphicsUtil::BuildShaderStorageBuffer(params);
}

SDecalRenderParams::SDecalRenderParams(uint lists) : mLists(lists) {}

CDecalRenderGen::CDecalRenderGen() : mStreamOut(skMaximumVertices) {
  mTimes.clear();
  {
    CGraphicsVertexComponentCollector components(4);
    add_decal_components(components);
    components.Finalize();
    mStreamOut.InitializeStreamOutBuffers(rstl::move(components), 0);
  }
  AddToDecalReceiverQueryList(0);
  ReserveCmdStorage(3);
  for (int i = 0; i < 3; ++i) {
    TProfile profile = CGraphicsTokenFactory::BuildProfileToken();
    profile->SetMetricMask(NGraphicsPerf::TMetricMask(1 << NGraphicsPerf::kM_GpuTime));
    mFreeProfiles.emplace_back(rstl::move(profile));
  }
}

[[gnu::noinline]] void CDecalRenderGen::AddToDecalReceiverQueryList(ushort list) {
  if (rstl::find(mReceiverLists.begin(), mReceiverLists.end(), list) == mReceiverLists.end()) {
    rstl::reserve_by_doubling_for_push_back(mReceiverLists);
    mReceiverLists.push_back(list);
  }
}

void CDecalRenderGen::ReserveCmdStorage(ulong count) {
  mEntries.reserve(count);
  while (mEntries.size() < mEntries.capacity()) {
    mEntries.push_back(TPendingPtr(NEW SDecalPendingEntry()));
    NRenderDecal::CDecalTraceCommand& trace = mEntries.back()->mTrace;
    trace.mTarget = CGraphicsUtil::BuildFrameBufferSimple(1, 1, ETextureFormat(12), ETextureFormat(19));
    trace.mResult = BuildStorageBufferOf< SDecalTraceResult >(1, CStorageBufferFlags(1));
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(kMDI_TCH0, rstl::ncrc_ptr< CGraphicsTextureToken >())
        .AddTextureRaw(kMDI_TCH1, rstl::ncrc_ptr< CGraphicsTextureToken >())
        .EmplaceComplexData< TDecalTraceParamsData >(kMDI_XCH0, SDecalTraceParams())
        .EmplaceComplexData< CMaterialStorageBufferData >(kMDI_XCH1, trace.mResult);
    trace.mParams = builder.Finalize(NMaterialDecalTraceParams::get_function_desc().mTypeId, TMaterialFlags());
  }
}

CDecalRenderGen::~CDecalRenderGen() {}

void CDecalRenderGen::GenerateDecalGeometry(CScene& scene, CGraphicsDeviceContext& context,
                                            CSceneRenderContext& renderContext) {
  if (mStreamOut.GetStreamOutStatus() != NRenderDecal::CDecalStreamOutManager::kSOS_Idle) {
    return;
  }
  if (mActive.size() == 0) {
    InitPendingDecalRenderCommands(scene);
    mActiveDecals.reserve(ulong(mActive.size()));
    for (const TPendingPtr& entry : mActive) {
      mActiveDecals.push_back(entry->mStreamOut.mDecal);
    }
  }
  if (mActive.size() == 0) {
    return;
  }

  mStreamOut.TransitionStatus(NRenderDecal::CDecalStreamOutManager::kSOS_Submitted);
  CSceneRenderQueryResult receivers;
  CSceneRenderQuery query;
  query.SetDrawFilter(CDrawFilter::MakeInclude(TDrawFlags(1 << 5)));
  for (ushort list : mReceiverLists) {
    scene.ProcessRenderQueryFromList(list, query, receivers);
  }
  if (NRenderDebugDefaults::skShotDecalAllowTrace) {
    {
      // What is where the shot hit, drawn from close by into a single pixel.
      CGraphicsTransformCache& cache = context.TransformCache();
      const CGraphicsTransformCache transforms = cache;
      CGraphicsFrameBufferToken* const frameBuffer = context.GetBoundFrameBuffer();
      const CScopedDepthRangeResetter depthRange(context, 0.f, 1.f);
      for (const TPendingPtr& entry : mActive) {
        NRenderDecal::CDecalTraceCommand& trace = entry->mTrace;
        if (trace.mTarget.get() == nullptr) {
          continue;
        }
        trace.BeginStatTracking(context, NRenderDecal::kDTP_Phase0);
        CGraphicsState clear;
        clear.SetClearDepth(1.f);
        clear.SetClearColor(skClearColor);
        context.BindState(clear);
        context.BindFrameBuffer(*trace.mTarget);
        context.ClearTarget(CClearTargets(uchar(3)));
        cache.BindProjectionState(trace.mProjection);
        cache.BindRetroViewToWorld(trace.mViewToWorld);
        cache.BindModelToWorld(CTransform4f::skIdentity);
        CGraphicsState state;
        state.SetBlendMode(kBM_Opaque);
        state.SetDepthMode(kDM_TestAndWrite);
        state.SetCullMode(kCM_Back);
        context.BindState(state);
        trace.mBounds = trace.mBox.CalculateAABox();
        for (const CRenderSceneNode* node : receivers.GetNodes()) {
          NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, &trace);
        }
        context.UnBindFrameBuffer();
        trace.EndStatTracking(context, NRenderDecal::kDTP_Phase0);
      }
      cache = transforms;
      cache.MarkChanged();
      if (frameBuffer != nullptr) {
        context.BindFrameBuffer(*frameBuffer);
      }
      context.InsertBarrier(kBT_WaitFor0);
    }

    // Then a shader turns the decal's box to that surface.
    for (const TPendingPtr& entry : mActive) {
      NRenderDecal::CDecalTraceCommand& trace = entry->mTrace;
      trace.BeginStatTracking(context, NRenderDecal::kDTP_Phase1);
      if (trace.mTarget.get() != nullptr && trace.mParams.get() != nullptr) {
        trace.mParams->BindTextureData(kMDI_TCH0, trace.mTarget->GetDepthAttachment());
        trace.mParams->BindTextureData(kMDI_TCH1, trace.mTarget->GetColorAttachment(0));
        CMaterialData* const data = trace.mParams->ComplexData(kMDI_XCH0);
        if (data != nullptr) {
          SDecalTraceParams& params = static_cast< TDecalTraceParamsData* >(data)->Get();
          CTransform4f worldToView;
          CGraphicsMath::CreateNativeWorldToView(trace.mViewToWorld, worldToView);
          params.mClipToView = CGraphicsMath::BuildProjectionMatrixInverse(trace.mProjection);
          params.mViewToWorld = worldToView.GetInverse();
          params.mViewToWorldInverseTranspose = params.mViewToWorld.GetInverseTranspose();
          params.mRotation = CTransform4f::RotateZ(entry->mStreamOut.mAngle);
          const CVector3f& size = entry->mStreamOut.mBox.GetSize();
          params.mBoxSize = CVector4f(size.GetX(), size.GetY(), size.GetZ(), 0.f);
        }
        SMaterialDrawInfo info(EMaterialTechnique(-1), EMaterialPass(-1), nullptr, 0, 0);
        if (const CMaterial* const applied = CMaterialExec::ApplyMaterial(context, *trace.mParams, info)) {
          context.ClearBoundVertexBuffer();
          {
            const CScopedRasterizerDiscard discard(context);
            context.DrawPrimitives(EPrimitive(0), 0, 1);
          }
          applied->DetachMaterial(context, info);
        }
      }
      trace.EndStatTracking(context, NRenderDecal::kDTP_Phase1);
    }
    context.InsertBarrier(kBT_WaitFor4);

    for (const TPendingPtr& entry : mActive) {
      NRenderDecal::CDecalStreamOutCommand& command = entry->mStreamOut;
      if (entry->mTrace.mTarget.get() == nullptr || entry->mTrace.mParams.get() == nullptr) {
        continue;
      }
      command.mMaterial = command.mGpuParamsMaterial;
      CMaterialData* const data =
          command.mMaterial->ComplexData(NMaterialDecalGeometryStreamOut::get_storage_buffer_id());
      if (data != nullptr) {
        static_cast< CMaterialStorageBufferData* >(data)->SetBuffer(entry->mTrace.mResult);
      }
    }
  } else {
    for (const TPendingPtr& entry : mActive) {
      entry->mStreamOut.mMaterial = entry->mStreamOut.mGeometryMaterial;
    }
  }

  mStreamOut.BeginStatTracking(context);
  ApplyDecalRenderCommands(scene, context, renderContext, mActive, receivers.GetNodes());
  mStreamOut.EndStatTracking(context);
}

void CDecalRenderGen::InitPendingDecalRenderCommands(CScene& scene) {
  CDecalContextSceneNodeMPT* const node = DecalContextSceneNode(scene);
  if (node == nullptr) {
    return;
  }
  ReserveCmdStorage(ulong(long(node->mWaiting.size())));
  uint count = 0;
  const float backup = NRenderDebugDefaults::skShotDecalTraceBackupAmt;
  const bool traces = NRenderDebugDefaults::skShotDecalAllowTrace;
  for (uint decal : node->mWaiting) {
    if (!node->mActiveDecals[decal]) {
      continue;
    }
    const CDecalContextSceneNodeMPT::SCollisionDecalInfo& info = node->mInfos.data()[decal];
    TPendingPtr& entry = mEntries[int(count++)];
    NRenderDecal::initialize_decal_stream_out_cmd(entry->mStreamOut, NRenderDecal::kPA_Front, info.mBox, info.mBounds,
                                                  info.mDecal);
    entry->mStreamOut.mAngle = info.mRotation;
    if (traces) {
      const CVector3f& start = info.mRay.GetStart();
      const CUnitVector3f& direction = info.mRay.GetDirection();
      const CVector3f eye(start.GetX() - backup * direction.GetX(), start.GetY() - backup * direction.GetY(),
                          start.GetZ() - backup * direction.GetZ());
      const CTransform4f xf = CTransform4f::LookAt(
          eye,
          CVector3f(eye.GetX() + direction.GetX(), eye.GetY() + direction.GetY(), eye.GetZ() + direction.GetZ()),
          CVector3f::skUpVector, 1.9073486e-06f);
      const float length = backup + (info.mRay.GetLength() + info.mRay.GetLength());
      const float half = length * 0.5f;
      const COBBox box(
          xf.AsTranslated(CVector3f(xf.Get(0, 2) * half, half * xf.Get(1, 2), half * xf.Get(2, 2))),
          CVector3f(0.1f, 0.1f, half));
      const SProjectionState projection = SProjectionState::BuildOrthographic(0.1f, -0.1f, -0.1f, 0.1f, 0.f, length);
      entry->mTrace.mViewToWorld = xf;
      entry->mTrace.mProjection = projection;
      entry->mTrace.mBox = box;
    }
  }
  node->mWaiting.clear();
  mActive = rstl::memory_array< TPendingPtr >(mEntries.data(), long(ulong(count)));
}

void CDecalRenderGen::ApplyDecalRenderCommands(CScene& scene, CGraphicsDeviceContext& context,
                                               CSceneRenderContext& renderContext,
                                               rstl::memory_array< TPendingPtr >& entries,
                                               const rstl::vector< CRenderSceneNode* >& receivers) {
  if (entries.size() == 0) {
    return;
  }
  context.ClearBoundVertexBuffer();
  const NRenderDecal::CDecalStreamOutManager::SDecalGeometryBuffer* const buffer = mStreamOut.ActiveGeometryBuffer();
  context.BindVertexBufferForStreamOut(*buffer->mBuffer, mStreamOut.GetStreamOffset());
  for (const TPendingPtr& entry : entries) {
    NRenderDecal::initialize_decal_stream_out_mtrl(
        entry->mStreamOut, CRelAngle::FromDegrees(NRenderDebugDefaults::skShotDecalPlaneNormalThreshold));
    for (const CRenderSceneNode* node : receivers) {
      NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, &entry->mStreamOut);
    }
  }
  context.UnBindStreamOutVertexBuffer();
}

void CDecalRenderGen::UpdateTimers(CGraphicsDeviceContext& context) {
  while (!mWaitingProfiles.empty()) {
    if (!mWaitingProfiles[0]->IsComplete(context)) {
      return;
    }
    mTimes.push_front(NGraphicsPerf::get_gpu_time_in_milliseconds(*mWaitingProfiles[0]));
    mFreeProfiles.push_back(mWaitingProfiles[0]);
    mWaitingProfiles.erase(mWaitingProfiles.begin(), mWaitingProfiles.begin() + 1);
  }
}

bool CDecalRenderGen::StartTiming(CGraphicsDeviceContext& context) {
  if (mFreeProfiles.empty()) {
    return false;
  }
  mProfile = rstl::move(mFreeProfiles.back());
  mFreeProfiles.pop_back();
  mProfile->Begin(context);
  return true;
}

void CDecalRenderGen::StopTiming(CGraphicsDeviceContext& context) {
  mProfile->End(context);
  mWaitingProfiles.emplace_back(rstl::move(mProfile));
}

void CDecalRenderGen::RenderDecalGeometry(CScene& scene, CGraphicsDeviceContext& context,
                                          CSceneRenderContext& renderContext, const SDecalRenderParams& params) {
  const bool timed = StartTiming(context);
  CDecalContextSceneNodeMPT* const node = DecalContextSceneNode(scene);
  if (node != nullptr && node->mInfos.size() != 0) {
    const uint count = uint(node->mInfos.size());
    const uint words = (count + 31) / 32;
    uint* const visible = static_cast< uint* >(__builtin_alloca(words * sizeof(uint)));
    __builtin_memset(visible, 0, words * sizeof(uint));
    for (ulong i = 0; i < count; ++i) {
      if (!node->mActiveDecals[i]) {
        continue;
      }
      const CDecalContextSceneNodeMPT::SCollisionDecalInfo& info = node->mInfos.data()[i];
      if (info.mHasTriangles && (params.mLists & info.mFlags) != 0 &&
          renderContext.mQuery->BoxCheck(info.mBounds, node->GetGroup())) {
        visible[uint(i) / 32] |= 1u << (i % 32);
      }
    }

    // Nearer to the camera than the surface.
    CCameraSceneNode* const camera = scene.DrawCamera();
    const CTransform4f cameraToWorld = camera->GetCameraToWorld();
    const SProjectionState projection = camera->GetProjectionState();
    SProjectionState moved = camera->GetProjectionState();
    moved.mNear += 0.01f;
    camera->SetCameraToWorldAndProjectionState(cameraToWorld, moved);
    CGraphicsTransformCache& cache = context.TransformCache();
    cache.BindProjectionState(camera->GetProjectionState());
    cache.BindRetroViewToWorld(camera->GetCameraToWorld());
    CGraphicsState state;
    const CGraphicsState previous = context.GetBoundState();
    cache.BindModelToWorld(CTransform4f::skIdentity);
    state.SetBlendMode(kBM_Alpha);
    state.SetDepthMode(SDepthModeState(EDepthTestEnabled(1), ECompareFunction(4), EDepthWriteEnabled(0)));
    context.BindState(state);

    // The ones that make it brighter come last.
    for (int pass = 0; pass < 2; ++pass) {
      for (ulong i = 0; i < uint(node->mInfos.size()); ++i) {
        if (((visible[uint(i) / 32] >> (i % 32)) & 1) == 0) {
          continue;
        }
        const CDecalContextSceneNodeMPT::SCollisionDecalInfo& info = node->mInfos.data()[i];
        const NRenderDecal::CDecalStreamOutManager::SDecalGeometryBuffer* const buffer =
            mStreamOut.GetGeometryBuffer(info.mBuffer);
        for (const CDecalContextSceneNodeMPT::SMtrlLayer& layer : info.mLayers) {
          if (!layer.mMaterial.valid() || !layer.mMaterial->HasLoaded()) {
            continue;
          }
          const TLockedToken< NMaterialInstance::CMaterialInstanceResource > material(*layer.mMaterial);
          if (!material->IsLoadedAndReady()) {
            continue;
          }
          const CDecalMaterialOverride* const changed = layer.mOverride.get();
          float alpha = 1.f;
          if (changed != nullptr) {
            alpha = changed->mAlpha;
            if (alpha <= 0.f) {
              continue;
            }
          }
          const EBlendMode blendMode = material->GetBlendMode();
          if ((pass == 1) != (blendMode == kBM_Add || blendMode == kBM_Additive)) {
            continue;
          }
          NRenderDecal::bind_material_instance_gfx_state(context, **material);
          CMaterialInstance instance;
          if (changed != nullptr) {
            instance.Append(changed->mMaterialData.get());
          }
          instance.Append(material->GetData());
          if (instance.GetDataMask().Has(kMDI_XCH0)) {
            continue;
          }
          rstl::memory_array< const CVector4f > textureTransforms;
          if (changed != nullptr) {
            textureTransforms = rstl::memory_array< const CVector4f >(changed->mTextureTransforms.data(),
                                                                      changed->mTextureTransforms.size());
          }
          const TMaterialInstanceData_TypedSingle< TDecalSystemParamsData > systemParams(
              skUnknownMaterialId, TMaterialFlags(), kMDI_XCH0,
              SDecalSystemParams(CColor4f::ScaleRGB(info.mColor, alpha), textureTransforms, info.mBox));
          instance.Append(&systemParams);
          if (instance.IsReady()) {
            CMaterialExec::DrawMesh(context, *buffer->mBuffer, instance, kPrim_Triangles, info.mFirstVertex,
                                    info.mEndVertex - info.mFirstVertex, kMT_ForwardRender);
          }
        }
      }
    }
    context.BindState(previous);
    camera->SetCameraToWorldAndProjectionState(cameraToWorld, projection);
    cache.BindProjectionState(camera->GetProjectionState());
    cache.BindRetroViewToWorld(camera->GetCameraToWorld());
  }
  if (timed) {
    StopTiming(context);
  }

  CDecalContextSceneNodeMPT* const timedNode = DecalContextSceneNode(scene);
  if (timedNode != nullptr) {
    if (mTimes.empty()) {
      timedNode->mRenderTime = 0.f;
    } else {
      const auto begin = mTimes.begin();
      const auto end = mTimes.end();
      const float count = float(end - begin);
      auto time = begin;
      float sum = *time;
      for (++time; time != end; ++time) {
        sum += *time;
      }
      timedNode->mRenderTime = sum / count;
    }
  }
}

CDecalContextSceneNodeMPT* CDecalRenderGen::DecalContextSceneNode(CScene& scene) {
  const auto& nodes = scene.ShotDecalManager().GetNodes();
  return nodes.size() != 0 ? static_cast< CDecalContextSceneNodeMPT* >(scene.ContextNodeByNodeId(nodes[0])) : nullptr;
}

void CDecalRenderGen::UpdatePendingData(CScene& scene, CGraphicsDeviceContext& context) {
  UpdateTimers(context);
  CDecalContextSceneNodeMPT* const node = DecalContextSceneNode(scene);
  if (node == nullptr) {
    return;
  }
  for (uint buffer : node->mReleasedBuffers) {
    mStreamOut.DecResidentCount(buffer);
  }
  node->CleanupGeometryBufferIdx();
  if (mStreamOut.GetStreamOutStatus() != NRenderDecal::CDecalStreamOutManager::kSOS_Submitted) {
    return;
  }
  const rstl::optional_object< NRenderDecal::CDecalStreamOutManager::SCompletedResults > results =
      mStreamOut.GetCompletedResults(context);
  if (!results.valid()) {
    return;
  }
  const SStreamOutStats& stats = *results->mStats;
  if (!stats.mOverflowed) {
    const uint index = mStreamOut.GetCurrentGeometryBufferIndex();
    const uint vertices = stats.mPrimitivesWritten * 3;
    const uint first = mStreamOut.GetCurrentVertIndex();
    CDecalContextSceneNodeMPT::SCollisionDecalInfo* const info = node->DecalInfo(mActiveDecals[0]);
    if (info != nullptr) {
      info->mBuffer = index;
      info->mFirstVertex = first;
      info->mEndVertex = first + vertices;
      info->mHasTriangles = true;
      SDecalPendingEntry* const entry = mActive[0].get();
      if (entry != nullptr && NRenderDebugDefaults::skShotDecalAllowTrace && entry->mTrace.mResult.get() != nullptr) {
        const CScopedGraphicsStorageBufferLocker lock(context, *entry->mTrace.mResult,
                                                      CGraphicsStorageBufferToken::kLT_Read);
        const SDecalTraceResult* const result = static_cast< const SDecalTraceResult* >(lock.GetData());
        if (result != nullptr) {
          const CTransform4f xf = CTransform4f::FromColumns(xyz(result->mColumns[0]), xyz(result->mColumns[1]),
                                                            xyz(result->mColumns[2]), xyz(result->mTranslation));
          info->mBox = COBBox(xf, info->mBox.GetSize());
          info->mBounds = info->mBox.CalculateAABox();
        }
      }
      mStreamOut.IncResidentCount(index);
    }
    mActiveDecals.clear();
    mActive = rstl::memory_array< TPendingPtr >();
    mStreamOut.AdvanceStream(vertices);
  } else if (mStreamOut.GetStreamOffset() != 0) {
    mStreamOut.RetireCurrentStreamBuffer(); // the same again, into another one
  } else {
    mActiveDecals.clear();
    mActive = rstl::memory_array< TPendingPtr >();
  }
  mStreamOut.TransitionStatus(NRenderDecal::CDecalStreamOutManager::kSOS_Idle);
}

void pre_cache_weapon_decal_memory() {
  CGraphicsVertexComponentCollector components(4);
  add_decal_components(components);
  components.Finalize();
  const uint stride = components.GetBufferStride(0);
  SBuildVertexBufferParams params;
  params.mComponents = rstl::move(components.Components());
  params.mVertexCount = skMaximumVertices;
  params.x24_ = 1;
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(
      SVertexDataBuffer(0, EBufferType(2), rstl::auto_ptr< uchar >(), stride * skMaximumVertices));
  NRenderDecal::pre_cache_decal_buffer(params);
}

} // namespace NRenderDecalMPT
