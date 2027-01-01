#include "Kyoto/Particles/CModelParticleDataManager.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "Kyoto/Materials/CAnimatedUVMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Streams/CDataStreamer.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

namespace NParticleSceneNode {

int sort_model_particles(SSortedParticleListItem* items,
                         const vector_reserved_pooled_pod< SModelParticleRenderData, true, IAllocator::ECategory(15) >& models,
                         const CVector3f& direction, NParticle::ESortMode mode) {
  const int count = models.size();
  switch (mode) {
  case NParticle::kSM_Depth:
    for (int i = 0; i < count; ++i) {
      const CVector3f& position = models[i].mPosition;
      items[i].mDepth = direction.GetX() * position.GetX() + direction.GetY() * position.GetY() +
                        direction.GetZ() * position.GetZ();
      items[i].mIndex = i;
    }
    rstl::sort(items, items + count, SSortedParticleListItem::CDepthPredicate());
    break;
  case NParticle::kSM_Older:
    for (int i = 0; i < count; ++i) {
      items[i].mIndex = i;
      items[i].mStartTime = models[i].mStartTime;
    }
    rstl::sort(items, items + count, SSortedParticleListItem::COlderLifetimePredicate());
    break;
  case NParticle::kSM_Younger:
    for (int i = 0; i < count; ++i) {
      items[i].mIndex = i;
      items[i].mStartTime = models[i].mStartTime;
    }
    rstl::sort(items, items + count, SSortedParticleListItem::CYoungerLifetimePredicate());
    break;
  default:
    break;
  }
  return count;
}

CModelParticleData::CModelParticleData(const CToken& model)
: mRenderable(NEW CModelRenderable(CTransform4f::skIdentity, TCachedToken< CRenderModel >(model)))
, mBuffer(-1) {}

SModelInstancingBuffer::SModelInstancingBuffer(const NRenderInstanced::SInstanceDataDesc& desc)
: mDesc(desc), mSize(0), mStride(0) {}

SModelInstancingInfo::SModelInstancingInfo() : mFirst(0), mCount(0) {}

SModelInstancingGroup::SModelInstancingGroup() {}

SModelInstancingData::SModelInstancingData()
: mMaterialData(skUnknownMaterialId, TMaterialFlags(1 << kMF_MFIN)), mDraws() {}

CModelParticleDataManager::CModelParticleDataManager(CScene& scene, CParticleSceneNode& node,
                                                     const CParticleStaticRenderState& state)
: mNode(node), mSortedCount(0), mRenderMethod(kRM_Single), mReady(false) {
  const CParticleDescription& description = node.GetDescription();
  mIsIndexed = description.GetOpacityErosionAdditionalVariableAddress().mHasId ||
               description.GetAnimatedThresholdingDescriptionPtr() != nullptr ||
               description.GetColorIndexingDescriptionPtr() != nullptr ||
               description.GetOpacityIndexingDescriptionPtr() != nullptr;
  mAllowsBakedLightProbes = false;
  mModels.reserve(ulong(long(state.GetModelAssets().size())));
  for (const CToken& model : state.GetModelAssets()) {
    mModels.emplace_back(model);
  }
  UpdateModelReadiness(node, scene);
}

CModelParticleDataManager::~CModelParticleDataManager() {}

void CModelParticleDataManager::UpdateModelReadiness(const CParticleSceneNode& node, CScene& scene) {
  if (mReady) {
    return;
  }
  bool ready = true;
  for (CModelParticleData& model : mModels) {
    model.mRenderable->UpdateModelReadiness(scene, nullptr);
    ready = model.mRenderable->IsReady() && ready;
  }
  if (!ready) {
    mReady = false;
    return;
  }
  mRenderMethod = PickRenderMethod();
  if (mRenderMethod != kRM_Single) {
    SetupForInstancing();
  }
  SetupMaterialData();
  if (node.GetHasOverrideCustomMaterial()) {
    mAllowsBakedLightProbes = node.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Unknown14);
  } else {
    mAllowsBakedLightProbes = false;
    for (CModelParticleData& model : mModels) {
      const CRenderModel* const renderModel = model.mRenderable->GetRenderModel();
      if (renderModel != nullptr) {
        mAllowsBakedLightProbes = renderModel->ModelAllowsBakedLightingProbes() || mAllowsBakedLightProbes;
      }
    }
  }
  mReady = true;
}

ERenderMethod CModelParticleDataManager::PickRenderMethod() const {
  if (mNode.GetStaticState().HasCustomMaterial()) {
    return kRM_Instanced;
  }
  if (GetCanRenderInstancedByMeshIndirect()) {
    return kRM_Indirect;
  }
  bool instanced = true;
  for (const CModelParticleData& model : mModels) {
    const CModelDataSourceInstance::TTraits traits = model.mRenderable->GetModelDataStorage().GetUsedTraits();
    instanced = !traits.Has(CModelDataSourceInstance::ETrait(0)) && instanced;
  }
  return instanced ? kRM_Instanced : kRM_Single;
}

void CModelParticleDataManager::SetupForInstancing() {
  const CParticleStaticRenderState& state = mNode.GetStaticState();
  if (state.HasCustomMaterial()) {
    SetupInstancingRegistrations_Custom(*state.GetCustomMaterialData());
  } else {
    SetupInstancingRegistrations();
  }
  SetupDefaultInstanceBuffers();
  // Each instance has a transform of its own.
  for (CModelParticleData& model : mModels) {
    model.mRenderable->SetTransform(CTransform4f::skIdentity);
  }
}

