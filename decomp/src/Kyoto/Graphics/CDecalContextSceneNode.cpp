#include "Kyoto/Graphics/CDecalContextSceneNode.hpp"

#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneDecalManager.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CShadowDecalManager.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/SDecalDesc.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CDecalInstanceMaterialData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialDecalCommon.hpp"
#include "Kyoto/Materials/NMaterialDeferredDecal.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Particles/NParticleSceneNode.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/shared_ptr.hpp"

typedef TPODMaterialData< SDecalSystemParams > TDecalSystemParamsData;
typedef TSceneNodeMsg1< NSceneNode::kM_0, uint, 0x44454c5f > TDeleteDecalMsg; // DEL_
typedef TSceneNodeMsg1< NSceneNode::kM_1, rstl::pair< uint, SDecalDesc >, 0x41444444 > TAddDecalMsg; // ADDD

static const uint skMaxInstances = 128;

SDecalSystemParams::SDecalSystemParams(const CColor4f& color,
                                       const rstl::memory_array< const CVector4f >& textureTransforms,
                                       const COBBox& box)
: mColor(color), mAttenuationPlane(0.f, 0.f, 0.f, 0.f), mAttenuationExtents(0.f, 0.f, 0.f, 0.f) {
  NRenderDecal::calc_decal_attn_box_params(box, mAttenuationPlane, mAttenuationExtents,
                                           NRenderDebugDefaults::skDecalAttenuation);
  if (textureTransforms.size() != 0) {
    CBasics::FastMemCopy(mTextureTransforms, textureTransforms.begin(), textureTransforms.size() * sizeof(CVector4f));
  } else {
    const CVector4f& identity = NParticleSceneNode::identity_texture_transform();
    CBasics::FastMemCopy(&mTextureTransforms[0], &identity, sizeof(CVector4f));
    CBasics::FastMemCopy(&mTextureTransforms[1], &identity, sizeof(CVector4f));
    CBasics::FastMemCopy(&mTextureTransforms[2], &identity, sizeof(CVector4f));
  }
}

CDecalMaterialDataCache::CDecalMaterialDataCache() {}

CDecalMaterialDataCache::~CDecalMaterialDataCache() {}

uint CDecalMaterialDataCache::AddDataReference(TBuildFn build, uint storeId, const SDecalMaterialTextures& textures) {
  for (int i = 0; i < mTextures.size(); ++i) {
    if (mReferences[i] != 0 && mTextures[i] == textures) {
      ++mReferences[i];
      return uint(i);
    }
  }

  rstl::single_ptr< CMaterialInstanceData > data = build(int(storeId), textures);
  if (data.get() == nullptr) {
    return uint(-1);
  }
  for (int i = 0; i < mReferences.size(); ++i) {
    if (mReferences[i] == 0) {
      mTextures[i] = textures;
      mData[i] = rstl::move(data);
      mReferences[i] = 1;
      return uint(i);
    }
  }
  rstl::reserve_by_doubling_for_push_back(mTextures);
  rstl::reserve_by_doubling_for_push_back(mData);
  rstl::reserve_by_doubling_for_push_back(mReferences);
  mTextures.push_back(textures);
  mData.push_back(rstl::move(data));
  mReferences.push_back(1);
  return uint(mTextures.size() - 1);
}

bool SDecalMaterialTextures::operator==(const SDecalMaterialTextures& other) const {
  return mAlbedo == other.mAlbedo && mNormal == other.mNormal && x60_ == other.x60_ && x90_ == other.x90_ &&
         xc0_ == other.xc0_;
}

void CDecalMaterialDataCache::RemoveDataReference(uint material) {
  if (material != uint(-1) && material < uint(mTextures.size())) {
    if (--mReferences[int(material)] == 0) {
      mData[int(material)].reset();
      mTextures[int(material)] = SDecalMaterialTextures::Invalid();
    }
  }
}

SDecalMaterialTextures SDecalMaterialTextures::Invalid() {
  return SDecalMaterialTextures(CObjectTag::Invalid(), CObjectTag::Invalid(), CObjectTag::Invalid(),
                                CObjectTag::Invalid(), CObjectTag::Invalid());
}

