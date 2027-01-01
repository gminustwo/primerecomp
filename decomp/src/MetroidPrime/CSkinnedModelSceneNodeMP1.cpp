#include "MetroidPrime/CSkinnedModelSceneNodeMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CBakedLightingProbeBin.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp" // has the bound state
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsSystemValues.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelCustomDataMPT.hpp"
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
#include "Kyoto/Graphics/CSkinnedModelSurfaceDataMPT.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NGraphicsFormatConversion.hpp"
#include "Kyoto/Graphics/NParticleGfxMem.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/CSkinningMaterialData.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialSimpleDepth.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CModelRenderCommandsMP1.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"
#include "MetroidPrime/Materials/NMaterialThermalHeatMask.hpp"
#include "MetroidPrime/NCustomRenderMPT.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/NRenderSilhouette.hpp"
#include "MetroidPrime/NRenderThermalVisor.hpp"
#include "MetroidPrime/NRenderXRayVisor.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"

// What the shaders get about the rain. The names of the fields are guesses.
struct SRainSystemParams {
  CVector3f mRight;
  float x24_;
  CVector3f mForward;
  float x28_;
  CVector3f mUp;
  float x2c_;
};
CHECK_SIZEOF(SRainSystemParams, 0x30);

namespace {
typedef TMaterialInstanceData_TypedSingle< CMaterialColorData > TColorData;
typedef TMaterialInstanceData_TypedSingle< TPODMaterialData< SRainSystemParams > > TRainData;

// The class names in here are guesses, except those of the templates.

// Whether what is too close gets cut off, for as long as it lives.
class CScopedRasterControl {
public:
  inline CScopedRasterControl(CGraphicsDeviceContext& context, const SRasterControlState& control)
  : mContext(context), mPrevious(context.GetBoundState().GetRasterControl()) {
    Bind(control);
  }
  inline ~CScopedRasterControl() { Bind(mPrevious); }

private:
  inline void Bind(const SRasterControlState& control) {
    CGraphicsState state;
    state.SetRasterControl(control);
    mContext.BindState(state);
  }

  CGraphicsDeviceContext& mContext;
  SRasterControlState mPrevious;
};

// How bright what glows is, for as long as it lives.
class CScopedExposureScale {
public:
  inline CScopedExposureScale(CGraphicsDeviceContext& context, float scale)
  : mContext(context), mPrevious(context.SystemValues()) {
    Set(scale * context.SystemValues().GetInverseTonemapExposure());
  }
  inline ~CScopedExposureScale() { Set(mPrevious.GetInverseTonemapExposure()); }

private:
  inline void Set(float exposure) {
    CGraphicsSystemValues& values = mContext.SystemValues();
    values.SetInverseTonemapExposure(exposure);
    values.MarkChanged();
  }

  CGraphicsDeviceContext& mContext;
  CGraphicsSystemValues mPrevious;
};
CHECK_SIZEOF(CScopedExposureScale, 0x20);

// One color for all that glows.
class CIncandescenceData final : public CMaterialInstanceData_NullImplementation {
public:
  inline explicit CIncandescenceData(const CColor4f& color)
  : CMaterialInstanceData_NullImplementation(skUnknownMaterialId, TMaterialFlags()), mColor(color) {
    mDataMask.Set(EMaterialDataId(0x23));
    mDataMask.Set(EMaterialDataId(0x2c));
  }
  bool IsReady() const override { return true; }
  const CColor4f* GetColor(EMaterialDataId id) const override {
    if (id == 0x23 || id == 0x2c) {
      return &mColor;
    }
    return nullptr;
  }

private:
  CColor4f mColor;
};
CHECK_SIZEOF(CIncandescenceData, 0x30);

// How far something is frozen, and from where.
class CIceData final : public CMaterialInstanceData_NullImplementation {
public:
  inline CIceData()
  : CMaterialInstanceData_NullImplementation(skUnknownMaterialId, TMaterialFlags())
  , mParams(0.f, 0.f, 0.f, 0.f)
  , mDirection(0.f, 0.f, 0.f, 1.f) {
    mDataMask.Set(EMaterialDataId(0x35));
    mDataMask.Set(EMaterialDataId(0x36));
  }
  bool IsReady() const override { return true; }
  const CColor4f* GetColor(EMaterialDataId id) const override {
    return id == 0x36 ? &mDirection : id == 0x35 ? &mParams : nullptr;
  }