void CModelParticleDataManager::SetupMaterialData() {
  const CParticleDescription& description = mNode.GetDescription();
  CMaterialInstanceDataBuilder builder;
  if (description.HasDiffuseTextureTransform()) {
    builder.EmplaceComplexData< CAnimatedUVMaterialData >(kMDI_AUXF, CAnimatedUVMaterialData::kM_General);
  }
  if (description.GetOpacityErosionAdditionalVariableAddress().mHasId && mRenderMethod == kRM_Single) {
    builder.AddFloat(kMDI_MDOE, 0.f);
  }
  if (description.GetAnimatedThresholdingDescriptionPtr() != nullptr) {
    builder.AddColor(kMDI_ODAT, CColor4f(0.f, 0.f, 0.f, 1.f));
  }
  if (description.GetColorIndexingDescriptionPtr() != nullptr && mRenderMethod == kRM_Single) {
    builder.AddColor(kMDI_MDCI, CColor4f(0.f, 1.f, 0.f, 1.f));
  }
  if (description.GetOpacityIndexingDescriptionPtr() != nullptr && mRenderMethod == kRM_Single) {
    builder.AddColor(kMDI_MDOI, CColor4f(0.f, 1.f, 0.f, 1.f));
  }
  mMaterialData = builder.Finalize(skUnknownMaterialId, TMaterialFlags());
}

void CModelParticleDataManager::Simulate(float dt) {
  for (CModelParticleData& model : mModels) {
    if (model.mRenderable.get() != nullptr) {
      model.mRenderable->Simulate(dt);
    }
  }
}

void CModelParticleDataManager::PreRenderDataForFirstVisible(const CScene& scene) {
  for (int i = 0; i < mModels.size(); ++i) {
    mModels[i].mRenderable->PreRenderForFirstVisible(scene);
  }
}

void CModelParticleDataManager::PreRenderDataForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                                                        CSceneRenderBins& bins) {
  mTonemapParams = renderContext.mTonemapParams;
  for (int i = 0; i < mModels.size(); ++i) {
    mModels[i].mRenderable->PreRenderForContext(scene, renderContext, bins);
  }
}

void CModelParticleDataManager::SortParticles(
    const vector_reserved_pooled_pod< SModelParticleRenderData, true, IAllocator::ECategory(15) >& models,
    const CVector3f& direction, NParticle::ESortMode mode) {
  mSortedParticles.resize_uninitialized(ulong(long(models.size())));
  mSortedCount = sort_model_particles(mSortedParticles.data(), models, direction, mode);
}

namespace {
// Writes the instances of one buffer. The names are guesses.
struct SInstanceWriter {
  inline explicit SInstanceWriter(const NRenderInstanced::TSerializationFunctions& functions)
  : mInfo(nullptr), mFunctions(&functions), mCount(0) {}

  NRenderInstanced::CSerializationInfo mInfo;
  const NRenderInstanced::TSerializationFunctions* mFunctions;
  uint mCount;
};

// What the graphics card reads for each mesh.
struct SDrawIndexedIndirect {
  uint mIndexCount;
  uint mInstanceCount;
  uint mFirstIndex;
  int mBaseVertex;
  uint mBaseInstance;
};
CHECK_SIZEOF(SDrawIndexedIndirect, 0x14);
} // namespace

void CModelParticleDataManager::BuildInstanceData(CGraphicsDeviceContext& context) {
  const CParticleDynamicRenderState& state = mNode.GetState();
  int count;
  bool sorted;
  if (mSortedCount > 0 && !mSortedParticles.empty()) {
    count = mSortedCount;
    sorted = true;
  } else {
    count = state.GetModels().size();
    if (count == 0) {
      return;
    }
    sorted = false;
  }
  rstl::growable_reserved_vector< CScopedGraphicsVertexBufferLocker, 4, TAllocator > locks;
  locks.reserve(ulong(long(mInstancing.mBuffers.size())));
  rstl::growable_reserved_vector< SInstanceWriter, 4, TAllocator > writers;
  writers.reserve(ulong(long(mInstancing.mBuffers.size())));
  rstl::growable_reserved_vector< uint, 4, TAllocator > firsts;
  firsts.resize(ulong(long(mInstancing.mBuffers.size())), 0u);
  for (int i = 0; i < mInstancing.mBuffers.size(); ++i) {
    SModelInstancingBuffer& buffer = mInstancing.mBuffers[i];
    CGraphicsUtil::ExpandVertexBufferIfRequired(*buffer.mVertexBuffer, 0, buffer.mSize, buffer.mStride * count);
    locks.emplace_back(context, *buffer.mVertexBuffer, 0, CGraphicsVertexBufferToken::kLT_WriteDiscard);
    if (locks.back().GetData() == nullptr) {
      return;
    }
    writers.emplace_back(mInstancing.mBuffers[i].mDesc.mFunctions);
    writers.back().mInfo.SetBufferAndStride(NRenderInstanced::kIBT_Model, static_cast< uchar* >(locks.back().GetData()),
                                            buffer.mStride);
  }
  const bool alwaysSorted = GetInstancedDataAlwaysSorted();
  for (int pass = 0; pass < 2; ++pass) {
    const bool translucent = pass == 1;
    if (!translucent && alwaysSorted) {
      for (SModelInstancingGroup& group : mInstancing.mGroups) {
        group.mOpaque = SModelInstancingInfo();
      }
      continue;
    }
    for (int i = 0; i < mInstancing.mGroups.size(); ++i) {
      const CModelParticleData& model = ModelData(i);
      SInstanceWriter& writer = writers[model.mBuffer];
      uint& first = firsts[model.mBuffer];
      const auto write = [&](int index) {
        const SModelParticleRenderData& particle = state.GetModels()[index];
        const bool isTranslucent = alwaysSorted || particle.mColor.GetAlpha() < 1.f;
        if (!(particle.mColor.GetAlpha() > 0.f) || isTranslucent != translucent || particle.mModel != i) {
          return;
        }
        writer.mInfo.SetIndex(index);
        for (int j = 0; j < writer.mFunctions->size(); ++j) {
          (*writer.mFunctions)[j](writer.mInfo, model.mContexts[j]);
        }
        writer.mInfo.IncrementBuffersForInstance();
        ++writer.mCount;
      };
      if (sorted) {
        for (int j = 0; j < mSortedCount; ++j) {
          write(mSortedParticles[j].mIndex);
        }
      } else if (mNode.GetDescription().GetSortMode() == NParticle::kSM_ParticleOrder) {
        for (int j = 0; j < state.GetModels().size(); ++j) {
          write(mNode.GetState().mOrder[j]);
        }
      } else {
        for (int j = 0; j < state.GetModels().size(); ++j) {
          write(j);
        }
      }
      SModelInstancingGroup& group = mInstancing.mGroups[i];
      SModelInstancingInfo& info = translucent ? group.mTranslucent : group.mOpaque;
      info.mCount = writer.mCount - first;
      info.mFirst = first;
      first = writer.mCount;
    }
  }
  if (mRenderMethod != kRM_Indirect) {
    return;
  }
  const CRenderModel* const model = mModels[0].mRenderable->GetRenderModel();
  if (model == nullptr) {
    return;
  }
  CScopedGraphicsStorageBufferLocker lock(context, *mInstancing.mIndirectBuffer,
                                          CGraphicsStorageBufferToken::kLT_WriteDiscard);
  if (lock.GetData() == nullptr) {
    return;
  }
  CDataStreamer out(static_cast< uchar* >(lock.GetData()), mInstancing.mIndirectBuffer->GetDataSize());
  uint opaqueCount = 0;
  for (int i = 0; i < mInstancing.mGroups.size(); ++i) {
    if (mInstancing.mGroups[i].mOpaque.mCount != 0) {
      AddIndirectDrawEntry(out, mInstancing.mGroups[i].mOpaque, model->GetMeshes()[i]);
      ++opaqueCount;
    }
  }
  mInstancing.mDraws[kRP_Unsorted].mOffset = 0;
  mInstancing.mDraws[kRP_Unsorted].mCount = opaqueCount;
  uint translucentCount = 0;
  for (int i = 0; i < mInstancing.mGroups.size(); ++i) {
    if (mInstancing.mGroups[i].mTranslucent.mCount != 0) {
      AddIndirectDrawEntry(out, mInstancing.mGroups[i].mTranslucent, model->GetMeshes()[i]);
      ++translucentCount;
    }
  }
  mInstancing.mDraws[kRP_Sorted].mOffset = mInstancing.mDraws[kRP_Sorted].mStride * opaqueCount;
  mInstancing.mDraws[kRP_Sorted].mCount = translucentCount;
}

