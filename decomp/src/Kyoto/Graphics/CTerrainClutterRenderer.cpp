#include "Kyoto/Graphics/CTerrainClutterRenderer.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialTerrainClutterInstances.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

// Asks for the shaders that draw instances.
static const CMaterialInstanceData_Query skInstancedMaterial(skUnknownMaterialId, TMaterialFlags(kMF_MFIN));

CTerrainClutterRenderer::CTerrainClutterRenderer(
    IObjectStore& store, const CObjectId& requester,
    const rstl::ncrc_ptr< NTerrainClutter::CTerrainClutterData >& data, uint maxTileInstances, float tileDistance)
: mData(data)
, mIsReady(false)
, mModelCount(0)
, mModelRefCount(0)
, mSourceInstanceSize(NTerrainClutter::get_clutter_source_instance_size())
, mRenderInstanceSize(NTerrainClutter::get_clutter_render_instance_size())
, mDistanceMax(0.0f)
, mFadeRange(0.0f)
, mBounds(CAABox::skInvertedBox)
, mMaxInstances(0) {
  if (!mData) {
    return;
  }
  const rstl::vector< CObjectId >& models = mData->GetClutterModelIds();
  mModelCount = models.size();
  mModelOffsets.resize(mModelCount);
  mModels.reserve(mModelCount);
  mModelPointers.reset(static_cast< const CRenderModel** >(
      CMemory::Alloc(ulong(long(mModelCount)) * sizeof(const CRenderModel*), IAllocator::EHint(0),
                     IAllocator::EScope(1), 8, "NA", "CRenderModel const *")));
  mDistanceMax = mData->GetClutterDistanceMax();
  mFadeRange = mData->GetClutterFadeRange();
  mMaxInstances = uint(NTerrainClutter::compute_max_instances(mDistanceMax, tileDistance, int(maxTileInstances)));
  for (const CObjectId& model : models) {
    mModels.push_back(TLockedToken< CRenderModel >(store.GetObj(NModelFormat::build_model_tag(model, requester))));
  }
  BuildInputInstanceBuffer();
  BuildStreamOutInstanceBuffer(mRenderInstances);
  mStorageBuffer = CGraphicsUtil::BuildShaderStorageBuffer(
      SBuildStorageBufferParams(mMaxInstances, uint(mSourceInstanceSize), CStorageBufferFlags(3u)));
  mStreamOutMaterial = NMaterialTerrainClutterInstances::build_stream_out_material(
      mStorageBuffer, NMaterialTerrainClutterInstances::kCIM_VertexStage);
}

void CTerrainClutterRenderer::BuildInputInstanceBuffer() {
  CGraphicsVertexComponentCollector components(1);
  components.Add(0, kVC_TexCoord0, kVDF_Float4);
  components.MarkInstanced(1);
  components.Finalize();
  SBuildVertexBufferParams params;
  params.mComponents = components.GetComponents();
  params.mVertexCount = mMaxInstances;
  params.x24_ = SBuildVertexBufferParams::kCA_2;
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(
      SVertexDataBuffer(0, kBT_1, rstl::auto_ptr< uchar >(), uint(mSourceInstanceSize) * mMaxInstances));
  mSourceInstances.mBuffer = CGraphicsUtil::BuildVertexBufferFromParams(params);
  mSourceInstances.mStride = uint(mSourceInstanceSize);
  mSourceInstances.mCount = int(mMaxInstances);
}

void CTerrainClutterRenderer::BuildStreamOutInstanceBuffer(SInstanceBufferData& data) {
  CGraphicsVertexComponentCollector components(5);
  components.Add(0, kVC_14, kVDF_13);
  components.Add(0, kVC_Color1, kVDF_Float4);
  components.Add(0, kVC_16, kVDF_Float4);
  components.Add(0, kVC_17, kVDF_Float4);
  components.Add(0, kVC_18, kVDF_Float4);
  components.MarkInstanced(1);
  components.Finalize();
  SBuildVertexBufferParams params;
  params.mComponents = rstl::move(components.Components());
  params.mVertexCount = mMaxInstances;
  params.x24_ = SBuildVertexBufferParams::kCA_0;
  rstl::vector< SVertexDataBuffer, TGraphicsAllocator > buffers;
  buffers.reserve(1);
  buffers.push_back(
      SVertexDataBuffer(0, kBT_2, rstl::auto_ptr< uchar >(), uint(mRenderInstanceSize) * params.mVertexCount));
  params.mBuffers = rstl::move(buffers);
  data.mStride = components.GetBufferStride(0);
  data.mBuffer = CGraphicsUtil::BuildVertexBufferFromParams(params);
}

CTerrainClutterRenderer::~CTerrainClutterRenderer() {}