  CColor4f mParams;
  CColor4f mDirection;
};
CHECK_SIZEOF(CIceData, 0x40);

struct SIncandescence {
  rstl::optional_object< CIncandescenceData > mColor;
  rstl::optional_object< CScopedExposureScale > mExposure;
};

// A copy of the model in the thermal visor.
struct SThermalInstance {
  CTransform4f mTransform;
  CColor4f mColor;
  float mProbe;
  uchar mFirstBone;
  uchar x45_[3];
};
CHECK_SIZEOF(SThermalInstance, 0x48);

// The copies with the same level of detail.
struct SThermalInstanceRange {
  uint mLod;
  uint mFirst;
  uint mCount;
};
} // namespace

static void ScaleIncandescence(float scale, CGraphicsDeviceContext& context, CMaterialInstance& instance,
                               SIncandescence& data) {
  data.mColor.emplace(CColor4f(scale, scale, scale, 1.f));
  data.mExposure.emplace(context, scale);
  instance.Append(&*data.mColor);
}

// powf(x, 0.5f): the game's compiler made this of it, ours leaves the call. The unit's flags have the check for errno.
static inline float SquareRoot(float x) {
  const float root = __builtin_fabsf(__builtin_sqrtf(x));
  return x == -__builtin_inff() ? __builtin_inff() : root;
}

// Adds the data of a material from the game's files.
[[gnu::always_inline]] static inline void AppendMaterial(CMaterialInstance& instance, const CObjectId& id) {
  typedef TToken< NMaterialInstance::CMaterialInstanceResource > TMaterialToken;
  const rstl::optional_object< CToken > token(
      gpResourceStore->GetObj(NMaterialInstanceFormat::build_tag(id, CObjectId::Invalid())));
  if (token.valid()) {
    const rstl::single_ptr< TMaterialToken > locked(NEW TMaterialToken(*token));
    locked->Lock();
    TMaterialToken use(*locked);
    const NMaterialInstance::CMaterialInstanceResource* material = use.GetT();
    if (material->IsLoadedAndReady()) {
      instance.Append(material->GetData());
    }
  }
}

CSkinnedModelSceneNodeMP1::CSkinnedModelSceneNodeMP1(CScene& scene, TNodeId id,
                                                     const CModelSceneNodeCreateData& createData,
                                                     const rstl::ncrc_ptr< CSkinnedModelSceneNodeDataMP1 >& data)
: CSkinnedModelSceneNode(scene, id, createData, data)
, mThermalMaskChecked(false)
, x311_(false)
, mHasThermalMask(false)
, mLod(0)
, mSurfaceState(-1) {}

CSkinnedModelSceneNodeMP1::~CSkinnedModelSceneNodeMP1() {}

void CSkinnedModelSceneNodeMP1::PullTransferData(CScene& scene) {
  CSkinnedModelSceneNode::PullTransferData(scene);
  CSkinnedModelSceneNodeDataMP1& data = static_cast< CSkinnedModelSceneNodeDataMP1& >(*mData);
  x311_ = data.xdc_;
  mProbePosition = data.mProbePosition;
  if (mSurfaceData.get() != nullptr) {
    if (mSurfaceData->ShouldGenerateQueryData() && mSurfaceTriangles->IsValid()) {
      mSurfaceData->SwapTriangleSets(mSurfaceTriangles);
      mSurfaceTriangles->Clear();
      if (mSurfaceData->IsReady()) {
        mSurfaceData->SetGenerationState(NModelSurfaceDataMPT::EGenerationState(uchar(data.mSurfaceState)));
      }
    }
    data.mSurfaceData = mSurfaceData;
  }
}

void CSkinnedModelSceneNodeMP1::PreRenderForScene(CScene& scene) {
  CSkinnedModelSceneNode::PreRenderForScene(scene);
  if (!mThermalMaskChecked) {
    if (const CRenderModel* model = GetRenderModel()) {
      mThermalMaskChecked = true;
      mHasThermalMask = NMaterialThermalHeatMask::has_thermal_mask_mtrl(model->GetMaterialCache());
      InitializeSurfaceData();
    }
  }
}

void CSkinnedModelSceneNodeMP1::InitializeSurfaceData() {
  if (mSurfaceState != -1 || !mRenderable.IsReady()) {
    return;
  }
  const CRenderSkinnedModel* model = mRenderable.GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  const CModelCustomDataMPT* customData = static_cast< const CModelCustomDataMPT* >(model->GetCustomData());
  if (customData == nullptr) {
    mSurfaceState = 0;
    return;
  }
  const rstl::rc_ptr< CModelSurfaceMetaDataMPT > metaData = customData->GetModelSurfaceMetaData();
  if (mSurfaceData.get() == nullptr) {
    mSurfaceData = rstl::make_ncrc_ptr< CSkinnedModelSurfaceDataMPT >(metaData);
    mSurfaceTriangles = rstl::make_ncrc_ptr< CModelSurfaceDataTriangleSetMPT >();
    mSurfaceState = 1;
    mSurfaceData->SetGenerationState(NModelSurfaceDataMPT::kGS_On);
  }
}