namespace NDecal {
SInfo::SInfo()
: mBoxToWorld(CTransform4f::skIdentity)
, mWorldToBox(CTransform4f::skIdentity)
, mBounds(CAABox::skInvertedBox)
, mBox(CTransform4f::skIdentity, CVector3f::skOneVector)
, mHalfSize(CVector3f::skOneVector)
, mHandle(uint(-1))
, mColor(1.f, 1.f, 1.f, 1.f) {}

SDeferredDecalInfo::SDeferredDecalInfo()
: mMaterial(uint(-1)), xdc_(CVector4f::skOneVector), xec_(0.f, 0.f, 0.f, 0.f) {}

SDecalRenderContext::SDecalRenderContext(EBlendMode blendMode, EMaterialTechnique technique, const COBBox& nearPlane)
: mMaterialState(mMaterial.GetState())
, mBoundState(-1)
, mBlendMode(blendMode)
, mTechnique(technique)
, mPass(technique == kMT_DeferredGBuffer ? kP_GBuffer : kP_Other)
, mNearPlane(nearPlane)
, mFirst(true) {}

SDeferredDecalData* init_deferred_decal_data() {
  SDeferredDecalData* const data = NEW SDeferredDecalData();
  data->mCommonMaterial = NMaterialDecalCommon::build_common_mtrl();
  data->mStates[0].SetDepthMode(SDepthModeState(kDTE_Enabled, ECompareFunction(6), kDWE_Disabled));
  data->mStates[0].SetCullMode(kCM_Front);
  data->mStates[1].SetDepthMode(kDM_Test);
  data->mStates[1].SetCullMode(kCM_Back);
  if (data->mInstanceMaterial.get() == nullptr) {
    CMaterialInstanceDataBuilder builder;
    data->mInstanceMaterial =
        builder
            .EmplaceComplexData< CDecalInstanceMaterialData >(NMaterialDeferredDecal::get_instance_data_id(),
                                                              skMaxInstances)
            .AddInt4(NMaterialDeferredDecal::get_draw_call_params_id(), CVector4i::skZeroVector)
            .Finalize(NMaterialDeferredDecal::get_function_desc().mTypeId, TMaterialFlags());
  }
  if (data->mInstanceBuffer.get() == nullptr) {
    CGraphicsVertexComponentCollector components(3);
    components.Add(0, kVC_16, kVDF_Float4);
    components.Add(0, kVC_17, kVDF_Float4);
    components.Add(0, kVC_18, kVDF_Float4);
    components.MarkInstanced(1);
    components.Finalize();
    const uint size = components.GetBufferStride(0) * skMaxInstances;
    data->mInstanceBuffer = NRenderInstanced::build_instance_buffer_from_components(rstl::move(components), size);
  }
  return data;
}

rstl::single_ptr< CMaterialInstanceData > build_deferred_decal_mtrl(int storeId,
                                                                    const SDecalMaterialTextures& textures) {
  const rstl::optional_object< CToken > albedo = CStoreManager::GetObj(storeId, textures.mAlbedo);
  const rstl::optional_object< CToken > normal = CStoreManager::GetObj(storeId, textures.mNormal);
  if (albedo.valid() && normal.valid()) {
    return NMaterialDeferredDecal::build_instance_textures_mtrl(*albedo, *normal);
  }
  return rstl::single_ptr< CMaterialInstanceData >();
}

// Where the middle of the near plane is. The name is a guess.
static inline CTransform4f near_plane_transform(const CTransform4f& camera, const SProjectionState& projection) {
  const float x = (projection.mRight + projection.mLeft) * 0.5f;
  const float y = (projection.mBottom + projection.mTop) * 0.5f;
  const float z = projection.mNear;
  CTransform4f xf = camera;
  xf.SetTranslation(CVector3f(x * camera.Get(0, 0) + y * camera.Get(0, 1) + camera.Get(0, 2) * z + camera.Get(0, 3),
                              x * camera.Get(1, 0) + y * camera.Get(1, 1) + camera.Get(1, 2) * z + camera.Get(1, 3),
                              x * camera.Get(2, 0) + y * camera.Get(2, 1) + camera.Get(2, 2) * z + camera.Get(2, 3)));
  return xf;
}

void render_deferred_for_pass(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                              CSceneDecalTargetManager& targets, EBlendMode blendMode, EMaterialTechnique technique,
                              uchar group, SDeferredDecalData& data) {
  const CCameraSceneNode* const camera = scene.GetDrawCamera();
  context.BindFrameBuffer(targets.MainTarget(technique));
  const SProjectionState& projection = camera->GetProjectionState();
  const COBBox nearPlane(near_plane_transform(camera->GetCameraToWorld(), projection),
                         CVector3f((projection.mRight - projection.mLeft) * 0.5f,
                                   (projection.mTop - projection.mBottom) * 0.5f, 0.001f));
  SDecalRenderContext decalContext(blendMode, technique, nearPlane);
  if (NRenderDebugDefaults::skAllowRenderDecals) {
    render_deferred_instanced(context, renderContext, targets, *camera, decalContext, group, data);
  }
  context.UnBindFrameBuffer();

  // Nothing may hold on to the pictures.
  data.mCommonMaterial->BindTextureData(NMaterialDecalCommon::get_depth_texture_id(),
                                        rstl::ncrc_ptr< CGraphicsTextureToken >());
  data.mCommonMaterial->BindTextureData(NMaterialDecalCommon::get_gbuffer_texture_id(),
                                        rstl::ncrc_ptr< CGraphicsTextureToken >());
  data.mCommonMaterial->BindTextureData(NMaterialDecalCommon::get_gbuffer_flags_texture_id(),
                                        rstl::ncrc_ptr< CGraphicsTextureToken >());
  CGraphicsState state;
  state.SetBlendMode(kBM_Opaque);
  state.SetDepthMode(kDM_Test);
  state.SetCullMode(kCM_Back);
  context.BindState(state);
}

void render_deferred_instanced(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                               CSceneDecalTargetManager& targets, const CCameraSceneNode& camera,
                               SDecalRenderContext& decalContext, uchar group, SDeferredDecalData& data) {
  CDecalInstanceMaterialData* const instances = static_cast< CDecalInstanceMaterialData* >(
      data.mInstanceMaterial->ComplexData(NMaterialDeferredDecal::get_instance_data_id()));
  if (instances == nullptr) {
    return;
  }
  CVector4i* const drawCall = data.mInstanceMaterial->Int4(NMaterialDeferredDecal::get_draw_call_params_id());
  if (drawCall == nullptr) {
    return;
  }

  const uint count = uint(data.mDecals.mActive.size());
  data.mBatches.clear();
  data.mBatches.reserve(count);
  if (count == 0) {
    return;
  }
  ulong next = 0;
  while (next < data.mDecals.mActive.size()) {
    instances->ClearInstances();
    {
      const CScopedGraphicsVertexBufferLocker lock(context, *data.mInstanceBuffer, 0,
                                                   CGraphicsVertexBufferToken::kLT_WriteDiscard);
      CTransform4f* boxToWorld = static_cast< CTransform4f* >(lock.GetData());
      data.mBatches.clear();
      data.mBatches.emplace_back();
      SDeferredBatch* batch = &data.mBatches.back();
      for (; next < data.mDecals.mActive.size(); ++next) {
        if (!data.mDecals.mActive[next]) {
          continue;
        }
        const SDeferredDecalInfo& info = data.mDecals.mInfos[int(next)];
        if (!info.mPasses.Has(EPass(decalContext.mPass)) || !renderContext.mQuery->BoxCheck(info.mBounds, group)) {
          continue;
        }
        const CMaterialInstanceData* const material = data.mMaterials.GetData(info.mMaterial);
        if (material == nullptr || !material->IsReady()) {
          continue;
        }
        const int outside = !decalContext.mNearPlane.OBBIntersectsBox(info.mBox);
        if (batch->mCameraOutside != outside || batch->mMaterial != info.mMaterial) {
          if (batch->mCount != 0) {
            data.mBatches.emplace_back();
            batch = &data.mBatches.back();
          }
          batch->mCameraOutside = outside;
          batch->mMaterial = info.mMaterial;
          batch->mFirst = instances->GetInstanceCount();
        }
        ++batch->mCount;
        *boxToWorld = info.mBoxToWorld;
        SDecalInstanceDataPOD& instance = instances->Instances()[instances->GetInstanceCount()];
        instance.x0_ = info.xdc_;
        instance.mTransform = info.mWorldToBox * context.TransformCache().GetViewToWorld();
        instance.x40_ = CVector4f(info.mColor.GetRed(), info.mColor.GetGreen(), info.mColor.GetBlue(), info.mColor.GetAlpha());
        instance.x50_ = info.xec_;
        if (instances->AddInstance() >= skMaxInstances) {
          break; // the last one is drawn again with the next ones
        }
        ++boxToWorld;
      }
    }
    if (instances->GetInstanceCount() == 0) {
      continue;
    }

    context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
    const CMaterialInstance instanceMaterial({data.mInstanceMaterial.get()});
    const CScopedMaterialDataCache cache(context, instanceMaterial,
                                         TMaterialDataMask(NMaterialDeferredDecal::get_instance_data_id()));
    for (const SDeferredBatch& drawn : data.mBatches) {
      if (decalContext.mFirst) {
        decalContext.mFirst = false;
        context.TransformCache().BindProjectionState(camera.GetProjectionState());
        context.TransformCache().BindRetroViewToWorld(camera.GetCameraToWorld());
        context.TransformCache().BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
        CGraphicsState state;
        state.SetBlendMode(decalContext.mBlendMode);
        context.BindState(state);
        CMaterialInstanceData* const common = data.mCommonMaterial.get();
        common->BindTextureData(NMaterialDecalCommon::get_depth_texture_id(), targets.RequestDepthForRead());
        if (decalContext.mTechnique == kMT_DeferredInstance) {
          common->BindTextureData(NMaterialDecalCommon::get_gbuffer_flags_texture_id(),
                                  targets.RequestGBufferFlagsForRead());
        } else if (decalContext.mTechnique == kMT_DeferredGBuffer) {
          common->BindTextureData(NMaterialDecalCommon::get_gbuffer_texture_id(), targets.RequestGBufferForRead());
          common->BindTextureData(NMaterialDecalCommon::get_gbuffer_flags_texture_id(),
                                  targets.RequestGBufferFlagsForRead());
        }
        decalContext.mMaterial.Append(renderContext.GetMaterialInstance());
        decalContext.mMaterial.Append(common);
        decalContext.mMaterialState = decalContext.mMaterial.GetState();
      } else {
        decalContext.mMaterial.RestoreState(decalContext.mMaterialState);
      }
      if (decalContext.mBoundState != drawn.mCameraOutside) {
        context.BindState(data.mStates[drawn.mCameraOutside]);
        decalContext.mBoundState = drawn.mCameraOutside;
      }
      drawCall->SetX(int(drawn.mFirst));
      decalContext.mMaterial.Append(data.mInstanceMaterial.get());
      decalContext.mMaterial.Append(data.mMaterials.GetData(drawn.mMaterial));
      CGraphicsUtilCache::Get()->DrawUniformCube_Instanced_PositionOnly(context, decalContext.mMaterial,
                                                                        *data.mInstanceBuffer, drawn.mFirst,
                                                                        drawn.mCount, decalContext.mTechnique);
    }
  }
}

SGeometryDecalData* init_geometry_decal_data() {
  SGeometryDecalData* const data = NEW SGeometryDecalData();
  CGraphicsVertexComponentCollector components(4);
  components.Add(0, kVC_Position, kVDF_Float3);
  components.Add(0, kVC_TexCoord0, kVDF_Float2);
  components.Add(0, kVC_11, kVDF_Float4);
  components.Add(0, kVC_10, kVDF_Float2);
  data->mStreamOut.InitializeStreamOutBuffers(rstl::move(components), 1);
  add_to_geometry_decal_receiver_list(*data, 0);
  return data;
}

void add_to_geometry_decal_receiver_list(SGeometryDecalData& data, ushort list) {
  if (rstl::find(data.mReceiverLists.begin(), data.mReceiverLists.end(), list) == data.mReceiverLists.end()) {
    rstl::reserve_by_doubling_for_push_back(data.mReceiverLists);
    data.mReceiverLists.push_back(list);
  }
}

rstl::optional_object< SMaterialToken > build_locked_mtrl_instance_token(int storeId, const CObjectId& id,
                                                                         const CObjectId& requester) {
  if (id == CObjectId::Invalid()) {
    return rstl::optional_object< SMaterialToken >();
  }
  const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(storeId).lock();
  if (store.get() == nullptr) {
    return rstl::optional_object< SMaterialToken >();
  }
  SMaterialToken::TMaterial token(store->GetObj(NMaterialInstanceFormat::build_tag(id, requester)));
  token.Lock();
  return rstl::optional_object< SMaterialToken >(SMaterialToken(token));
}

void push_geometry_recache_request(SGeometryDecalData& data, uint handle) {
  if (data.mPendingDecal != handle &&
      rstl::find(data.mRequests.begin(), data.mRequests.end(), handle) == data.mRequests.end()) {
    rstl::reserve_by_doubling_for_push_back(data.mRequests);
    data.mRequests.push_back(handle);
  }
}

void remove_geometry_recache_request(SGeometryDecalData& data, uint handle) {
  rstl::erase_unordered(data.mRequests, rstl::find(data.mRequests.begin(), data.mRequests.end(), handle),
                        rstl::random_access_iterator_tag());
}

void remove_geometry_stream_out_residency(SGeometryDecalData& data, SGeometryDecalInfo& info) {
  if (info.mStreamOutState == kSOS_Resident) {
    data.mStreamOut.DecResidentCount(info.mBuffer);
    info.mStreamOutState = kSOS_None;
    info.mBuffer = uint(-1);
    info.mFirstVertex = 0;
    info.mVertexCount = 0;
  }
}

void process_pending_geometry_stream_out(CGraphicsDeviceContext& context, SGeometryDecalData& data) {
  NRenderDecal::CDecalStreamOutManager& streamOut = data.mStreamOut;
  if (streamOut.GetStreamOutStatus() != NRenderDecal::CDecalStreamOutManager::kSOS_Submitted) {
    return;
  }
  const rstl::optional_object< NRenderDecal::CDecalStreamOutManager::SCompletedResults > results =
      streamOut.GetCompletedResults(context);
  if (!results.valid()) {
    return;
  }
  SGeometryDecalInfo& info = data.mDecals.mInfos[int(handle_to_index(data.mPendingDecal))];
  if (results->mStats->mOverflowed) {
    if (streamOut.GetStreamOffset() != 0) {
      streamOut.RetireCurrentStreamBuffer();
      push_geometry_recache_request(data, data.mPendingDecal);
    } else {
      remove_geometry_stream_out_residency(data, info);
      info.mStreamOutState = kSOS_TooLarge;
    }
  } else if (results->mStats->mPrimitivesWritten != 0) {
    const uint vertexCount = results->mStats->mPrimitivesWritten * 3;
    const uint buffer = streamOut.GetCurrentGeometryBufferIndex();
    const uint firstVertex = streamOut.GetCurrentVertIndex();
    streamOut.IncResidentCount(buffer);
    remove_geometry_stream_out_residency(data, info);
    info.mStreamOutState = kSOS_Resident;
    info.mBuffer = buffer;
    info.mFirstVertex = firstVertex;
    info.mVertexCount = vertexCount;
    streamOut.AdvanceStream(vertexCount);
  } else {
    remove_geometry_stream_out_residency(data, info);
    info.mStreamOutState = kSOS_NoGeometry;
  }
  data.mPendingDecal = uint(-1);
  streamOut.TransitionStatus(NRenderDecal::CDecalStreamOutManager::kSOS_Idle);
}

uint handle_to_index(uint handle) { return handle >> 1; }

void update_geometry_material_readiness(SGeometryDecalData& data) {
  for (ulong i = 0; i < data.mDecals.mActive.size(); ++i) {
    if (!data.mDecals.mActive[i]) {
      continue;
    }
    SGeometryDecalInfo& info = data.mDecals.mInfos[int(i)];
    if (!info.mMaterial.valid()) {
      continue;
    }
    SMaterialToken& material = *info.mMaterial;
    if (material.mReady && material.mToken.GetLast() != nullptr) {
      continue;
    }
    if (material.mToken.TryToCache() && material.mToken.GetLast()->IsLoadedAndReady()) {
      material.mReady = true;
    }
  }
}

void submit_new_stream_out_requests(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                    SGeometryDecalData& data) {
  NRenderDecal::CDecalStreamOutManager& streamOut = data.mStreamOut;
  if (streamOut.GetStreamOutStatus() != NRenderDecal::CDecalStreamOutManager::kSOS_Idle) {
    return;
  }
  if (data.mRetry) {
    for (ulong i = 0; i < data.mDecals.mActive.size(); ++i) {
      if (data.mDecals.mActive[i] && data.mDecals.mInfos[int(i)].mStreamOutState == kSOS_NoGeometry) {
        push_geometry_recache_request(data, data.mDecals.mInfos[int(i)].mHandle);
      }
    }
  }
  if (data.mRequests.empty()) {
    return;
  }
  const uint handle = data.mRequests.back();
  data.mRequests.pop_back();

  const SGeometryDecalInfo& info = data.mDecals.mInfos[int(handle_to_index(handle))];
  NRenderDecal::initialize_decal_stream_out_cmd(data.mCommand, NRenderDecal::EProjectionAxis(0), info.mBox,
                                                info.mBounds, info.mHandle);
  NRenderDecal::initialize_decal_stream_out_mtrl(data.mCommand, info.mAngle);
  data.mPendingDecal = info.mHandle;

  CSceneRenderQueryResult result;
  CSceneRenderQuery query;
  query.SetDrawFilter(CDrawFilter::MakeInclude(TDrawFlags(1 << 3)));
  for (ushort list : data.mReceiverLists) {
    scene.ProcessRenderQueryFromList(list, query, result);
  }
  if (result.GetNodes().size() != 0) {
    streamOut.BeginStatTracking(context);
    context.ClearBoundVertexBuffer();
    const NRenderDecal::CDecalStreamOutManager::SDecalGeometryBuffer* const buffer = streamOut.ActiveGeometryBuffer();
    context.BindVertexBufferForStreamOut(*buffer->mBuffer, streamOut.GetStreamOffset());
    for (const CRenderSceneNode* node : result.GetNodes()) {
      NCustomRender::render_unsorted_custom(*node, scene, context, renderContext, &data.mCommand);
    }
    context.UnBindStreamOutVertexBuffer();
    streamOut.EndStatTracking(context);
    streamOut.TransitionStatus(NRenderDecal::CDecalStreamOutManager::kSOS_Submitted);
  } else {
    data.mDecals.mInfos[int(handle_to_index(data.mPendingDecal))].mStreamOutState = kSOS_NoGeometry;
    data.mPendingDecal = uint(-1);
  }
}

void render_geometry_decals(CGraphicsDeviceContext& context, const CScene& scene, CSceneRenderContext& renderContext,
                            uchar group, SGeometryDecalData& data) {
  if (data.mDecals.mCount == 0) {
    return;
  }
  const CSceneRenderContext::CScopedMaterialPass pass(renderContext, kMT_ForwardRender, kMP_Unsorted);
  const CGraphicsState previous = context.GetBoundState();

  data.mSortData.clear();
  for (ulong i = 0; i < data.mDecals.mActive.size(); ++i) {
    if (!data.mDecals.mActive[i]) {
      continue;
    }
    const SGeometryDecalInfo& info = data.mDecals.mInfos[int(i)];
    if (renderContext.mQuery->BoxCheck(info.mBounds, group) && info.mStreamOutState == kSOS_Resident &&
        info.mMaterial.valid() && info.mMaterial->mReady && info.mMaterial->mToken.GetLast() != nullptr) {
      rstl::reserve_by_doubling_for_push_back(data.mSortData);
      data.mSortData.push_back(build_sort_data(uint(i), info.mSortKey));
    }
  }
  rstl::sort(data.mSortData.data(), data.mSortData.data() + data.mSortData.size());

  for (const SGeometrySortData& item : data.mSortData) {
    const SGeometryDecalInfo& info = data.mDecals.mInfos[item.mIndex];
    const SProjectionState projection = scene.GetDrawCamera()->GetProjectionState();
    SProjectionState moved = projection;
    moved.mNear += 0.01f;
    context.TransformCache().BindProjectionState(moved);
    const NRenderDecal::CDecalStreamOutManager::SDecalGeometryBuffer* const buffer =
        data.mStreamOut.GetGeometryBuffer(info.mBuffer);
    context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
    const NMaterialInstance::CMaterialInstanceResource* const material =
        info.mMaterial->mReady ? info.mMaterial->mToken.GetLast() : nullptr;

    const EBlendMode blendMode = material->GetBlendMode();
    CGraphicsState state;
    state.SetBlendMode(blendMode == EBlendMode(-1) ? kBM_Alpha : blendMode);
    state.SetDepthMode(kDM_Test);
    context.BindState(state);
    CMaterialInstance instance;
    instance.Append(renderContext.GetMaterialInstance());
    instance.Append(material->GetData());
    if (!instance.GetDataMask().Has(kMDI_XCH0)) {
      const TMaterialInstanceData_TypedSingle< TDecalSystemParamsData > params(
          skUnknownMaterialId, TMaterialFlags(), kMDI_XCH0,
          SDecalSystemParams(info.mColor, rstl::memory_array< const CVector4f >(), info.mBox));
      instance.Append(&params);
      CMaterialExec::DrawMesh(context, *buffer->mBuffer, instance, kPrim_Triangles, info.mFirstVertex,
                              info.mVertexCount, kMT_ForwardRender);
    }
    context.BindState(previous);
    context.TransformCache().BindProjectionState(projection);
  }
}

SGeometrySortData build_sort_data(uint index, short key) {
  SGeometrySortData data;
  data.mIndex = ushort(index);
  data.mSortKey = key;
  return data;
}

uint build_decal_handle(uint index, EType type) { return index >> 16 == 0 ? index * 2 | uint(type) : uint(-1); }

uint get_max_expected_decal_count() { return 128; }

EType handle_to_type(uint handle) { return EType(handle & 1); }

// The names of these two are guesses.
static inline void set_box(SInfo& info, const CTransform4f& xf, const CVector3f& halfSize) {
  info.mBoxToWorld = xf * CTransform4f::Scale(halfSize);
  info.mWorldToBox = info.mBoxToWorld.GetInverse();
  info.mBounds = CAABox(-halfSize, halfSize).GetTransformedAABox(xf);
  info.mBox = COBBox(xf, halfSize);
  info.mHalfSize = halfSize;
}
static inline void set_passes(SInfo& info, const SDecalDesc& desc) {
  info.mPasses.Set(kP_GBuffer, desc.x8e_);
  info.mPasses.Set(kP_Other, desc.x8f_);
}
} // namespace NDecal