bool CModelParticleDataManager::GetInstancedDataAlwaysSorted() const {
  if (mNode.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Blends)) {
    return true;
  }
  if (mRenderMethod == kRM_Indirect) {
    const CRenderModel* const model = mModels[0].mRenderable->GetRenderModel();
    if (model != nullptr && NModelFormat::is_mesh_class_sorted(model->GetMeshClass(0))) {
      return true;
    }
  }
  return false;
}

void CModelParticleDataManager::AddIndirectDrawEntry(CDataStreamer& out, const SModelInstancingInfo& info,
                                                     const CRenderMesh& mesh) const {
  SDrawIndexedIndirect draw;
  draw.mIndexCount = mesh.GetIndexCount();
  draw.mInstanceCount = info.mCount;
  draw.mFirstIndex = mesh.GetFirstIndex();
  draw.mBaseVertex = 0;
  draw.mBaseInstance = info.mFirst;
  out.Put(draw);
}

void CModelParticleDataManager::Render(ERenderPass pass, const CParticleDynamicRenderState& state,
                                       CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                       const CMaterialInstance& instance, const CParticleDrawParams& params,
                                       const CAABox& bounds) const {
  CMaterialInstance own;
  own.Append(&instance);
  own.Append(mMaterialData.get());
  switch (mRenderMethod) {
  case kRM_Single:
    RenderNonInstanced(pass, state, context, renderContext, params, own);
    break;
  case kRM_Instanced:
    RenderInstancedByModel(pass, context, renderContext, params, own, bounds);
    break;
  case kRM_Indirect:
    RenderInstancedByMeshDrawIndirect(pass, context, renderContext, params, own, bounds);
    break;
  }
}

static inline CColor4f model_color(const SModelParticleRenderData& particle, const CParticleSceneNode& node,
                                   const CSceneTonemapParams& params) {
  return CColor4f::ScaleRGB(CColor4f(particle.mIntensity, particle.mIntensity, particle.mIntensity, 1.f),
                            resolve_inverse_exposure(node, params));
}

void CModelParticleDataManager::RenderNonInstanced(ERenderPass pass, const CParticleDynamicRenderState& state,
                                                   CGraphicsDeviceContext& context,
                                                   const CSceneRenderContext& renderContext,
                                                   const CParticleDrawParams& params,
                                                   CMaterialInstance& instance) const {
  if (pass == kRP_Unsorted && mNode.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Blends)) {
    return;
  }
  const auto render = pass == kRP_Unsorted ? &RenderModelParticle_UnsortedPass : &RenderModelParticle_SortedPass;
  CModelRenderState modelState;
  modelState.mOverrides |= CModelRenderState::kOM_Color;
  const auto draw = [&](int index) {
    const SModelParticleRenderData& particle = state.GetModels()[index];
    if (!(particle.mColor.GetAlpha() > 0.f) || (pass == kRP_Unsorted && !(particle.mColor.GetAlpha() >= 1.f))) {
      return;
    }
    const CColor4f color = model_color(particle, mNode, mTonemapParams);
    render(mNode, particle, context, renderContext, params, instance, *mModels[particle.mModel].mRenderable,
           modelState, color);
  };
  if (mSortedCount > 0 && !mSortedParticles.empty()) {
    for (int i = 0; i < mSortedCount; ++i) {
      draw(mSortedParticles[i].mIndex);
    }
  } else if (mNode.GetDescription().GetSortMode() == NParticle::kSM_ParticleOrder) {
    for (int i = 0; i < state.GetModels().size(); ++i) {
      draw(mNode.GetState().mOrder[i]);
    }
  } else {
    for (int i = 0; i < state.GetModels().size(); ++i) {
      draw(i);
    }
  }
}