void CSkinnedModelSceneNodeMP1::PreRenderForContext(CScene& scene, CGraphicsDeviceContext& context,
                                                    CSceneRenderContext& renderContext) {
  CRenderSceneNode::PreRenderForContext(scene, context, renderContext);
  if (mSurfaceData.get() != nullptr && mSurfaceData->ShouldGenerateQueryData()) {
    GenerateSurfaceData(context);
  }
}

typedef rstl::reserved_vector< const uchar*, 4 > TLockedBuffers;

static inline CVector3f ReadVector(const TLockedBuffers& buffers, const SVertexDataComponent& component, int vertex) {
  if (const uchar* buffer = buffers[component.mBuffer]) {
    const uchar* data = buffer + component.mOffset + component.mStride * vertex;
    if (component.mFormat == kVDF_Float3) {
      const float* values = reinterpret_cast< const float* >(data);
      return CVector3f(values[0], values[1], values[2]);
    }
    if (component.mFormat == kVDF_34) {
      const ushort* values = reinterpret_cast< const ushort* >(data);
      return CVector3f(NGraphicsFormatConversion::convert_float16_to_float32(values[0]),
                       NGraphicsFormatConversion::convert_float16_to_float32(values[1]),
                       NGraphicsFormatConversion::convert_float16_to_float32(values[2]));
    }
  }
  return CVector3f::skZeroVector;
}

static inline CVector4i ReadBones(const TLockedBuffers& buffers, const SVertexDataComponent& component, int vertex) {
  if (const uchar* buffer = buffers[component.mBuffer]) {
    const uchar* data = buffer + component.mOffset + component.mStride * vertex;
    return CVector4i(data[0], data[1], data[2], data[3]);
  }
  return CVector4i(0, 0, 0, 0);
}

void CSkinnedModelSceneNodeMP1::GenerateSurfaceData(CGraphicsDeviceContext& context) {
  if (mSurfaceState != 1 || mSurfaceData.get() == nullptr || !mSurfaceData->ShouldGenerateQueryData()) {
    return;
  }
  const CRenderSkinnedModel* model = mRenderable.GetSkinnedModel();
  if (model == nullptr) {
    return;
  }
  TLockedBuffers buffers;
  const CModelSurfaceMetaDataMPT& metaData = *mSurfaceData->GetMetaData();
  NModelSurfaceDataMPT::generate_probabilities_for_triangle_set(mProbabilities);
  const int count = mProbabilities.size();
  mSurfaceTriangles->Clear();
  uchar bufferIndex = 0;
  CVector3i vertices = CVector3i::skZeroVector;
  rstl::reserved_vector< CVector3f, 3 > positions(3, CVector3f::skZeroVector);
  rstl::reserved_vector< CVector3f, 3 > weights(3, CVector3f::skZeroVector);
  rstl::reserved_vector< CVector4i, 3 > bones(3, CVector4i::skZeroVector);
  for (int i = 0; i < count; ++i) {
    metaData.SelectTriangleByProbability(mProbabilities[i], bufferIndex, vertices);
    CGraphicsVertexBufferToken& buffer = *model->GetVertexBuffers()[bufferIndex];
    const SVertexDataComponent* position = buffer.GetComponent(kVC_Position);
    const SVertexDataComponent* weight = buffer.GetComponent(kVC_11);
    const SVertexDataComponent* bone = buffer.GetComponent(kVC_10);
    if (position == nullptr || weight == nullptr || bone == nullptr) {
      return;
    }
    const uint bufferCount = buffer.GetBufferCount();
    if (bufferCount == 0) {
      return;
    }
    buffers.resize(bufferCount, nullptr);
    for (uint j = 0; j < bufferCount; ++j) {
      buffers[j] = static_cast< const uchar* >(
          buffer.LockBuffer(context, j, CGraphicsVertexBufferToken::kLT_ReadNoFlush, nullptr));
      if (buffers[j] == nullptr) {
        return;
      }
    }
    const int corners[3] = {vertices.GetX(), vertices.GetY(), vertices.GetZ()};
    for (int j = 0; j < 3; ++j) {
      const int vertex = corners[j];
      positions[j] = ReadVector(buffers, *position, vertex);
      weights[j] = ReadVector(buffers, *weight, vertex);
      bones[j] = ReadBones(buffers, *bone, vertex);
    }
    mSurfaceTriangles->AddTriangle(positions[0], positions[1], positions[2], weights[0], weights[1], weights[2],
                                   bones[0], bones[1], bones[2]);
    for (int j = 0; j < buffers.size(); ++j) {
      buffer.UnlockBuffer(context, j, nullptr);
    }
  }
}