CDecalContextSceneNode::CDecalContextSceneNode(CScene& scene, TNodeId id,
                                               const CDecalContextSceneNodeCreateData& createData,
                                               const rstl::ncrc_ptr< CDecalContextSceneNodeData >& data)
: CContextSceneNode(id, createData, data) {
  scene.DecalManager().AddDecalNode(mId);
  GeometryDecalData().mRetry = createData.RetriesGeometry();
  mTransferData.Reserve(128);
}

NDecal::SGeometryDecalData& CDecalContextSceneNode::GeometryDecalData() {
  if (mGeometryData.get() == nullptr) {
    mGeometryData.reset(NDecal::init_geometry_decal_data());
  }
  return *mGeometryData;
}

CDecalContextSceneNode::~CDecalContextSceneNode() {}

SDecalMaterialTextures::SDecalMaterialTextures(const CObjectTag& albedo, const CObjectTag& normal,
                                               const CObjectTag& x60, const CObjectTag& x90, const CObjectTag& xc0)
: mAlbedo(albedo), mNormal(normal), x60_(x60), x90_(x90), xc0_(xc0) {}

CSceneNodeMsg CDecalContextSceneNode::BuildAddDecalMsg(uint handle, const SDecalDesc& desc) {
  return TAddDecalMsg::Build(rstl::pair< uint, SDecalDesc >(handle, desc));
}

