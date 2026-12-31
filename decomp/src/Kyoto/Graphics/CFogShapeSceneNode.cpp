#include "Kyoto/Graphics/CFogShapeSceneNode.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Graphics/NTextureLUT.hpp"
#include "Kyoto/Materials/CFogShapeMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData_Single.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/NMaterialFogShape.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

static const uint skRampWidth = 128;
static const CColor4f skBlackColor(0.f, 0.f, 0.f, 1.f);
static const CAABox skBounds(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f));

static inline void set_color_ramp_transform(CMaterialInstanceData& material, const CVector4f& transform) {
  if (CFogShapeMaterialData* const data = static_cast< CFogShapeMaterialData* >(material.ComplexData(kMDI_FOGS))) {
    data->SetColorRampTransform(transform);
  }
}

CFogShapeSceneNode::CFogShapeSceneNode(CScene&, TNodeId id, const CFogShapeSceneNodeCreateData& createData,
                                       const rstl::ncrc_ptr< CFogShapeSceneNodeData >& data)
: CRenderSceneNode(id, createData.GetBase(), data), mMode(createData.GetMode()), mHeightRange(0.f, 0.f) {
  const float maxTime = createData.GetDensity().GetMaxTime();
  const float inverseDepth = FastReciprocalF(maxTime <= 0.001f ? 0.001f : maxTime);
  const rstl::ncrc_ptr< CGraphicsTextureToken > densityRamp =
      NTextureLUT::build_1D_R8_UNORM_texture_for_spline(createData.GetDensity(), skRampWidth, NTextureLUT::TFlags(0));
  const rstl::ncrc_ptr< CGraphicsTextureToken > colorRamp = NTextureLUT::build_1D_RGBA8_UNORM_texture_for_gradient(
      createData.GetGradient(), skRampWidth, NTextureLUT::TFlags(2));
  const CVector4f transform(0.f, 0.f, 0.f, 0.f);
  mMaterial.reset(new ("NA", nullptr) TMaterialInstanceData_TypedSingle< CFogShapeMaterialData >(
      NMaterialFogShape::get_function_desc().mTypeId, TMaterialFlags(), kMDI_FOGS, densityRamp, colorRamp,
      createData.GetColor(), inverseDepth, transform));
  {
    const rstl::auto_ptr< CMaterialData > depthFx(new ("NA", nullptr) CFogShapeMaterialData(
        kMDI_FOGS, densityRamp, colorRamp, createData.GetColor(), inverseDepth, transform));
    mDepthFxMaterial.reset(new ("NA", nullptr) CMaterialInstanceData_Single(depthFx));
  }
  {
    const rstl::ncrc_ptr< CGraphicsTextureToken >& black = CGraphicsUtilCache::Get()->GetBlackTexture();
    const rstl::auto_ptr< CMaterialData > depthFx(new ("NA", nullptr) CFogShapeMaterialData(
        kMDI_FOGS, densityRamp, black, skBlackColor, inverseDepth, transform));
    mAdditiveDepthFxMaterial.reset(new ("NA", nullptr) CMaterialInstanceData_Single(depthFx));
  }
}

CFogShapeSceneNode::~CFogShapeSceneNode() {}

void CFogShapeSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (mActive) {
    mHeightRange = static_cast< const CFogShapeSceneNodeData* >(mData.get())->mHeightRange;
  }
}

void CFogShapeSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (renderContext.mBins.GetFlags().Has(NSceneRenderContext::EFlag(9))) {
    return;
  }
  x31_2_ = true;
  const CVector4f transform =
      BuildColorRampTransform(renderContext.mCamera * CGraphicsMath::GetGfxToRetroSpaceTransform());
  set_color_ramp_transform(*mMaterial, transform);
  set_color_ramp_transform(*mDepthFxMaterial, transform);
  set_color_ramp_transform(*mAdditiveDepthFxMaterial, transform);
  // Drawn before everything else.
  bins.Sort(kSRS_DepthFxSorted).AddSortEntry(SSceneRenderSortEntry(this, 0, -10000.f, skBounds));
  bins.Flags().Set(NSceneRenderContext::kF_0, true);
  bins.Flags().Set(NSceneRenderContext::kF_ReadsDepthFx, true);
  if (mDepthFxMaterial->IsReady() && mAdditiveDepthFxMaterial->IsReady()) {
    bins.AddDepthFxNodeData(NDepthFx::SDepthFxData(NDepthFx::kDFT_Analytic, 2, NDepthFx::make_universal_bounds(),
                                                   *mDepthFxMaterial, *mAdditiveDepthFxMaterial));
  }
}

// What a place seen by the camera is multiplied with for its place in the ramp.
CVector4f CFogShapeSceneNode::BuildColorRampTransform(const CTransform4f& camera) const {
  switch (mMode) {
  case NFogShape::kM_Height: {
    const float scale = FastReciprocalF(mHeightRange.GetY() - mHeightRange.GetX());
    return CVector4f(camera.Get(1, 0) * scale, camera.Get(1, 1) * scale, camera.Get(1, 2) * scale,
                     camera.Get(1, 3) * scale - mHeightRange.GetX() * scale);
  }
  case NFogShape::kM_Depth: {
    const CFogShapeMaterialData* const data =
        static_cast< const CFogShapeMaterialData* >(mMaterial->GetComplexData(kMDI_FOGS));
    return CVector4f(0.f, 0.f, -data->GetInverseFogDepth(), 0.f);
  }
  default:
    return CVector4f(0.f, 0.f, 0.f, 0.f);
  }
}

void CFogShapeSceneNode::RenderDepthSortedEntry(const CScene&, CGraphicsDeviceContext& context,
                                                CSceneRenderContext& renderContext,
                                                const SSceneRenderSortEntry&) const {
  const rstl::ncrc_ptr< CGraphicsTextureToken > depth(renderContext.mBuffers.x30_);
  if (depth.get() == nullptr || !mMaterial->IsReady()) {
    return;
  }
  const TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > depthData(
      skUnknownMaterialId, TMaterialFlags(), NMaterialFogShape::get_depth_texture_id(), depth);
  const CMaterialInstance instance({static_cast< const CMaterialInstanceData* >(mMaterial.get()), &depthData});
  CRender2D::BindState(context, kBM_Alpha);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, instance);
}

const CAABox& CFogShapeSceneNode::GetBounds() const { return skBounds; }

const CTransform4f& CFogShapeSceneNode::GetTransform() const { return CTransform4f::skIdentity; }