void CSkinnedModelSceneNodeMP1::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       CSceneRenderBins& bins) {
  RenderablePreRenderForContext(scene, renderContext, bins);
  PickLodLevel(renderContext);
  if (mProbePosition.valid()) {
    RequestLightProbeOverrideIfApplicable(renderContext, bins);
  } else {
    RequestLightProbeIfApplicable(renderContext, bins);
  }
}

void CSkinnedModelSceneNodeMP1::PickLodLevel(const CSceneRenderContext& renderContext) {
  mLod = 0;
  if (!mBestLodOnly) {
    const CRenderModel* model = GetSkinnedModel();
    if (model != nullptr && model->GetLods().size() != 0) {
      const float scale = NRenderUtil::GetMaxAxisScale(GetTransform());
      const float inverseScale = FastReciprocalF(__builtin_fmaxf(scale * scale, 1.1920929e-07f));
      mLod = model->PickLodLevel(renderContext.mLodParams, GetBounds().GetCenterPoint(),
                                 GetBounds().GetBoundingRadiusSquared(), inverseScale);
    }
  }
}

void CSkinnedModelSceneNodeMP1::RequestLightProbeOverrideIfApplicable(const CSceneRenderContext& renderContext,
                                                                      CSceneRenderBins& bins) {
  if (!mProbePosition.valid()) {
    return;
  }
  CBakedLightingProbeHandle& handle = BakedLightingProbeHandle();
  if (handle.IsInvalid()) {
    return;
  }
  handle = CBakedLightingProbeHandle::MakeInitialized();
  if (renderContext.mBakedLighting == nullptr) {
    return;
  }
  const uchar group = mGroupId;
  if (renderContext.mBakedLighting->HasProbeData(group)) {
    const float height = GetProbeEvaluationPosition().GetY();
    bins.AddLightProbeQuery(&handle, group, CVector3f(mProbePosition->GetX(), height, mProbePosition->GetZ()));
  }
}

void CSkinnedModelSceneNodeMP1::PreRenderForContextCustom(CScene& scene, CGraphicsDeviceContext& context,
                                                   CSceneRenderContext& renderContext,
                                                   IRenderSceneNodeCustomData* data, CSceneRenderBins& bins) {}

void CSkinnedModelSceneNodeMP1::PreRenderForContextCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                             const CSceneRenderContext& renderContext,
                                                             IRenderSceneNodeCustomData* data,
                                                             CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextCustomConcurrent(scene, context, renderContext, data, bins);
  if (data == nullptr) {
    return;
  }
  if (x311_) {
    bins.Flags().Set(NSceneRenderContext::EFlag(2), true);
  }
  if (data->GetId() != NCustomRender::kMC_Normal) {
    return;
  }
  NCustomRender::CNormalModelRenderCommandMP1& command =
      static_cast< NCustomRender::CNormalModelRenderCommandMP1& >(*data);
  if (!NCustomRender::should_instance_with_flags(command.mFlags) || mState.IsForcedSorted()) {
    return;
  }
  if (GetRenderModel()->GetMeshes(mLod, kMG_Unsorted).size() != 0 &&
      AddUnsortedToInstancingBin(renderContext, mLod, bins)) {
    command.mInstancing = true;
  }
}