CSceneNodeMsg CDecalContextSceneNode::BuildDeleteDecalMsg(uint handle) { return TDeleteDecalMsg::Build(handle); }

void CDecalContextSceneNode::PullTransferData(CScene& scene) {
  CContextSceneNode::PullTransferData(scene);
  if (mActive) {
    static_cast< CDecalContextSceneNodeData& >(*mData).mTransferData.TransferTo(mTransferData);
  }
}

void CDecalContextSceneNode::PostPullTransferData(CScene& scene) {
  CContextSceneNode::PostPullTransferData(scene);
  ProcessPendingDecalData();
}

void CDecalContextSceneNode::ProcessPendingDecalData() {
  for (const rstl::pair< uint, bool >& change : mTransferData.mActivations) {
    const uint index = NDecal::handle_to_index(change.first);
    if (NDecal::handle_to_type(change.first) == NDecal::kT_Deferred) {
      DeferredDecalData().mDecals.mActive.set(index, change.second);
    } else {
      GeometryDecalData().mDecals.mActive.set(index, change.second);
    }
  }
  mTransferData.mActivations.clear();

  for (const rstl::pair< uint, CColor4f >& change : mTransferData.mColors) {
    const int index = int(NDecal::handle_to_index(change.first));
    NDecal::SInfo& info = NDecal::handle_to_type(change.first) == NDecal::kT_Deferred
                              ? static_cast< NDecal::SInfo& >(DeferredDecalData().mDecals.mInfos[index])
                              : GeometryDecalData().mDecals.mInfos[index];
    info.mColor = change.second;
  }
  mTransferData.mColors.clear();

  for (const rstl::pair< uint, CDecalTransformInfo >& change : mTransferData.mTransforms) {
    const int index = int(NDecal::handle_to_index(change.first));
    NDecal::SInfo* info;
    if (NDecal::handle_to_type(change.first) == NDecal::kT_Deferred) {
      info = &DeferredDecalData().mDecals.mInfos[index];
    } else {
      NDecal::SGeometryDecalData& data = GeometryDecalData();
      info = &data.mDecals.mInfos[index];
      NDecal::push_geometry_recache_request(data, info->mHandle);
    }
    if (info != nullptr) {
      NDecal::set_box(*info, change.second.mTransform, change.second.mHalfSize);
    }
  }
  mTransferData.mTransforms.clear();
}