// What a mesh with a custom material is drawn with. The name is a guess.
static void bind_custom_material_state(CGraphicsDeviceContext& context, CModelRenderableDrawHelper& helper,
                                       CModelRenderableDrawContext& drawContext, const CParticleSceneNode& node,
                                       int blendMode, const CModelRenderable& renderable) {
  if (blendMode == -1) {
    blendMode = node.GetMaterialInstanceBlendMode();
  }
  switch (blendMode) {
  case kBM_Opaque:
    CModelRenderUtil::BindOpaqueMeshState(
        context, ECompareFunction(4),
        (drawContext.mState->mOverrides & CModelRenderState::kOM_NoDepthWrite) != 0 ? kDWE_Disabled : kDWE_Enabled);
    break;
  case kBM_Add:
    CModelRenderUtil::BindAdditiveMeshState(context, ECompareFunction(4));
    helper.SetupDepthFXForSortedMeshClass(NModelFormat::kMC_Additive, renderable.GetBounds(), drawContext.mInstance);
    break;
  case kBM_Additive:
    CModelRenderUtil::BindAdditiveAlphaMeshState(context, ECompareFunction(4));
    helper.SetupDepthFXForSortedMeshClass(NModelFormat::kMC_Additive, renderable.GetBounds(), drawContext.mInstance);
    break;
  case kBM_Mode7: {
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDM_Test));
    state.SetBlendMode(SBlendModeState(kBM_Mode7));
    context.BindState(state);
    break;
  }
  case kBM_Mode13: {
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDM_Test));
    state.SetBlendMode(SBlendModeState(kBM_Mode13));
    context.BindState(state);
    break;
  }
  default:
    CModelRenderUtil::BindTransparentMeshState(context, ECompareFunction(4));
    helper.SetupDepthFXForSortedMeshClass(NModelFormat::kMC_Transparent, renderable.GetBounds(),
                                          drawContext.mInstance);
    break;
  }
}

// Unless the materials decide it.
static inline void bind_blend_mode(CGraphicsDeviceContext& context, CModelRenderableDrawContext& drawContext,
                                   const CParticleDrawParams& params, EDepthWriteEnabled depthWrite) {
  if (params.mBlendMode != -1) {
    drawContext.mKeepGfxState = true;
    CGraphicsState state;
    state.SetDepthMode(SDepthModeState(kDTE_Enabled, ECompareFunction(4), depthWrite));
    state.SetBlendMode(SBlendModeState(params.mBlendMode));
    context.BindState(state);
  }
}

void CModelParticleDataManager::RenderInstancedByModel(ERenderPass pass, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       const CParticleDrawParams& params, CMaterialInstance& instance,
                                                       const CAABox& bounds) const {
  SetupBaseInstancedMaterialLinks(instance);
  if (pass == kRP_Unsorted) {
    for (int i = 0; i < mInstancing.mGroups.size(); ++i) {
      const SModelInstancingInfo& info = mInstancing.mGroups[i].mOpaque;
      if (info.mCount == 0) {
        continue;
      }
      const CGraphicsVertexBufferToken* const instances =
          mInstancing.mBuffers[ModelData(i).mBuffer].mVertexBuffer.get();
      CModelRenderState state;
      CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                              &state, &bounds, instances, info.mCount, info.mFirst);
      drawContext.mNoDepthFx = mNode.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Fogged);
      const CModelRenderable& renderable = *mModels[i].mRenderable;
      const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(renderable.GetTransform())));
      const CScopedCullMode cullMode(context, PickCullMode());
      if (mNode.GetStaticState().HasCustomMaterial()) {
        const NMaterialFormat::CMaterialResourceToken* const material = mNode.GetMaterialResourceToken();
        if (material != nullptr) {
          drawContext.mTechnique = EMaterialTechnique(renderContext.x9a8_);
          drawContext.mFallbackTechnique = kMT_ParticleTechniqueModel;
          context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
          CModelRenderableDrawHelper helper(context, drawContext);
          bind_custom_material_state(context, helper, drawContext, mNode, params.mBlendMode, renderable);
          renderable.RenderGroupWithMaterialResourceNoState(context, drawContext, *material, kMG_Unsorted, 0);
        }
      } else {
        bind_blend_mode(context, drawContext, params,
                        (drawContext.mState->mOverrides & CModelRenderState::kOM_NoDepthWrite) != 0 ? kDWE_Disabled
                                                                                                   : kDWE_Enabled);
        renderable.RenderUnsorted(context, drawContext, 0);
      }
    }
  } else if (pass == kRP_Sorted) {
    for (int i = 0; i < mInstancing.mGroups.size(); ++i) {
      const CModelRenderable& renderable = *mModels[i].mRenderable;
      const SModelInstancingGroup& group = mInstancing.mGroups[i];
      const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(renderable.GetTransform())));
      const ECullMode cull = PickCullMode();
      const CGraphicsVertexBufferToken* const instances =
          mInstancing.mBuffers[ModelData(i).mBuffer].mVertexBuffer.get();
      const auto draw = [&](CModelRenderState& state, const SModelInstancingInfo& info, EMeshGroup meshes,
                            EDepthWriteEnabled depthWrite) {
        CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &state, &bounds, instances, info.mCount, info.mFirst);
        drawContext.mNoDepthFx = mNode.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Fogged);
        if (mNode.GetStaticState().HasCustomMaterial()) {
          const NMaterialFormat::CMaterialResourceToken* const material = mNode.GetMaterialResourceToken();
          if (material != nullptr) {
            drawContext.mTechnique = EMaterialTechnique(renderContext.x9a8_);
            drawContext.mFallbackTechnique = kMT_ParticleTechniqueModel;
            context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
            CModelRenderableDrawHelper helper(context, drawContext);
            bind_custom_material_state(context, helper, drawContext, mNode, params.mBlendMode, renderable);
            // The far sides first.
            if (cull == kCM_None || cull == kCM_Front) {
              const CScopedCullMode cullMode(context, kCM_Front);
              renderable.RenderGroupWithMaterialResourceNoState(context, drawContext, *material, meshes, 0);
            }
            if (cull == kCM_None || cull == kCM_Back) {
              const CScopedCullMode cullMode(context, kCM_Back);
              renderable.RenderGroupWithMaterialResourceNoState(context, drawContext, *material, meshes, 0);
            }
          }
        } else {
          bind_blend_mode(context, drawContext, params, depthWrite);
          const CScopedCullMode cullMode(context, cull);
          renderable.RenderSorted(context, drawContext, 0);
        }
      };
      if (group.mOpaque.mCount != 0) {
        CModelRenderState state;
        draw(state, group.mOpaque, kMG_Sorted, kDWE_Enabled);
      }
      if (group.mTranslucent.mCount != 0) {
        CModelRenderState state;
        state.mOverrides |= CModelRenderState::kOM_ForceSorted;
        draw(state, group.mTranslucent, kMG_All, kDWE_Disabled);
      }
    }
  }
}