void CSkinnedModelSceneNodeMP1::RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                        const CSceneRenderContext& renderContext,
                                                        const IRenderSceneNodeCustomData* data) const {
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
  case NCustomRender::kMC_Ashy:
    RenderAshy(context, renderContext, static_cast< const NCustomRender::CAshyModelRenderCommandMP1& >(*data),
               kMT_Unsorted);
    break;
  case NCustomRender::kMC_Icy:
    RenderIcy(context, renderContext, static_cast< const NCustomRender::CIcyModelRenderCommandMP1& >(*data));
    break;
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
  case NCustomRender::kMC_FaceReflection:
    RenderFaceReflection(scene, context, renderContext,
                         static_cast< const NCustomRender::CFaceReflectionRenderCommandMP1& >(*data));
    break;
  case NCustomRender::kMC_Gun:
    RenderGun(context, renderContext, static_cast< const NCustomRender::CGunRenderCommandMP1& >(*data), kMT_Unsorted);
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

void CSkinnedModelSceneNodeMP1::RenderCmdCamera(CGraphicsDeviceContext& context,
                                         const NCustomRender::CCameraCommandMP1& command) const {
  context.TransformCache().BindProjection(command.mViewProjection);
  context.TransformCache().BindRetroViewToWorld(
      CTransform4f::LookAt(command.mPosition, command.mForward, CVector3f::skUpVector, 1.9073486e-06f));
}

void CSkinnedModelSceneNodeMP1::RenderUnsortedNormal(CGraphicsDeviceContext& context,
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
  rstl::optional_object< CScopedRasterControl > rasterControl;
  if (flags.GetOtherFlags().Has(kMF_DepthRangeNear)) {
    rasterControl.emplace(context, SRasterControlState(EDepthClipEnabled(1)));
  }
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  SIncandescence incandescence;
  if (flags.GetTrans() == 4) {
    ScaleIncandescence(flags.GetColor().GetRed(), context, drawContext.mInstance, incandescence);
  }
  BindUnsortedMaterialData(drawContext, renderContext);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderUnsortedMeshes(context, drawContext, mLod);
  context.BindState(previous);
}

void CSkinnedModelSceneNodeMP1::RenderUnsortedNormalWithProj(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CNormalModelRenderProjCommandMP1& command) const {
  const CScopedCamera camera(context.TransformCache(), command.mViewProjection, command.mPosition, command.mForward);
  RenderUnsortedNormal(context, renderContext, command.mCommand);
}

void CSkinnedModelSceneNodeMP1::RenderThermal(const CScene& scene, CGraphicsDeviceContext& context,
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
  rstl::optional_object< CScopedRasterControl > rasterControl;
  if (flags.GetOtherFlags().Has(kMF_DepthRangeNear)) {
    rasterControl.emplace(context, SRasterControlState(EDepthClipEnabled(1)));
  }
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
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = NRenderThermalVisor::build_thermal_graphics_state(flags);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderMeshesByType(context, drawContext, mLod, type);
  context.BindState(previous);
}

void CSkinnedModelSceneNodeMP1::RenderThermalInstances(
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
  // The bones of all of them; those with the same ones share them.
  rstl::growable_reserved_vector< const CSkinningMaterialData*, 16,
                                  rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(7) > >
      skinning;
  skinning.reserve(command.mNodes.size());
  uint boneCount = 0;
  for (const rstl::rc_ptr< ISceneNodeHandle >& handle : command.mNodes) {
    const CSkinnedModelSceneNodeMP1* node =
        static_cast< const CSkinnedModelSceneNodeMP1* >(scene.GetRenderNodeByHandle(*handle));
    if (node == nullptr) {
      continue;
    }
    const CSkinningMaterialData* data = node->mRenderable.GetSkinningData();
    bool isNew = true;
    for (const CSkinningMaterialData* other : skinning) {
      if (other->GetCharRenderData().Get() == data->GetCharRenderData().Get()) {
        isNew = false;
        break;
      }
    }
    if (isNew) {
      skinning.push_back(data);
      boneCount += data->GetCharRenderData()->GetBoneCount();
    }
  }
  if (boneCount > 239) {
    return;
  }
  TMaterialInstanceData_TypedSingle< CSkinningMaterialDataInstances > bones(
      skUnknownMaterialId, TMaterialFlags(0x88), CSkinningMaterialDataInstances(EMaterialDataId(0x5d)));
  bones.Data().SetSkinningDataRange(skinning.data(), skinning.data() + skinning.size());
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&bones);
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
        const CSkinnedModelSceneNodeMP1* node =
            static_cast< const CSkinnedModelSceneNodeMP1* >(scene.GetRenderNodeByHandle(*handle));
        if (node == nullptr || node->mLod != lod) {
          continue;
        }
        const CSkinningMaterialData* data = node->mRenderable.GetSkinningData();
        int firstBone = 0;
        for (const CSkinningMaterialData* other : skinning) {
          if (other->GetCharRenderData().Get() == data->GetCharRenderData().Get()) {
            break;
          }
          firstBone += other->GetCharRenderData()->GetBoneCount();
        }
        out->mTransform = node->GetTransform();
        out->mColor = node->GetInstanceColor();
        out->mProbe = node->GetBakedLightingProbeHandle().GetProbeIndex();
        out->mFirstBone = firstBone;
        out->x45_[0] = 0;
        out->x45_[1] = 0;
        out->x45_[2] = 0;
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
  const TVertexInputMappingID inputMapping =
      CGraphicsUtilCache::Get()->GetSkinnedThermalInstanceBufferInputMappingID();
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

void CSkinnedModelSceneNodeMP1::RenderAshy(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                           const NCustomRender::CAshyModelRenderCommandMP1& command,
                                           EMeshType type) const {
  const bool plasma = uchar(command.mType) == 0;
  const float speed =
      plasma ? NRenderDebugDefaults::skAshPlasmaFlameSpeed : NRenderDebugDefaults::skAshPowerBombFlameSpeed;
  const float width =
      plasma ? NRenderDebugDefaults::skAshPlasmaFlameWidth : NRenderDebugDefaults::skAshPowerBombFlameWidth;
  const float bloom = plasma ? NRenderDebugDefaults::skAshPlasmaBloom : NRenderDebugDefaults::skAshPowerBombBloom;
  const CColor4f ashColor =
      plasma ? NRenderDebugDefaults::skAshPlasmaBaseColor : NRenderDebugDefaults::skAshPowerBombBaseColor;
  const float amount = SquareRoot(speed * (1.f - command.mAmount));
  const CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  CMaterialInstance ash;
  {
    const uchar ashType = uchar(command.mType);
    SLdrRenderLooseDataMP1 data;
    if (NRenderLooseDataMP1::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
      AppendMaterial(ash, (ashType == 0 ? data.x94_ : data.x24c_).x0_);
    }
  }
  const TColorData position(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x39),
                            CColor4f(amount, command.mPosition.GetX(), command.mPosition.GetY(),
                                     command.mPosition.GetZ()));
  const TColorData look(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x38),
                        CColor4f(width, bloom, command.x44_ ? 0.01f : 0.f, 0.f));
  const TColorData color(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x37), ashColor);
  ash.Append(&position);
  ash.Append(&look);
  ash.Append(&color);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&ash);
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &mState, nullptr, nullptr, 1, 0);
  RenderMeshesByType(context, drawContext, mLod, type);
}