void CDecalContextSceneNode::RemovedFromScene(CScene& scene) { scene.DecalManager().RemoveDecalNode(mId); }

void CDecalContextSceneNode::HandleMsg(CScene&, const CSceneNodeMsg& msg) {
  switch (msg.GetMsg()) {
  case NSceneNode::kM_0:
    RemoveDecal(TDeleteDecalMsg::Get(msg));
    break;
  case NSceneNode::kM_1: {
    const rstl::pair< uint, SDecalDesc >& added = TAddDecalMsg::Get(msg);
    AddDecal(added.first, added.second);
    break;
  }
  default:
    break;
  }
}

void CDecalContextSceneNode::AddDecal(uint handle, const SDecalDesc& desc) {
  const uint index = NDecal::handle_to_index(handle);
  if (NDecal::handle_to_type(handle) == NDecal::kT_Deferred) {
    NDecal::SDeferredDecalData& data = DeferredDecalData();
    data.mDecals.MakeRoom(index);
    const uint material = data.mMaterials.AddDataReference(
        NDecal::build_deferred_decal_mtrl, uint(desc.mStoreId),
        SDecalMaterialTextures(NTextureFormat::build_texture_tag(desc.mTextureId, desc.mAreaId),
                               NTextureFormat::build_texture_tag(desc.mSecondTextureId, desc.mAreaId),
                               CObjectTag::Invalid(), CObjectTag::Invalid(), CObjectTag::Invalid()));
    if (material == uint(-1)) {
      return;
    }
    NDecal::SDeferredDecalInfo& info = data.mDecals.mInfos[int(index)];
    // The game doesn't keep the material's number, so none of these is ever drawn.
    info.mColor = CColor4f(1.f, 1.f, 1.f, 1.f);
    const float halfX = CVector2f::skOneVector.GetX() * 0.5f;
    const float halfY = CVector2f::skOneVector.GetY() * 0.5f;
    info.xdc_ = CVector4f(halfX, halfY, halfX, halfY);
    info.xec_ = CVector4f(desc.x84_, 0.f, 0.f, 0.f);
    NDecal::set_box(info, desc.mTransform, desc.mHalfSize);
    NDecal::set_passes(info, desc);
    info.mHandle = handle;
    data.mDecals.mActive.set(index, desc.x90_);
    ++data.mDecals.mCount;
  } else {
    NDecal::SGeometryDecalData& data = GeometryDecalData();
    data.mDecals.MakeRoom(index);
    NDecal::SGeometryDecalInfo& info = data.mDecals.mInfos[int(index)];
    {
      rstl::optional_object< NDecal::SMaterialToken > material =
          NDecal::build_locked_mtrl_instance_token(desc.mStoreId, desc.mMaterialId, desc.mAreaId);
      if (material.valid()) {
        info.mMaterial.assign(rstl::move(*material));
      } else {
        info.mMaterial.clear();
      }
    }
    if (!info.mMaterial.valid()) {
      return;
    }
    info.mAngle = desc.mAngle;
    info.mSortKey = short(desc.x8c_);
    NDecal::set_box(info, desc.mTransform, desc.mHalfSize);
    NDecal::set_passes(info, desc);
    info.mHandle = handle;
    NDecal::push_geometry_recache_request(data, handle);
    data.mDecals.mActive.set(index, desc.x90_);
    ++data.mDecals.mCount;
  }
}