void CModelParticleDataManager::RenderInstancedByMeshDrawIndirect(ERenderPass pass, CGraphicsDeviceContext& context,
                                                                  const CSceneRenderContext& renderContext,
                                                                  const CParticleDrawParams& params,
                                                                  CMaterialInstance& instance,
                                                                  const CAABox& bounds) const {
  const CModelRenderableIndirectDrawContext& draws = mInstancing.mDraws[pass];
  if (draws.mCount == 0) {
    return;
  }
  context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
  SetupBaseInstancedMaterialLinks(instance);
  CModelRenderState state;
  EDepthWriteEnabled depthWrite = kDWE_Enabled;
  if (pass == kRP_Sorted) {
    state.mOverrides |= CModelRenderState::kOM_ForceSorted;
    depthWrite = kDWE_Disabled;
  }
  const CScopedCullMode cullMode(context, kCM_Back);
  CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance, &state,
                                          &bounds, mInstancing.mBuffers[0].mVertexBuffer.get(), 1, 0);
  drawContext.mNoDepthFx = mNode.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Fogged);
  bind_blend_mode(context, drawContext, params, depthWrite);
  mModels[0].mRenderable->RenderMeshInstancedIndirect(context, drawContext, draws, bounds, 0);
}

// What both passes put into the material for the next particle.
static inline void update_material(CModelParticleDataManager& models, const CParticleDescription& description,
                                   const SModelParticleRenderData& particle) {
  if (particle.mDiffuseTransform.mValid) {
    models.UpdateUvOverrideData(particle);
  }
  if (description.GetOpacityErosionAdditionalVariableAddress().mHasId) {
    models.UpdateOpacityErosionData(particle);
  } else if (description.GetAnimatedThresholdingDescriptionPtr() != nullptr) {
    models.UpdateOpacityThresholdingData(particle);
  }
  if (description.GetColorIndexingDescriptionPtr() != nullptr) {
    models.UpdateColorIndexingData(particle);
  }
  if (description.GetOpacityIndexingDescriptionPtr() != nullptr) {
    models.UpdateOpacityIndexingData(particle);
  }
}

void CModelParticleDataManager::RenderModelParticle_UnsortedPass(
    const CParticleSceneNode& node, const SModelParticleRenderData& particle, CGraphicsDeviceContext& context,
    const CSceneRenderContext& renderContext, const CParticleDrawParams& params, const CMaterialInstance& instance,
    CModelRenderable& renderable, CModelRenderState& state, const CColor4f& color) {
  CModelParticleDataManager& models = *node.GetModels();
  RenderModelParticle_CommonPass(particle, renderable, state, color);
  update_material(models, node.GetDescription(), particle);
  CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance, &state,
                                          &node.GetBounds(), nullptr, 1, 0);
  drawContext.mNoDepthFx = node.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Fogged);
  bind_blend_mode(context, drawContext, params, kDWE_Enabled);
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(renderable.GetTransform())));
  const CScopedCullMode cullMode(context, models.PickCullMode());
  renderable.RenderUnsorted(context, drawContext, 0);
}

void CModelParticleDataManager::RenderModelParticle_CommonPass(const SModelParticleRenderData& particle,
                                                               CModelRenderable& renderable, CModelRenderState& state,
                                                               const CColor4f& color) {
  renderable.SetTransform(particle.mTransform);
  NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand phase;
  phase.mValue = particle.mModelLifetime;
  renderable.ProcessModelDataStorageCommand(phase);
  state.mColor = CColor4f::Modulate(CColor4f(particle.mColor.GetRed(), particle.mColor.GetGreen(),
                                             particle.mColor.GetBlue(), particle.mColor.GetAlpha()),
                                    color);
}