void CSkinnedModelSceneNodeMP1::RenderIcy(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                          const NCustomRender::CIcyModelRenderCommandMP1& command) const {
  const CModelFlagsMPT flags = CModelFlagsMPT::Normal().CullModeOff();
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  const CScopedExposureScale exposure(context, command.x34_);
  CIceData ice;
  const float shell =
      CMath::FastMin(1.f, command.x30_ / CMath::FastMax(0.0001f, NRenderDebugDefaults::skFreezeShellTime));
  const float icicles =
      CMath::FastMin(1.f, command.x30_ / CMath::FastMax(0.0001f, NRenderDebugDefaults::skFreezeIcicleTime));
  ice.mParams = CColor4f(NRenderDebugDefaults::skFreezeShellSize / 100.f * shell,
                         NRenderDebugDefaults::skFreezeIcicleLength * icicles,
                         NRenderDebugDefaults::skFreezeNoiseFrequency, 0.f);
  const CVector3f direction = command.mPosition.AsNormalizedOrZero();
  ice.mDirection = CColor4f(direction.GetX(), direction.GetY(), direction.GetZ(), 0.f);
  {
    SLdrRenderLooseDataMP1 data;
    if (NRenderLooseDataMP1::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
      AppendMaterial(instance, data.mIcyMaterialLooseData.x10_);
    }
  }
  instance.Append(&ice);
  const CModelRenderState renderState = mState;
  CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                          &renderState, nullptr, nullptr, 1, 0);
  BindUnsortedMaterialData(drawContext, renderContext);
  const CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  context.BindState(state);
  RenderSmoothMeshes(context, drawContext, 0, NModelFormat::EMeshClass(0));
  context.BindState(previous);
}

void CSkinnedModelSceneNodeMP1::RenderZFirstAlphaAdditive(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1& command) const {
  const NCustomRender::CNormalModelRenderCommandMP1 normal(command.GetNode(), command.mAlphaFlags, false);
  if (normal.mFlags.CanRenderUnsorted()) {
    RenderUnsortedNormal(context, renderContext, normal);
  } else {
    RenderSortedNormal(context, renderContext, normal);
  }
  if (command.mAdditiveFlags.ShouldRender()) {
    RenderMeshGroupStateFromFlags(context, renderContext, kMG_All, command.mAdditiveFlags);
  }
}

