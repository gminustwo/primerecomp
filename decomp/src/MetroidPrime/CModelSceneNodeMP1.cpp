#include "MetroidPrime/CModelSceneNodeMP1.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NParticleGfxMem.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/NMaterialHeightfield.hpp"
#include "Kyoto/Materials/NMaterialSimpleDepth.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CModelRenderCommandsMP1.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"
#include "MetroidPrime/Materials/NMaterialThermalHeatMask.hpp"
#include "MetroidPrime/NCustomRenderMPT.hpp"
#include "MetroidPrime/NRenderSilhouette.hpp"
#include "MetroidPrime/NRenderThermalVisor.hpp"
#include "MetroidPrime/NRenderXRayVisor.hpp"
#include "MetroidPrime/SModelGroundConformingParams.hpp"
#include "rstl/reserved_vector.hpp"

namespace {
typedef TSceneNodeMsg1< NSceneNode::kM_9, SModelGroundConformingParams, 0x4743464d > TSetGroundConformingParamsMsg;
typedef TMaterialInstanceData_TypedSingle< CMaterialColorData > TColorData;

// A copy of the model in the thermal visor.
struct SThermalInstance {
  CTransform4f mTransform;
  CColor4f mColor;
  float mProbe;
};
CHECK_SIZEOF(SThermalInstance, 0x44);

// The copies with the same level of detail.
struct SThermalInstanceRange {
  uint mLod;
  uint mFirst;
  uint mCount;
};
} // namespace

CModelSceneNodeMP1::SHeightfieldMtrlData::SHeightfieldMtrlData(EMaterialDataId id)
: mData(skUnknownMaterialId, TMaterialFlags(), id) {}

CModelSceneNodeMP1::CModelSceneNodeMP1(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                                       const rstl::ncrc_ptr< CModelSceneNodeData >& data)
: CModelSceneNode(scene, id, createData, data)
, mThermalMaskChecked(false)
, mHasThermalMask(false)
, mAllowCustomInstancing(true)
, mLod(0) {}

CModelSceneNodeMP1::~CModelSceneNodeMP1() {}

CSceneNodeMsg CModelSceneNodeMP1::BuildSetGroundConformingParams(const SModelGroundConformingParams& params) {
  return TSetGroundConformingParamsMsg::Build(params);
}

void CModelSceneNodeMP1::HandleMsg(CScene& scene, const CSceneNodeMsg& msg) {
  if (msg.GetMsg() == NSceneNode::kM_9) {
    InitHeightfieldData(TSetGroundConformingParamsMsg::Get(msg));
    UpdateAllowCustomInstancing();
  } else {
    CModelSceneNode::HandleMsg(scene, msg);
  }
}

void CModelSceneNodeMP1::InitHeightfieldData(const SModelGroundConformingParams& params) {
  if (mHeightfieldData.get() == nullptr) {
    mHeightfieldData.reset(NEW SHeightfieldMtrlData(NMaterialHeightfield::get_uniform_data_id()));
  }
  const CTransform4f& xf = params.mTransform;
  SHeightfieldDataPOD& data = mHeightfieldData->mData.Data().HeightfieldData();
  data.mTransform = xf.GetInverse();
  data.mDimensions = params.mDimensions;
  data.mUp = CVector4f(xf.Get(0, 1), xf.Get(1, 1), xf.Get(2, 1), 1.f);
  mHeightfieldData->mTexture.clear();
  mHeightfieldData->mTexture.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialHeightfield::get_heightmap_id(),
                                     params.mTexture);
}

void CModelSceneNodeMP1::UpdateAllowCustomInstancing() { mAllowCustomInstancing = mHeightfieldData.get() == nullptr; }

void CModelSceneNodeMP1::PreRenderForScene(CScene& scene) {
  CModelSceneNode::PreRenderForScene(scene);
  if (!mThermalMaskChecked) {
    if (const CRenderModel* model = GetRenderModel()) {
      mThermalMaskChecked = true;
      mHasThermalMask = NMaterialThermalHeatMask::has_thermal_mask_mtrl(model->GetMaterialCache());
    }
  }
}