void CModelParticleDataManager::RenderModelParticle_SortedPass(
    const CParticleSceneNode& node, const SModelParticleRenderData& particle, CGraphicsDeviceContext& context,
    const CSceneRenderContext& renderContext, const CParticleDrawParams& params, const CMaterialInstance& instance,
    CModelRenderable& renderable, CModelRenderState& state, const CColor4f& color) {
  CModelParticleDataManager& models = *node.GetModels();
  RenderModelParticle_CommonPass(particle, renderable, state, color);
  update_material(models, node.GetDescription(), particle);
  state.mOverrides |= CModelRenderState::kOM_ForceSorted;
  CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance, &state,
                                          &node.GetBounds(), nullptr, 1, 0);
  drawContext.mNoDepthFx = node.GetStaticState().GetFlags().Has(CParticleStaticRenderState::kF_Fogged);
  bind_blend_mode(context, drawContext, params, kDWE_Disabled);
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(renderable.GetTransform())));
  const CScopedCullMode cullMode(context, models.PickCullMode());
  renderable.RenderSorted(context, drawContext, 0);
}

void CModelParticleDataManager::UpdateUvOverrideData(const SModelParticleRenderData& particle) {
  CAnimatedUVMaterialData* const data = AnimatedUVMaterialData();
  if (data != nullptr) {
    CTransform4f xf;
    particle.mDiffuseTransform.GetTransform(xf);
    data->Transform(0).CopyFromTransform4f(xf);
  }
}

void CModelParticleDataManager::UpdateOpacityErosionData(const SModelParticleRenderData& particle) {
  float* const erosion = OpacityErosionMaterialData();
  if (erosion != nullptr) {
    *erosion = particle.mFadeIn;
  }
}

void CModelParticleDataManager::UpdateOpacityThresholdingData(const SModelParticleRenderData& particle) {
  CColor4f* const thresholds = OpacityThresholdingMaterialData();
  if (thresholds != nullptr) {
    thresholds->SetRed(particle.mFadeIn);
    thresholds->SetGreen(particle.mFadeOut);
  }
}

// Where in the gradient it is.
static inline void set_gradient(CColor4f& gradient, const SUVTransform& transform, float row) {
  const SUVTransform& used = transform.mValid ? transform : SUVTransform::skDefaultInstance;
  gradient.SetRed(used.mOffsetX);
  gradient.SetGreen(used.mScaleX);
  gradient.SetBlue(row);
}

void CModelParticleDataManager::UpdateColorIndexingData(const SModelParticleRenderData& particle) {
  CColor4f* const gradient = ColorIndexingMaterialData();
  if (gradient != nullptr) {
    set_gradient(*gradient, particle.mColorTransform, particle.mColorRow);
  }
}

void CModelParticleDataManager::UpdateOpacityIndexingData(const SModelParticleRenderData& particle) {
  CColor4f* const gradient = OpacityIndexingMaterialData();
  if (gradient != nullptr) {
    set_gradient(*gradient, particle.mOpacityTransform, particle.mOpacityRow);
  }
}

ECullMode CModelParticleDataManager::PickCullMode() const {
  const NMaterialInstance::CMaterialInstanceResource* const material = mNode.GetMaterialInstanceResourceToken();
  if (material != nullptr) {
    return material->HasCullMode() ? material->GetCullMode() : kCM_Back;
  }
  return kCM_Back;
}

CAnimatedUVMaterialData* CModelParticleDataManager::AnimatedUVMaterialData() {
  return static_cast< CAnimatedUVMaterialData* >(mMaterialData->ComplexData(kMDI_AUXF));
}

float* CModelParticleDataManager::OpacityErosionMaterialData() { return mMaterialData->Scalar(kMDI_MDOE); }

CColor4f* CModelParticleDataManager::OpacityThresholdingMaterialData() { return mMaterialData->Color(kMDI_ODAT); }

CColor4f* CModelParticleDataManager::ColorIndexingMaterialData() { return mMaterialData->Color(kMDI_MDCI); }

CColor4f* CModelParticleDataManager::OpacityIndexingMaterialData() { return mMaterialData->Color(kMDI_MDOI); }

void CModelParticleDataManager::UpdateOpacityThresholdingUniformData(const CParticleDynamicRenderState& state) {
  CColor4f* const thresholds = OpacityThresholdingMaterialData();
  if (thresholds != nullptr) {
    thresholds->SetBlue(state.mSoftness);
  }
}

CMaterialInstance& CModelParticleDataManager::SetupBaseInstancedMaterialLinks(CMaterialInstance& instance) const {
  instance.Append(&mInstancing.mMaterialData);
  return instance;
}

// The functions that write one particle's part of an instance buffer.
static void write_base(NRenderInstanced::CSerializationInfo& info, const void* models) {
  static_cast< const CModelParticleDataManager* >(models)->WriteBaseInstancingComponents(info);
}

static void write_particle(NRenderInstanced::CSerializationInfo& info, const void* models) {
  static_cast< const CModelParticleDataManager* >(models)->WriteParticleModelInstancingComponents(info);
}

static void write_model_data(NRenderInstanced::CSerializationInfo& info, const void* models) {
  static_cast< const CModelParticleDataManager* >(models)->WriteModelDataInstancingComponents(info);
}

static void write_base_custom(NRenderInstanced::CSerializationInfo& info, const void* models) {
  static_cast< const CModelParticleDataManager* >(models)->WriteBaseInstancingComponents_Custom(info);
}

static void write_custom_material(NRenderInstanced::CSerializationInfo& info, const void* models) {
  static_cast< const CModelParticleDataManager* >(models)->WriteCustomMaterialInstancingComponents(info);
}