void CSkinnedModelSceneNodeMP1::RenderFaceReflection(
    const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CFaceReflectionRenderCommandMP1& command) const {
  const CModelFlagsMPT& flags = command.mCommand.mFlags;
  const CColor4f color = flags.GetColor();
  if (!(color.GetAlpha() > 0.f)) {
    return;
  }
  CGraphicsTransformCache& cache = context.TransformCache();
  const CMatrix4f projection = cache.GetViewToClip();
  const CTransform4f view = cache.GetRetroViewToWorld();
  cache.BindProjection(command.mViewProjection);
  cache.BindRetroViewToWorld(
      CTransform4f::LookAt(command.mPosition, command.mForward, CVector3f::skUpVector, 1.9073486e-06f));
  CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  renderState.mOverrides = 0;
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  drawContext.AdjustDiffuseColor(color);
  const float intensity = NRenderDebugDefaults::skFaceReflectionLightingIntensity;
  uint width = 1;
  if (context.GetBoundFrameBuffer() != nullptr &&
      context.GetBoundFrameBuffer()->GetColorAttachment(0).get() != nullptr) {
    width = context.GetBoundFrameBuffer()->GetColorAttachment(0)->GetWidth();
  }
  const TColorData params(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x33),
                          CColor4f(intensity, width, color.GetAlpha(), 0.1f));
  CMaterialInstance instance;
  instance.Append(&params);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(
      context, depthRange, CModelFlagsMPT::Normal().WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_DepthRangeNearest)));
  CModelRenderUtil::DisableColorWrite(context);
  RenderMeshesNoState(context, drawContext, kMG_Unsorted, mLod, nullptr);
  CModelRenderUtil::EnableColorWrite(context);
  RenderMeshesNoState(context, drawContext, kMG_All, mLod, &instance);
  context.BindState(previous);
  cache.BindProjection(projection);
  cache.BindRetroViewToWorld(view);
}

void CSkinnedModelSceneNodeMP1::RenderMaterialOverride(CGraphicsDeviceContext& context,
                                                const CSceneRenderContext& renderContext,
                                                const NCustomRender::CRenderMaterialOverrideCommand& command,
                                                EMeshType type) const {
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(command.mData.get());
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &mState, nullptr, nullptr, 1, 0);
  if (command.mState.valid()) {
    context.BindState(*command.mState);
    RenderMeshesNoState(context, drawContext, type == kMT_Unsorted ? kMG_Unsorted : kMG_Sorted, mLod, nullptr);
  } else {
    RenderMeshesByType(context, drawContext, mLod, type);
  }
}

void CSkinnedModelSceneNodeMP1::RenderShadowMap(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                         const NCustomRender::CShadowMapCommand& command, EMeshType type) const {
  const TMaterialInstanceData_TypedSingle< CMaterialIntData > depthData(
      NMaterialSimpleDepth::get_function_desc().mTypeId, TMaterialFlags(), EMaterialDataId(0x41), 0);
  CGraphicsState state;
  state.SetDepthMode(SDepthModeState(kDM_TestAndWrite));
  state.SetBlendMode(SBlendModeState(kBM_Opaque));
  uchar lod = mLod;
  if (const CRenderSkinnedModel* model = GetSkinnedModel()) {
    const short lastLod = model->GetLods().size() - 1;
    const short minLod = command.mLod.mMin < lastLod ? short(command.mLod.mMin) : lastLod;
    const short maxLod = command.mLod.mMax < lastLod ? short(command.mLod.mMax) : lastLod;
    const int biased = lod + command.mLod.mBias;
    lod = biased < minLod ? int(minLod) : biased > maxLod ? int(maxLod) : biased;
  }
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(&depthData);
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &mState, nullptr, nullptr, 1, 0);
  context.BindState(state);
  RenderMeshesNoState(context, drawContext, type == kMT_Unsorted ? kMG_Unsorted : kMG_Sorted, lod, nullptr);
}

void CSkinnedModelSceneNodeMP1::RenderGun(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                          const NCustomRender::CGunRenderCommandMP1& command, EMeshType type) const {
  const CModelFlagsMPT& flags = command.mFlags;
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  rstl::optional_object< TRainData > rain;
  rstl::optional_object< TColorData > clipPlane;
  if (command.mParams.mClipPlane.valid()) {
    clipPlane.emplace(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x3f),
                      CColor4f::FromVector4f(*command.mParams.mClipPlane));
    drawContext.mInstance.Append(&*clipPlane);
  }
  if (command.mParams.mRain.valid()) {
    const SGunRainParams& params = *command.mParams.mRain;
    const SRainSystemParams shaderParams = {params.x0_, params.x24_, params.xc_, params.x28_, params.x18_, 0.f};
    rain.emplace(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x71), shaderParams);
    drawContext.mInstance.Append(&*rain);
  }
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  SIncandescence incandescence;
  if (flags.GetTrans() == 4) {
    ScaleIncandescence(flags.GetColor().GetRed(), context, drawContext.mInstance, incandescence);
  }
  context.BindState(state);
  if (type == kMT_Unsorted) {
    BindUnsortedMaterialData(drawContext, renderContext);
    RenderUnsortedMeshes(context, drawContext, mLod);
  } else {
    BindSortedMaterialData(drawContext, renderContext);
    RenderSortedMeshes(context, drawContext, mLod);
  }
  context.BindState(previous);
}