void CDecalContextSceneNode::RemoveDecal(uint handle) {
  const uint index = NDecal::handle_to_index(handle);
  if (NDecal::handle_to_type(handle) == NDecal::kT_Deferred) {
    NDecal::SDeferredDecalData& data = DeferredDecalData();
    NDecal::SDeferredDecalInfo& info = data.mDecals.mInfos[int(index)];
    data.mMaterials.RemoveDataReference(info.mMaterial);
    data.mDecals.mActive.set(index, false);
    info = NDecal::SDeferredDecalInfo();
    --data.mDecals.mCount;
  } else {
    NDecal::SGeometryDecalData& data = GeometryDecalData();
    NDecal::SGeometryDecalInfo& info = data.mDecals.mInfos[int(index)];
    NDecal::remove_geometry_stream_out_residency(data, info);
    NDecal::remove_geometry_recache_request(data, handle);
    data.mDecals.mActive.set(index, false);
    info = NDecal::SGeometryDecalInfo();
    --data.mDecals.mCount;
  }
}

void CDecalContextSceneNode::PrepareForFrame(CGraphicsDeviceContext& context) {
  NDecal::SGeometryDecalData& data = GeometryDecalData();
  NDecal::process_pending_geometry_stream_out(context, data);
  NDecal::update_geometry_material_readiness(data);
}