void CModelSceneNodeMP1::PreRenderForContextCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                             const CSceneRenderContext& renderContext,
                                                             IRenderSceneNodeCustomData* data,
                                                             CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextCustomConcurrent(scene, context, renderContext, data, bins);
  if (data == nullptr || !NRenderDebugDefaults::skAllowCustomInstance ||
      data->GetId() != NCustomRender::kMC_Normal) {
    return;
  }
  NCustomRender::CNormalModelRenderCommandMP1& command =
      static_cast< NCustomRender::CNormalModelRenderCommandMP1& >(*data);
  if (!NCustomRender::should_instance_with_flags(command.mFlags) || !mAllowCustomInstancing ||
      mState.IsForcedSorted()) {
    return;
  }
  if (GetRenderModel()->GetMeshes(mLod, kMG_Unsorted).size() != 0 &&
      AddUnsortedToInstancingBin(renderContext, mLod, bins)) {
    command.mInstancing = true;
  }
}

void CModelSceneNodeMP1::PreRenderForContextCustom(CScene& scene, CGraphicsDeviceContext& context,
                                                   CSceneRenderContext& renderContext,
                                                   IRenderSceneNodeCustomData* data, CSceneRenderBins& bins) {}

void CModelSceneNodeMP1::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       CSceneRenderBins& bins) {
  RenderablePreRenderForContext(scene, renderContext, bins);
  PickLodLevel(renderContext);
  RequestLightProbeIfApplicable(renderContext, bins);
}

void CModelSceneNodeMP1::PickLodLevel(const CSceneRenderContext& renderContext) {
  mLod = 0;
  if (!mBestLodOnly) {
    const CRenderModel* model = GetRenderModel();
    if (model != nullptr && model->GetLods().size() != 0) {
      const float scale = NRenderUtil::GetMaxAxisScale(GetTransform());
      const float inverseScale = FastReciprocalF(__builtin_fmaxf(scale * scale, 1.1920929e-07f));
      mLod = model->PickLodLevel(renderContext.mLodParams, GetBounds().GetCenterPoint(),
                                 GetBounds().GetBoundingRadiusSquared(), inverseScale);
    }
  }
}