void CSkinnedModelSceneNodeMP1::RenderSilhouette(const CScene& scene, CGraphicsDeviceContext& context,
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
  rstl::optional_object< CScopedRasterControl > rasterControl;
  if (flags.GetOtherFlags().Has(kMF_DepthRangeMiddle)) {
    rasterControl.emplace(context, SRasterControlState(EDepthClipEnabled(1)));
  }
  CMaterialInstance instance;
  NRenderSilhouette::SShellModelOverrideMtrlData overrideData;
  instance.Append(renderContext.mMaterialInstance);
  SIncandescence incandescence;
  if (flags.GetTrans() == 4) {
    ScaleIncandescence(flags.GetColor().GetRed(), context, instance, incandescence);
  }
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
    RenderMeshesNoState(context, drawContext, kMG_4, mLod, nullptr);
    CModelRenderUtil::EnableColorWrite(context);
  }
  const NSceneRenderGraphs::SContext pass(scene, const_cast< CSceneRenderContext& >(renderContext),
                                          EMaterialTechnique(4), EMaterialPass(1));
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &renderState, nullptr, nullptr, 1, 0);
  context.BindState(state);
  RenderMeshesNoState(context, drawContext, kMG_4, mLod, nullptr);
  context.BindState(previous);
}

void CSkinnedModelSceneNodeMP1::RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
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
  case NCustomRender::kMC_Gun:
    RenderGun(context, renderContext, static_cast< const NCustomRender::CGunRenderCommandMP1& >(*data), kMT_Sorted);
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

void CSkinnedModelSceneNodeMP1::RenderSortedNormal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                            const NCustomRender::CNormalModelRenderCommandMP1& command) const {
  const CModelFlagsMPT& flags = command.mFlags;
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  rstl::optional_object< CScopedRasterControl > rasterControl;
  if (flags.GetOtherFlags().Has(kMF_DepthRangeNear)) {
    rasterControl.emplace(context, SRasterControlState(EDepthClipEnabled(1)));
  }
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  SIncandescence incandescence;
  if (flags.GetTrans() == 4) {
    ScaleIncandescence(flags.GetColor().GetRed(), context, drawContext.mInstance, incandescence);
  }
  BindSortedMaterialData(drawContext, renderContext);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderSortedMeshes(context, drawContext, mLod);
  context.BindState(previous);
}

void CSkinnedModelSceneNodeMP1::RenderSortedNormalWithProj(
    CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
    const NCustomRender::CNormalModelRenderProjCommandMP1& command) const {
  const CScopedCamera camera(context.TransformCache(), command.mViewProjection, command.mPosition, command.mForward);
  RenderSortedNormal(context, renderContext, command.mCommand);
}

void CSkinnedModelSceneNodeMP1::RenderXRay(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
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
  rstl::optional_object< CScopedRasterControl > rasterControl;
  if (flags.GetOtherFlags().Has(kMF_DepthRangeNear)) {
    rasterControl.emplace(context, SRasterControlState(EDepthClipEnabled(1)));
  }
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

void CSkinnedModelSceneNodeMP1::RenderMeshesByType(CGraphicsDeviceContext& context,
                                            const CModelRenderableDrawContext& drawContext, uint lod,
                                            EMeshType type) const {
  if (type == kMT_Unsorted) {
    RenderUnsortedMeshes(context, drawContext, lod);
  } else {
    RenderSortedMeshes(context, drawContext, lod);
  }
}

void CSkinnedModelSceneNodeMP1::RenderMeshGroupStateFromFlags(CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext, EMeshGroup group,
                                                       const CModelFlagsMPT& flags) const {
  if (!NCustomRender::should_render_with_flags(flags)) {
    return;
  }
  rstl::optional_object< CScopedGraphicsDepthBias > depthBias;
  ConstructDepthBias(context, depthBias);
  rstl::optional_object< CScopedDepthRangeResetter > depthRange;
  NCustomRender::construct_depth_range_from_flags(context, depthRange, flags);
  const CModelRenderState renderState = flags.CreateModelRenderState(mState, renderContext);
  CModelRenderableDrawContext drawContext(&renderContext, renderContext.mMaterialInstance,
                                          renderContext.mFallbackMaterialInstance, &renderState, nullptr, nullptr, 1,
                                          0);
  BindUnsortedMaterialData(drawContext, renderContext);
  CGraphicsState previous = context.GetBoundState();
  const CGraphicsState state = flags.CreateGraphicsState(renderContext);
  previous.SetSameStates(state);
  context.BindState(state);
  RenderMeshesNoState(context, drawContext, group, mLod, nullptr);
  context.BindState(previous);
}