void CDecalContextSceneNode::AddToGeometryDecalReceiverList(ushort list) {
  NDecal::add_to_geometry_decal_receiver_list(GeometryDecalData(), list);
}

void CDecalContextSceneNode::GenerateGeometryDecals(CGraphicsDeviceContext& context, CScene& scene,
                                                    CSceneRenderContext& renderContext) {
  NDecal::submit_new_stream_out_requests(scene, context, renderContext, GeometryDecalData());
}

void CDecalContextSceneNode::RenderForGBufferPass(CGraphicsDeviceContext& context, CScene& scene,
                                                  CSceneRenderContext& renderContext,
                                                  CSceneDecalTargetManager& targets) {
  NDecal::SDeferredDecalData& data = DeferredDecalData();
  if (data.mDecals.mCount != 0) {
    targets.SetupForGBufferPass();
    NDecal::render_deferred_for_pass(context, scene, renderContext, targets, kBM_Alpha, kMT_DeferredInstance,
                                     GetGroup(), data);
  }
}

NDecal::SDeferredDecalData& CDecalContextSceneNode::DeferredDecalData() {
  if (mDeferredData.get() == nullptr) {
    mDeferredData.reset(NDecal::init_deferred_decal_data());
  }
  return *mDeferredData;
}

void CDecalContextSceneNode::RenderForColorPass(CGraphicsDeviceContext& context, CScene& scene,
                                                CSceneRenderContext& renderContext,
                                                CSceneDecalTargetManager& targets) {
  NDecal::SDeferredDecalData& data = DeferredDecalData();
  if (data.mDecals.mCount != 0) {
    NDecal::render_deferred_for_pass(context, scene, renderContext, targets, kBM_Alpha, kMT_DeferredInstance,
                                     GetGroup(), data);
  }
}

void CDecalContextSceneNode::RenderGeometryDecals(CGraphicsDeviceContext& context, const CScene& scene,
                                                  CSceneRenderContext& renderContext) {
  if (NRenderDebugDefaults::skAllowRenderDecals) {
    NDecal::render_geometry_decals(context, scene, renderContext, GetGroup(), GeometryDecalData());
  }
}

NDecal::SDeferredDecalData::~SDeferredDecalData() {}

NDecal::SGeometryDecalData::~SGeometryDecalData() {}