void CModelSceneNodeMP1::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                        const CSceneRenderContext& renderContext,
                                                        const IRenderSceneNodeCustomData* data) const {
  CModelSceneNode::RenderUnsortedCustomConcurrent(scene, context, renderContext, data);
  if (data == nullptr || data->IsInstancing()) {
    return;
  }
  switch (data->GetId()) {
  case NCustomRender::kMC_Camera:
    RenderCmdCamera(context, static_cast< const NCustomRender::CCameraCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Normal:
    RenderUnsortedNormal(context, renderContext,
                         static_cast< const NCustomRender::CNormalModelRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_NormalProj:
    RenderUnsortedNormalWithProj(context, renderContext,
                                 static_cast< const NCustomRender::CNormalModelRenderProjCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Thermal: {
    const NCustomRender::CThermalModelRenderCommandMP1& command =
        static_cast< const NCustomRender::CThermalModelRenderCommandMP1& >(*data);
    if (NRenderDebugDefaults::skAllowThermalVisor) {
      RenderThermal(scene, context, renderContext, command, kMT_Unsorted);
    } else {
      RenderUnsortedNormal(context, renderContext,
                           NCustomRender::CNormalModelRenderCommandMP1(command.GetNode(), command.mFlags, false));
    }
    break;
  }
  case NCustomRender::kMC_ThermalInstances:
    RenderThermalInstances(scene, context, renderContext,
                           static_cast< const NCustomRender::CThermalInstancesModelRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Ashy: {
    const NCustomRender::CAshyModelRenderCommandMP1& command =
        static_cast< const NCustomRender::CAshyModelRenderCommandMP1& >(*data);
    RenderUnsortedNormal(context, renderContext,
                         NCustomRender::CNormalModelRenderCommandMP1(command.GetNode(), CModelFlagsMPT::Normal(), false));
    break;
  }
  case NCustomRender::kMC_Solid: {
    const NCustomRender::CSolidModelRenderCommandMP1& command =
        static_cast< const NCustomRender::CSolidModelRenderCommandMP1& >(*data);
    RenderUnsortedNormal(context, renderContext,
                         NCustomRender::CNormalModelRenderCommandMP1(command.GetNode(), command.mFlags, false));
    break;
  }
  case NCustomRender::kMC_ZFirstAlphaAdditive:
    RenderZFirstAlphaAdditive(context, renderContext,
                              static_cast< const NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Silhouette:
    RenderSilhouette(scene, context, renderContext,
                     static_cast< const NCustomRender::CSilhouetteRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kCC_RenderMaterialOverride:
    RenderMaterialOverride(context, renderContext,
                           static_cast< const NCustomRender::CRenderMaterialOverrideCommand& >(*data), kMT_Unsorted);
    break;
  case NCustomRender::kCC_ShadowMap:
    RenderShadowMap(context, renderContext, static_cast< const NCustomRender::CShadowMapCommand& >(*data),
                    kMT_Unsorted);
    break;
  default:
    break;
  }
}

void CModelSceneNodeMP1::RenderCmdCamera(CGraphicsDeviceContext& context,
                                         const NCustomRender::CCameraCommandMP1& command) const {
  context.TransformCache().BindProjection(command.mViewProjection);
  context.TransformCache().BindRetroViewToWorld(
      CTransform4f::LookAt(command.mPosition, command.mForward, CVector3f::skUpVector, 1.9073486e-06f));
}

inline void CModelSceneNodeMP1::AppendHeightfieldData(CMaterialInstance& instance) const {
  if (mHeightfieldData.get() != nullptr) {
    instance.Append(&mHeightfieldData->mData);
    instance.Append(&*mHeightfieldData->mTexture);
  }
}

void CModelSceneNodeMP1::RenderUnsortedNormal(CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext,
                                              const NCustomRender::CNormalModelRenderCommandMP1& command) const {
  const CModelFlagsMPT& flags = command.mFlags;
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  if (renderState.IsForcedSorted()) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  BindUnsortedMaterialData(drawContext, renderContext);
  AppendHeightfieldData(drawContext.mInstance);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderUnsortedMeshes(context, drawContext, mLod);
  context.BindState(previous);
}

void CModelSceneNodeMP1::RenderUnsortedNormalWithProj(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CNormalModelRenderProjCommandMP1& command) const {
  const CScopedCamera camera(context.TransformCache(), command.mViewProjection, command.mPosition, command.mForward);
  RenderUnsortedNormal(context, renderContext, command.mCommand);
}

void CModelSceneNodeMP1::RenderThermal(const CScene& scene, CGraphicsDeviceContext& context,
                                       const CSceneRenderContext& renderContext,
                                       const NCustomRender::CThermalModelRenderCommandMP1& command,
                                       EMeshType type) const {
  const CModelFlagsMPT& flags = command.mFlags;
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  rstl::optional_object< TColorData > clipPlane;
  if (mHasThermalMask && command.mParams.xc_.valid()) {
    clipPlane.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialThermalHeatMask::get_gun_clip_plane_id(),
                      CColor4f::FromVector4f(*command.mParams.xc_));
    instance.Append(&*clipPlane);
  }
  CMaterialInstance fallback;
  NRenderThermalVisor::SModelOverrideMtrlData overrideData;
  if (command.mParams.mMaterial == kTM_Override) {
    NRenderThermalVisor::append_scene_thermal_mtrl_data(instance, fallback, overrideData, command.mParams, scene,
                                                        renderContext);
  }
  fallback.Append(renderContext.mFallbackMaterialInstance);
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, &instance, &fallback, &renderState, nullptr, nullptr, 1, 0);
  AppendHeightfieldData(drawContext.mInstance);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = NRenderThermalVisor::build_thermal_graphics_state(flags);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderMeshesByType(context, drawContext, mLod, type);
  context.BindState(previous);
}

void CModelSceneNodeMP1::RenderThermalInstances(
    const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CThermalInstancesModelRenderCommandMP1& command) const {
  const CModelFlagsMPT& flags = command.mFlags;
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  if (!NRenderDebugDefaults::skAllowCustomInstance) {
    for (const rstl::rc_ptr< ISceneNodeHandle >& handle : command.mNodes) {
      if (const CRenderSceneNode* node = scene.GetRenderNodeByHandle(*handle)) {
        const NCustomRender::CThermalModelRenderCommandMP1 single(handle, command.mParams, flags);
        NCustomRender::render_unsorted_custom(*node, scene, context, const_cast< CSceneRenderContext& >(renderContext),
                                              &single);
      }
    }
    return;
  }
  if (command.mNodes.size() == 0) {
    return;
  }
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  const CMaterialInstanceData_Query instancing(skUnknownMaterialId, TMaterialFlags(1 << kMF_MFIN));
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&instancing);
  CMaterialInstance fallback;
  NRenderThermalVisor::SModelOverrideMtrlData overrideData;
  if (command.mParams.mMaterial == kTM_Override) {
    NRenderThermalVisor::append_scene_thermal_mtrl_data(instance, fallback, overrideData, command.mParams, scene,
                                                        renderContext);
  }
  fallback.Append(renderContext.mFallbackMaterialInstance);
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, &instance, &fallback, &renderState, nullptr, nullptr, 1, 0);
  CModelRenderableDrawHelper helper(context, drawContext);
  const uint lodCount = model->GetLods().size();
  rstl::reserved_vector< SThermalInstanceRange, 8 > ranges;
  const uint nodeCount = command.mNodes.size();
  NParticleGfxMem::CAlloc alloc;
  {
    const NParticleGfxMem::CScopedAlloc memory(context, &alloc, nodeCount * sizeof(SThermalInstance), 8);
    if (memory.GetData() == nullptr) {
      return;
    }
    SThermalInstance* const first = reinterpret_cast< SThermalInstance* >(alloc.mData);
    SThermalInstance* const last = first + nodeCount;
    SThermalInstance* out = first;
    for (uchar lod = 0; lod < lodCount; ++lod) {
      const uint start = out - first;
      uint count = 0;
      for (const rstl::rc_ptr< ISceneNodeHandle >& handle : command.mNodes) {
        const CModelSceneNodeMP1* node = static_cast< const CModelSceneNodeMP1* >(scene.GetRenderNodeByHandle(*handle));
        if (node == nullptr || node->mLod != lod) {
          continue;
        }
        out->mTransform = node->GetTransform();
        out->mColor = node->GetInstanceColor();
        out->mProbe = node->GetBakedLightingProbeHandle().GetProbeIndex();
        ++out;
        ++count;
        if (out == last) {
          break;
        }
      }
      if (count != 0) {
        const SThermalInstanceRange range = {lod, start, count};
        ranges.push_back(range);
      }
      if (out == last) {
        break;
      }
    }
  }
  const TVertexInputMappingID inputMapping = CGraphicsUtilCache::Get()->GetThermalInstanceBufferInputMappingID();
  SMaterialDrawInfo info(renderContext.mTechnique, renderContext.mPass,
                         SVertexBufferBindDesc(NParticleGfxMem::buffer_for_alloc(alloc), inputMapping, alloc.mOffset,
                                               sizeof(SThermalInstance)),
                         0, 0);
  context.TransformCache().BindModelToWorld(CTransform4f::skIdentity);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = NRenderThermalVisor::build_thermal_graphics_state(flags);
  previous.SetSameStates(state);
  context.BindState(state);
  for (const SThermalInstanceRange& range : ranges) {
    info.mFirstInstance = range.mFirst;
    info.mInstanceCount = range.mCount;
    const EMeshGroup group =
        drawContext.mRenderContext->mRenderPass == CSceneRenderContext::kRP_2 ? kMG_Shadow : kMG_Unsorted;
    for (const ushort meshIndex : model->GetMeshes(range.mLod, group)) {
      const CRenderMesh& mesh = model->GetMeshes()[meshIndex];
      if (drawContext.mRenderContext->mQuery->MeshDrawFilterCheck(mesh.GetFlags())) {
        helper.SetupStateForMesh_Unsorted(*model, meshIndex, true);
        model->SetupMaterialAndRenderMesh(context, mesh, helper.Instance(), &drawContext.mCustomInstance,
                                          renderContext.mFallbackTechnique, info);
      }
    }
  }
  context.BindState(previous);
}

void CModelSceneNodeMP1::RenderZFirstAlphaAdditive(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1& command) const {
  const NCustomRender::CNormalModelRenderCommandMP1 normal(command.GetNode(), command.mAlphaFlags, false);
  RenderUnsortedNormal(context, renderContext, normal);
  RenderSortedNormal(context, renderContext, normal);
  if (command.mAdditiveFlags.ShouldRender()) {
    RenderMeshGroupStateFromFlags(context, renderContext, kMG_All, command.mAdditiveFlags);
  }
}

void CModelSceneNodeMP1::RenderMaterialOverride(CGraphicsDeviceContext& context,
                                                const CSceneRenderContext& renderContext,
                                                const NCustomRender::CRenderMaterialOverrideCommand& command,
                                                EMeshType type) const {
  if (GetRenderModel() == nullptr) {
    return;
  }
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(command.mData.get());
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &mState, nullptr, nullptr, 1, 0);
  context.TransformCache().BindModelToWorld(GetTransform());
  if (command.mState.valid()) {
    context.BindState(*command.mState);
    RenderMeshesNoState(context, drawContext, type == kMT_Unsorted ? kMG_Unsorted : kMG_Sorted, mLod);
  } else {
    RenderMeshesByType(context, drawContext, mLod, type);
  }
}

void CModelSceneNodeMP1::RenderShadowMap(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                         const NCustomRender::CShadowMapCommand& command, EMeshType type) const {
  const CRenderModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  const TMaterialInstanceData_TypedSingle< CMaterialIntData > depthData(
      NMaterialSimpleDepth::get_function_desc().mTypeId, TMaterialFlags(), EMaterialDataId(0x41), 0);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  const short lastLod = model->GetLods().size() - 1;
  const short minLod = command.mLod.mMin < lastLod ? short(command.mLod.mMin) : lastLod;
  const short maxLod = command.mLod.mMax < lastLod ? short(command.mLod.mMax) : lastLod;
  const int lod = mLod + command.mLod.mBias;
  const uchar shadowLod = lod < minLod ? int(minLod) : lod > maxLod ? int(maxLod) : lod;
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&depthData);
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &mState, nullptr, nullptr, 1, 0);
  context.BindState(state);
  RenderMeshesNoState(context, drawContext, type == kMT_Unsorted ? kMG_Unsorted : kMG_Sorted, shadowLod);
}