void CModelParticleDataManager::SetupInstancingRegistrations_Custom(const SParticleStaticCustomMaterialData& slots) {
  using namespace NRenderInstanced;
  for (CModelParticleData& model : mModels) {
    CInstancingRegistration registration;
    registration.AddComponentRegistration(kIBT_Model,
                                          {SInstancingComponent(kVC_19, skMask_XYZW, kCF_Float),
                                           SInstancingComponent(kVC_20, skMask_XYZW, kCF_Float),
                                           SInstancingComponent(kVC_21, skMask_XYZW, kCF_Float),
                                           SInstancingComponent(kVC_22, skMask_XYZW, kCF_Float)},
                                          &model.mBaseSlot);
    registration.AddSerializationFunction(&write_base_custom, this);
    if (slots.mInstancingSlotCount != 0) {
      rstl::reserved_vector< SInstancingComponent, 8 > components;
      for (uint i = 0; i < uint(slots.mInstancingSlotCount); ++i) {
        components.push_back(SInstancingComponent(EVertexComponent(kVC_25 + i), skMask_XYZW, kCF_Float));
      }
      registration.AddComponentRegistration(
          kIBT_Model,
          rstl::memory_array< const SInstancingComponent >(components.data(), ulong(long(components.size()))),
          &model.mCustomSlot);
    }
    if (slots.mTextureTransformSlotCount != 0) {
      rstl::reserved_vector< SInstancingComponent, 8 > components;
      for (uint i = 0; i < uint(slots.mTextureTransformSlotCount); ++i) {
        components.push_back(SInstancingComponent(EVertexComponent(kVC_16 + i), skMask_XYZW, kCF_Float));
      }
      registration.AddComponentRegistration(
          kIBT_Model,
          rstl::memory_array< const SInstancingComponent >(components.data(), ulong(long(components.size()))),
          &model.mTransformSlot);
    }
    if (slots.mInstancingSlotCount != 0 || slots.mTextureTransformSlotCount != 0) {
      registration.AddSerializationFunction(&write_custom_material, this);
    }
    SInstanceDataDesc desc;
    registration.FinalizeComponents(desc);
    model.mContexts = registration.GetContexts();
    model.mBuffer = RegisterForInstanceBuffer(desc);
  }
}

void CModelParticleDataManager::SetupInstancingRegistrations() {
  using namespace NRenderInstanced;
  for (CModelParticleData& model : mModels) {
    CInstancingRegistration registration;
    add_basic_instancing_components(registration, &model.mBaseSlot);
    registration.AddSerializationFunction(&write_base, this);
    if (mIsIndexed) {
      registration.AddComponentRegistration(kIBT_Model,
                                            {SInstancingComponent(kVC_20, skMask_XY, kCF_Float),
                                             SInstancingComponent(kVC_21, skMask_XYZ, kCF_Float),
                                             SInstancingComponent(kVC_22, skMask_XYZ, kCF_Float)},
                                            &model.mParticleSlot);
      registration.AddSerializationFunction(&write_particle, this);
    }
    CInstancingRegistration modelData;
    model.mRenderable->ModelDataStorage().RegisterInstancingData(modelData);
    if (!modelData.GetFunctions().empty()) {
      model.mModelFunctions = modelData.GetFunctions();
      model.mModelContexts = modelData.GetContexts();
      registration.MergeRegistrations(modelData);
      registration.AddSerializationFunction(&write_model_data, this);
    }
    SInstanceDataDesc desc;
    registration.FinalizeComponents(desc);
    model.mContexts = registration.GetContexts();
    model.mBuffer = RegisterForInstanceBuffer(desc);
  }
}

void CModelParticleDataManager::SetupDefaultInstanceBuffers() {
  for (SModelInstancingBuffer& buffer : mInstancing.mBuffers) {
    const uint stride = buffer.mDesc.mBuffers[0].mStride;
    const uint size = stride * short(mNode.GetState().mMaxParticles);
    buffer.mSize = size;
    buffer.mStride = stride;
    buffer.mVertexBuffer = NRenderInstanced::build_instance_buffer(buffer.mDesc, size);
  }
  if (mRenderMethod == kRM_Instanced) {
    mInstancing.mGroups.resize(ulong(long(mModels.size())), SModelInstancingGroup());
  } else if (mRenderMethod == kRM_Indirect) {
    const CRenderModel* const model = mModels[0].mRenderable->GetRenderModel();
    if (model == nullptr) {
      return;
    }
    const uint count = uint(model->GetMeshes().size());
    mInstancing.mGroups.resize(ulong(count), SModelInstancingGroup());
    const uint stride = sizeof(SDrawIndexedIndirect);
    rstl::ncrc_ptr< CGraphicsStorageBufferToken > buffer =
        CGraphicsUtil::BuildShaderStorageBuffer(SBuildStorageBufferParams(count * 2, stride, CStorageBufferFlags(6)));
    mInstancing.mIndirectBuffer = rstl::move(buffer);
    mInstancing.mDraws[kRP_Unsorted].mBuffer = mInstancing.mIndirectBuffer.get();
    mInstancing.mDraws[kRP_Unsorted].mStride = stride;
    mInstancing.mDraws[kRP_Sorted].mBuffer = mInstancing.mIndirectBuffer.get();
    mInstancing.mDraws[kRP_Sorted].mStride = stride;
  }
}

int CModelParticleDataManager::RegisterForInstanceBuffer(const NRenderInstanced::SInstanceDataDesc& desc) {
  for (int i = 0; i < mInstancing.mBuffers.size(); ++i) {
    if (desc.mComponentMask.GetBits() == mInstancing.mBuffers[i].mDesc.mComponentMask.GetBits()) {
      return i;
    }
  }
  rstl::reserve_more(mInstancing.mBuffers, 1);
  mInstancing.mBuffers.emplace_back(desc);
  return mInstancing.mBuffers.size() - 1;
}

namespace {
// The first part of each particle, as the shaders read it.
struct SBaseInstancingComponents {
  uchar x0_;
  uchar x1_; // 1
  uchar x2_[2];
  CColor4f mColor;
  CTransform4f mTransform;
};
CHECK_SIZEOF(SBaseInstancingComponents, 0x44);

struct SBaseInstancingComponents_Custom {
  CColor4f mColor;
  CTransform4f mTransform;
};
CHECK_SIZEOF(SBaseInstancingComponents_Custom, 0x40);

struct SParticleInstancingComponents {
  float mFadeIn;
  float mFadeOut;
  float mColorOffset; // where in the gradient it is
  float mColorScale;
  float mColorRow;
  float mOpacityOffset;
  float mOpacityScale;
  float mOpacityRow;
};
} // namespace