void CTerrainClutterRenderer::UpdateInstances(CGraphicsDeviceContext& context,
                                              const rstl::single_ptr< uchar >& instances,
                                              rstl::vector< NTerrainClutter::SModelInstanceCounts >& counts,
                                              int count) {
  mRenderInstances.mModelCounts.swap(counts);
  mRenderInstances.mCount = count;
  if (!mRenderInstances.ShouldRender()) {
    return;
  }
  const CScopedGraphicsStorageBufferLocker lock(context, *mStorageBuffer,
                                                CGraphicsStorageBufferToken::kLT_WriteDiscard);
  if (lock.GetData() != nullptr) {
    CBasics::FastMemCopy(lock.GetData(), instances.get(), mSourceInstanceSize * count);
  }
}

bool CTerrainClutterRenderer::SInstanceBufferData::ShouldRender() const {
  return mCount > 0 && mModelCounts.size() != 0;
}

int CTerrainClutterRenderer::GetMaxInstances() const { return int(mMaxInstances); }

float CTerrainClutterRenderer::GetClutterFadeOutDistance() const { return mDistanceMax - mFadeRange; }

float CTerrainClutterRenderer::GetClutterFadeOutRange() const {
  return 1.0f - mFadeRange >= 0.0f ? 1.0f : 1.0f / mFadeRange;
}

float CTerrainClutterRenderer::GetClutterFadeOutSinkDistance() const {
  return mData ? mData->GetClutterFadeSinkDistance() : 0.0f;
}

float CTerrainClutterRenderer::GetClutterFadeOutScale() const { return mData ? mData->GetClutterFadeScale() : 1.0f; }

void CTerrainClutterRenderer::UpdateModelReadiness() {
  if (mIsReady) {
    return;
  }
  for (int i = 0; i < mModels.size(); ++i) {
    TCachedToken< CRenderModel > model(mModels[i]);
    if (!model.TryToCache() || !model.GetLast()->GetMaterialCache().IsReady()) {
      return;
    }
  }
  for (int i = 0; i < mModelCount; ++i) {
    const TLockedToken< CRenderModel > model(mModels[i]);
    mModelPointers.get()[i] = *model;
  }
  mIsReady = true;
}

void CTerrainClutterRenderer::PreRenderForContext(CGraphicsDeviceContext&) { UpdateModelReadiness(); }

void CTerrainClutterRenderer::GenerateStreamOutInstances(CGraphicsDeviceContext& context, const CSceneRenderContext&,
                                                         const rstl::ncrc_ptr< CMaterialInstanceData >& material,
                                                         const CTransform4f& xf) {
  if (!mIsReady || !mRenderInstances.ShouldRender()) {
    return;
  }
  context.TransformCache().BindModelToWorld(xf);
  CMaterialInstance instance;
  instance.Append(mStreamOutMaterial.get());
  instance.Append(material.get());
  SMaterialDrawInfo info;
  if (const CMaterial* const applied = CMaterialExec::ApplyMaterial(context, instance, info)) {
    context.ClearBoundVertexBuffer();
    context.BindVertexBufferForStreamOut(*mRenderInstances.mBuffer, 0);
    context.DrawPrimitives(EPrimitive(0), 0, uint(mRenderInstances.mCount));
    context.UnBindStreamOutVertexBuffer();
    applied->DetachMaterial(context, info);
  }
}

void CTerrainClutterRenderer::RenderClutterModels(CGraphicsDeviceContext& context,
                                                  const CSceneRenderContext& renderContext) {
  if (!mIsReady || !mRenderInstances.ShouldRender()) {
    return;
  }
  context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
  CMaterialInstance instance;
  instance.Append(&skInstancedMaterial);
  instance.Append(renderContext.mMaterialInstance);
  const CModelRenderState state;
  const CModelRenderableDrawContext drawContext(&renderContext, nullptr, nullptr, &state, nullptr, nullptr, 1, 0);
  CModelRenderableDrawHelper helper(context, drawContext);
  uint firstInstance = 0;
  for (int i = 0; i < mModelCount; ++i) {
    const NTerrainClutter::SModelInstanceCounts& counts = mRenderInstances.mModelCounts[i];
    const CRenderModel* model;
    if (counts.mCount <= 0 || (model = mModelPointers.get()[i]) == nullptr) {
      continue;
    }
    SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass, mRenderInstances.mBuffer.get(),
                           uint(counts.mCount), firstInstance);
    firstInstance += uint(counts.mCount);
    for (const ushort mesh : model->GetMeshes(0, kMG_Unsorted)) {
      helper.SetupStateForMesh_Unsorted(*model, mesh, true);
      model->SetupMaterialAndRenderMesh(context, model->GetMeshes()[mesh], instance,
                                        renderContext.mFallbackMaterialInstance, renderContext.mFallbackTechnique,
                                        info);
    }
  }
}

CTerrainClutterRenderer::SInstanceBufferData::SInstanceBufferData() : mCount(0), mStride(0) {}