void CModelSceneNodeMP1::RenderSilhouette(const CScene& scene, CGraphicsDeviceContext& context,
                                          const CSceneRenderContext& renderContext,
                                          const NCustomRender::CSilhouetteRenderCommandMP1& command) const {
  const CModelFlagsMPT flags = command.mFlags;
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  if (__builtin_fabsf(command.mWidth) < 1e-05f) {
    ConstructDepthBias(context, depthBias);
  } else {
    depthBias.emplace(context, GetBounds().GetCenterPoint(), command.mWidth);
  }
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  CMaterialInstance instance;
  NRenderSilhouette::SShellModelOverrideMtrlData overrideData;
  instance.Append(renderContext.mMaterialInstance);
  const CSceneGameDataMP1* gameData = static_cast< const CSceneGameDataMP1* >(scene.GetSceneGameDataInterfacePtr());
  if (gameData != nullptr && gameData->mShellData != nullptr) {
    NRenderSilhouette::append_shell_model_override_mtrl(instance, overrideData, *gameData->mShellData, command.mType,
                                                        command.mFlags.GetColor().GetAlpha());
  }
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  {
    const CModelFlagsMPT normal = CModelFlagsMPT::Normal(); // the depth first
    const NSceneRenderGraphs::SContext pass(scene, const_cast< CSceneRenderContext& >(renderContext),
                                            EMaterialTechnique(1), EMaterialPass(0));
    CModelRenderUtil::DisableColorWrite(context);
    const CModelRenderState renderState = normal.CreateModelRenderState(mState, renderContext);
    const CGraphicsState depthState = normal.CreateGraphicsState(renderContext);
    context.BindState(depthState);
    const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                  &renderState, nullptr, nullptr, 1, 0);
    RenderMeshesNoState(context, drawContext, kMG_All, mLod);
    CModelRenderUtil::EnableColorWrite(context);
  }
  const NSceneRenderGraphs::SContext pass(scene, const_cast< CSceneRenderContext& >(renderContext),
                                          EMaterialTechnique(4), EMaterialPass(1));
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &renderState, nullptr, nullptr, 1, 0);
  context.BindState(state);
  RenderMeshesNoState(context, drawContext, kMG_All, mLod);
  context.BindState(previous);
}