static inline CColor4f modulate(const CColor4f16& color, const CColor4f& other) {
  return CColor4f(color.GetRed() * other.GetRed(), color.GetGreen() * other.GetGreen(),
                  color.GetBlue() * other.GetBlue(), color.GetAlpha() * other.GetAlpha());
}

void CModelParticleDataManager::WriteBaseInstancingComponents(NRenderInstanced::CSerializationInfo& info) const {
  const SModelParticleRenderData& particle = mNode.GetState().GetModels()[int(info.GetIndex())];
  SBaseInstancingComponents* const out = reinterpret_cast< SBaseInstancingComponents* >(
      info.BufferDataBytes(ModelData(particle.mModel).mBaseSlot));
  out->x1_ = 1;
  out->mTransform = particle.mTransform;
  const CColor4f color = model_color(particle, mNode, mTonemapParams);
  out->mColor = modulate(particle.mColor, color);
}

void CModelParticleDataManager::WriteBaseInstancingComponents_Custom(NRenderInstanced::CSerializationInfo& info) const {
  const SModelParticleRenderData& particle = mNode.GetState().GetModels()[int(info.GetIndex())];
  SBaseInstancingComponents_Custom* const out = reinterpret_cast< SBaseInstancingComponents_Custom* >(
      info.BufferDataBytes(ModelData(particle.mModel).mBaseSlot));
  const CColor4f color = model_color(particle, mNode, mTonemapParams);
  out->mColor = modulate(particle.mColor, color);
  out->mTransform = particle.mTransform;
}

void CModelParticleDataManager::WriteCustomMaterialInstancingComponents(
    NRenderInstanced::CSerializationInfo& info) const {
  const CParticleDynamicRenderState& state = mNode.GetState();
  const SParticleStaticCustomMaterialData& slots = *mNode.GetStaticState().GetCustomMaterialData();
  const SParticleDynamicCustomMaterialData& data = *state.mCustomMaterial;
  const int index = int(info.GetIndex());
  const CModelParticleData& model = ModelData(state.GetModels()[index].mModel);
  if (slots.mInstancingSlotCount != 0) {
    const uint size = uint(slots.mInstancingSlotCount) * uint(sizeof(CVector4f));
    CBasics::FastMemCopy(info.BufferDataBytes(model.mCustomSlot),
                         reinterpret_cast< const uchar* >(data.mParticleVars.data()) + size * index, size);
  }
  if (slots.mTextureTransformSlotCount != 0) {
    const uint size = uint(slots.mTextureTransformSlotCount) * uint(sizeof(CVector4f));
    CBasics::FastMemCopy(info.BufferDataBytes(model.mTransformSlot),
                         reinterpret_cast< const uchar* >(data.mTransforms.data()) + size * index, size);
  }
}

void CModelParticleDataManager::WriteParticleModelInstancingComponents(
    NRenderInstanced::CSerializationInfo& info) const {
  const SModelParticleRenderData& particle = mNode.GetState().GetModels()[int(info.GetIndex())];
  SParticleInstancingComponents* const out = reinterpret_cast< SParticleInstancingComponents* >(
      info.BufferDataBytes(ModelData(particle.mModel).mParticleSlot));
  out->mFadeIn = particle.mFadeIn;
  out->mFadeOut = particle.mFadeOut;
  const SUVTransform& color =
      particle.mColorTransform.mValid ? particle.mColorTransform : SUVTransform::skDefaultInstance;
  out->mColorOffset = color.mOffsetX;
  out->mColorScale = color.mScaleX;
  out->mColorRow = particle.mColorRow;
  const SUVTransform& opacity =
      particle.mOpacityTransform.mValid ? particle.mOpacityTransform : SUVTransform::skDefaultInstance;
  out->mOpacityOffset = opacity.mOffsetX;
  out->mOpacityScale = opacity.mScaleX;
  out->mOpacityRow = particle.mOpacityRow;
}

void CModelParticleDataManager::WriteModelDataInstancingComponents(NRenderInstanced::CSerializationInfo& info) const {
  const SModelParticleRenderData& particle = mNode.GetState().GetModels()[int(info.GetIndex())];
  const CModelParticleData& model = ModelData(particle.mModel);
  NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand phase;
  phase.mValue = particle.mModelLifetime;
  model.mRenderable->ProcessModelDataStorageCommand(phase);
  for (int i = 0; i < model.mModelFunctions.size(); ++i) {
    model.mModelFunctions[i](info, model.mModelContexts[i]);
  }
}

// When the only thing the particles decide about their model is which of its meshes they are.
bool CModelParticleDataManager::GetCanRenderInstancedByMeshIndirect() const {
  const CGenDescription::SParticle& particle = mNode.GetParticleGenDesc()->mParticle;
  if (particle.mPrimitiveType != NParticle::kPrT_Model || particle.mModel.mModel.get() == nullptr ||
      particle.mModel.mModel->GetType() != NEvaluator::kET_ModelMeshElementSelection || mModels.size() != 1) {
    return false;
  }
  const CModelDataSourceStorage& storage = mModels[0].mRenderable->GetModelDataStorage();
  if (storage.GetUsedTraits().Has(CModelDataSourceInstance::ETrait(0)) ||
      storage.HasAnyExcluding({CFourCC('A', 'N', 'U', 'V')})) {
    return false;
  }
  const CRenderModel* const model = mModels[0].mRenderable->GetRenderModel();
  return model != nullptr && model->GetVertexBuffers().size() == 1 && model->GetIndexBuffers().size() == 1 &&
         !model->GetMaterialCache().GetMaterials().empty();
}

} // namespace NParticleSceneNode