void CModelSceneNodeMP1::RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                                 CSceneRenderContext& renderContext,
                                                 const IRenderSceneNodeCustomData* data) const {
  if (data == nullptr || data->IsInstancing()) {
    return;
  }
  switch (data->GetId()) {
  case NCustomRender::kMC_Camera:
    RenderCmdCamera(context, static_cast< const NCustomRender::CCameraCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Normal:
    RenderSortedNormal(context, renderContext,
                       static_cast< const NCustomRender::CNormalModelRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_NormalProj:
    RenderSortedNormalWithProj(context, renderContext,
                               static_cast< const NCustomRender::CNormalModelRenderProjCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Thermal: {
    const NCustomRender::CThermalModelRenderCommandMP1& command =
        static_cast< const NCustomRender::CThermalModelRenderCommandMP1& >(*data);
    if (NRenderDebugDefaults::skAllowThermalVisor) {
      RenderThermal(scene, context, renderContext, command, kMT_Sorted);
    } else {
      RenderSortedNormal(context, renderContext,
                         NCustomRender::CNormalModelRenderCommandMP1(command.GetNode(), command.mFlags, false));
    }
    break;
  }
  case NCustomRender::kMC_XRay:
    RenderXRay(context, renderContext, static_cast< const NCustomRender::CXRayModelRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Ashy: {
    const NCustomRender::CAshyModelRenderCommandMP1& command =
        static_cast< const NCustomRender::CAshyModelRenderCommandMP1& >(*data);
    RenderSortedNormal(context, renderContext,
                       NCustomRender::CNormalModelRenderCommandMP1(command.GetNode(), CModelFlagsMPT::Normal(), false));
    break;
  }
  case NCustomRender::kMC_Solid: {
    const NCustomRender::CSolidModelRenderCommandMP1& command =
        static_cast< const NCustomRender::CSolidModelRenderCommandMP1& >(*data);
    RenderSortedNormal(context, renderContext,
                       NCustomRender::CNormalModelRenderCommandMP1(command.GetNode(), command.mFlags, false));
    break;
  }
  case NCustomRender::kMC_ZFirstAlphaAdditive:
    RenderZFirstAlphaAdditive(context, renderContext,
                              static_cast< const NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kCC_RenderMaterialOverride:
    RenderMaterialOverride(context, renderContext,
                           static_cast< const NCustomRender::CRenderMaterialOverrideCommand& >(*data), kMT_Sorted);
    break;
  case NCustomRender::kCC_ShadowMap:
    RenderShadowMap(context, renderContext, static_cast< const NCustomRender::CShadowMapCommand& >(*data), kMT_Sorted);
    break;
  default:
    break;
  }
}

void CModelSceneNodeMP1::RenderSortedNormal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                            const NCustomRender::CNormalModelRenderCommandMP1& command) const {
  const CModelFlagsMPT& flags = command.mFlags;
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  BindSortedMaterialData(drawContext, renderContext);
  AppendHeightfieldData(drawContext.mInstance);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderSortedMeshes(context, drawContext, mLod);
  context.BindState(previous);
}

void CModelSceneNodeMP1::RenderSortedNormalWithProj(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CNormalModelRenderProjCommandMP1& command) const {
  const CScopedCamera camera(context.TransformCache(), command.mViewProjection, command.mPosition, command.mForward);
  RenderSortedNormal(context, renderContext, command.mCommand);
}

void CModelSceneNodeMP1::RenderXRay(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                    const NCustomRender::CXRayModelRenderCommandMP1& command) const {
  const float exposure = renderContext.mTonemapParams.GetInverseExposure(kEU_Auto);
  const float alpha = command.mColor.GetAlpha();
  const CColor4f color(exposure * command.mColor.GetRed(), exposure * command.mColor.GetGreen(),
                       exposure * command.mColor.GetBlue(),
                       NRenderDebugDefaults::skXRayModelAlpha - alpha >= 0.f ? alpha
                                                                             : NRenderDebugDefaults::skXRayModelAlpha);
  const CModelFlagsMPT flags = CModelFlagsMPT::AlphaBlended(color)
                                   .SetWriteZBufferBeforeRender(true, false)
                                   .DepthCompareUpdate(true, true)
                                   .WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_Unknown12));
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  CMaterialInstance xray;
  NRenderXRayVisor::load_xray_material_state(xray);
  const TColorData brightness(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x33),
                              CColor4f(exposure, exposure * NRenderDebugDefaults::skXRayModelBright,
                                       NRenderDebugDefaults::skXRayModelContrast, 0.f));
  const TColorData fade(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x34),
                        CColor4f(NRenderDebugDefaults::skXRayModelDistanceNear,
                                 NRenderDebugDefaults::skXRayModelDistanceFar,
                                 NRenderDebugDefaults::skXRayModelAlphaNear,
                                 NRenderDebugDefaults::skXRayModelAlphaFar));
  xray.Append(&brightness);
  xray.Append(&fade);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&xray);
  const CGraphicsState previous = context.GetBoundState();
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                          &renderState, nullptr, nullptr, 1, 0);
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  BindSortedMaterialData(drawContext, renderContext);
  context.BindState(state);
  RenderSortedMeshes(context, drawContext, mLod);

  // Its own materials on top.
  const CModelFlagsMPT ownFlags =
      CModelFlagsMPT::AlphaBlended(color).WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_Unknown12));
  const CModelRenderState ownRenderState = ownFlags.CreateModelRenderState(mState, renderContext);
  CMaterialInstance ownInstance;
  ownInstance.Append(renderContext.mMaterialInstance);
  CModelRenderableDrawContext ownDrawContext(&renderContext, &ownInstance, renderContext.mFallbackMaterialInstance,
                                             &ownRenderState, nullptr, nullptr, 1, 0);
  const CGraphicsState ownState = ownFlags.CreateGraphicsState(renderContext);
  BindSortedMaterialData(ownDrawContext, renderContext);
  context.BindState(ownState);
  RenderSortedMeshes(context, ownDrawContext, mLod);
  context.BindState(previous);
}

void CModelSceneNodeMP1::RenderMeshesByType(CGraphicsDeviceContext& context,
                                            const CModelRenderableDrawContext& drawContext, uint lod,
                                            EMeshType type) const {
  if (type == kMT_Unsorted) {
    RenderUnsortedMeshes(context, drawContext, lod);
  } else {
    RenderSortedMeshes(context, drawContext, lod);
  }
}

void CModelSceneNodeMP1::RenderMeshGroupStateFromFlags(CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext, EMeshGroup group,
                                                       const CModelFlagsMPT& flags) const {
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  const CScopedFrontFace frontFace(context, EFrontFace(CMath::IsTransformMirrored(GetTransform())));
  const CScopedCullMode cullMode(context, kCM_Back);
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  BindUnsortedMaterialData(drawContext, renderContext);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderMeshesNoState(context, drawContext, group, mLod);
  context.BindState(previous);
}
