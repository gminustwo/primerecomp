#include "Kyoto/Graphics/CRenderPass_VolumetricFog.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CBakedLightingProbeTexture.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CScopedRasterizerDiscard.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/SVolumetricFogData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CVolumetricFogMaterialData.hpp"
#include "Kyoto/Materials/NMaterialVolumetricFog_Generate.hpp"
#include "Kyoto/Materials/NMaterialVolumetricFog_Render.hpp"
#include "Kyoto/Materials/SFogDensityRegionParams.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "rstl/algorithm.hpp"

namespace {
// The shader's. The names are guesses.
struct SGenerateParams {
  inline SGenerateParams()
  : mNear(0.f)
  , mHalfWidth(0.f)
  , mHalfHeight(0.f)
  , mDistance(0.f)
  , x10_(0.f)
  , x14_(0.f)
  , x18_(0.f)
  , mDensity(0.f)
  , mFadeScale(0.f)
  , mFadeOffset(1.f)
  , x28_(0.f)
  , x2c_(0.f)
  , mWindOffset(0.f, 0.f, 0.f)
  , x3c_(0.f)
  , mWidth(1)
  , mHeight(1)
  , mDepth(1)
  , x4c_(0)
  , mCellColumns(8)
  , mCellRows(4)
  , x58_(0)
  , x5c_(0)
  , mColor(1.f, 1.f, 1.f, 1.f)
  , mLightColor(1.f, 1.f, 1.f, 1.f)
  , mCameraToWorld(CTransform4f::skIdentity)
  , mWorldToProbes(CTransform4f::skIdentity) {}

  float mNear;
  float mHalfWidth; // of what is seen one unit before the camera
  float mHalfHeight;
  float mDistance;
  float x10_;
  float x14_;
  float x18_;
  float mDensity;
  float mFadeScale;
  float mFadeOffset;
  float x28_;
  float x2c_;
  CVector3f mWindOffset;
  float x3c_;
  uint mWidth;
  uint mHeight;
  uint mDepth;
  uint x4c_;
  uint mCellColumns;
  uint mCellRows;
  uint x58_;
  uint x5c_;
  CColor4f mColor;
  CColor4f mLightColor;
  CTransform4f mCameraToWorld;
  CTransform4f mWorldToProbes;
};
CHECK_SIZEOF(SGenerateParams, 0xe0);

// SVolumetricFogRegionParams's x58_ for each region. The names are guesses.
class CRegionValuesData final : public CPODMaterialData {
public:
  inline CRegionValuesData(EMaterialDataId id) : CPODMaterialData(id) {}
  const void* GetData() const override { return mValues.data(); }
  uint GetDataLength() const override { return uint(mValues.size() * sizeof(float)); }
  inline rstl::reserved_vector< float, 8 >& Get() { return mValues; }

private:
  rstl::reserved_vector< float, 8 > mValues;
};
CHECK_SIZEOF(CRegionValuesData, 0x38);

typedef rstl::vector< NMaterialFeatures::SFogDensityRegionParams > TRegionParams;
typedef TPODMaterialData< SGenerateParams > TGenerateParamsData;
typedef TPODMaterialData< TRegionParams > TRegionParamsData;
typedef TMaterialInstanceData_TypedSingle< TGenerateParamsData > TGenerateParamsMaterial;
typedef TMaterialInstanceData_TypedSingle< CVolumetricFogMaterialData > TDepthFxMaterial;
} // namespace

static const uint skMaxRegions = 8;
static const uint skDepth = 64;
static const uint skPixelsPerCell = 16;

static const EMaterialDataId skDensityMapIds[skMaxRegions] = {
    kMDI_TCH3, kMDI_TCH4, kMDI_TCH5, kMDI_FOGR, kMDI_SPCT, kMDI_LIBD, kMDI_LIBS, kMDI_REFS,
};

CRenderPass_VolumetricFog::CRenderPass_VolumetricFog() : mFrameBuffer(CGraphicsUtil::BuildEmptyFrameBuffer()) {}

CRenderPass_VolumetricFog::~CRenderPass_VolumetricFog() {}

static inline void UpdateDepthFxMaterial(CMaterialInstanceData& material, const CCameraSceneNode& camera,
                                         const SVolumetricFogDynamicData& dynamicData,
                                         const rstl::ncrc_ptr< CGraphicsTextureToken >& volume) {
  if (auto* data = static_cast< CVolumetricFogMaterialData* >(material.ComplexData(kMDI_VOLF))) {
    data->SetParams(camera.GetProjectionState().mNear, camera.GetProjectionState().mFar, dynamicData.mDistance);
    data->SetTexture(volume);
  }
}

bool CRenderPass_VolumetricFog::Generate(CGraphicsDeviceContext& context, const CCameraSceneNode& camera,
                                         const CSceneRenderContext& renderContext,
                                         const SVolumetricFogDynamicData& dynamicData,
                                         const SVolumetricFogRegionData& regions, const TTexture& attenuation) {
  if (!Initialize(renderContext)) {
    return false;
  }

  CTransform4f worldToProbes(CTransform4f::skIdentity);
  TTexture probes;
  if (!dynamicData.mIgnoreProbes && renderContext.mBakedLighting != nullptr) {
    const CBakedLightingProbeTexture* texture = renderContext.mBakedLighting->GetBakedLightingProbeTexture();
    if (texture != nullptr && texture->HasValidData()) {
      worldToProbes = texture->GetWorldToTextureSpace();
      probes = texture->GetProbeAmbientTexture();
    }
  }
  if (probes.get() == nullptr) {
    probes = CGraphicsUtilCache::Get()->GetDefaultFogProbeLightingTextureVolume();
  }

  if (auto* data = static_cast< TGenerateParamsData* >(mParamsMaterial->ComplexData(kMDI_XCH0))) {
    SGenerateParams& params = data->Get();
    const SProjectionState& projection = camera.GetProjectionState();
    params.mNear = projection.mNear;
    params.mHalfWidth = (projection.mRight - projection.mLeft) * 0.5f / projection.mNear;
    params.mHalfHeight = (projection.mTop - projection.mBottom) * 0.5f / projection.mNear;
    params.mDistance = dynamicData.mDistance;
    params.x10_ = dynamicData.x4_;
    params.x14_ = dynamicData.x8_;
    params.x18_ = dynamicData.xc_;
    params.mDensity = dynamicData.mDensity;
    params.mFadeScale = dynamicData.mFadeScale;
    params.mFadeOffset = dynamicData.mFadeOffset;
    params.x28_ = dynamicData.x20_;
    params.x2c_ = dynamicData.x24_;
    params.mWindOffset = dynamicData.mWind * -dynamicData.mTime;
    params.x3c_ = dynamicData.x28_;
    params.mWidth = mVolume->GetWidth();
    params.mHeight = mVolume->GetHeight();
    params.mDepth = mVolume->GetDepthRange().mCount;
    params.mColor = dynamicData.mColor;
    params.mLightColor = dynamicData.mLightColor;
    params.mCameraToWorld = camera.GetCameraToWorld();
    params.mWorldToProbes = worldToProbes;
  }

  uint count = 0;
  auto* paramsData = static_cast< TRegionParamsData* >(mCellsMaterial->ComplexData(kMDI_XCH1));
  if (paramsData != nullptr) {
    if (auto* valuesData = static_cast< CRegionValuesData* >(mCellsMaterial->ComplexData(kMDI_REFP))) {
      paramsData->Get().clear();
      valuesData->Get().clear();
      const uint numRegions = uint(regions.mOrder.size());
      for (uint i = 0; i < numRegions; ++i) {
        const uint handle = regions.mOrder[i];
        if (handle == SVolumetricFogRegionData::kNoRegion) {
          break;
        }
        if (!regions.mActive[handle] ||
            !renderContext.mQuery->BoxCheck(regions.mBounds[handle], regions.mGroupIds[handle]) ||
            count >= skMaxRegions) {
          continue;
        }

        const SVolumetricFogRegionParams& region = regions.mParams[handle];
        mCellsMaterial->BindTextureData(skDensityMapIds[count], region.mDensityMap);
        const bool isFirst = region.mPriority == 0.f;
        const CColor4f color = region.mColor.valid() ? *region.mColor
                               : isFirst            ? dynamicData.mLightColor
                                                    : CColor4f(0.f, 0.f, 0.f, 1.f);
        const float value = region.x70_.valid() ? *region.x70_ : isFirst ? dynamicData.x28_ : 0.f;

        NMaterialFeatures::SFogDensityRegionParams params;
        params.mTransform = region.mTransform;
        params.x30_ = CVector4f(region.mScale.GetX(), region.mScale.GetY(), region.mScale.GetZ(), region.mPriority);
        params.x40_ = CVector4f(region.x3c_.GetX(), region.x3c_.GetY(), region.x3c_.GetZ(), value);
        params.x50_ = CVector4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
        paramsData->Get().push_back(params);
        valuesData->Get().push_back(region.x58_);
        ++count;
      }
    }
  }

  mCellsMaterial->BindTextureData(kMDI_TCH0, probes);
  mCellsMaterial->BindTextureData(kMDI_REFV, attenuation);
  {
    CMaterialInstance material;
    material.Append(mParamsMaterial.get());
    material.Append(mCellsMaterial.get());

    const CGraphicsState state = context.GetBoundState();
    CGraphicsFrameBufferToken* const frameBuffer = context.GetBoundFrameBuffer();
    mFrameBuffer->ReplaceAttachments(mCells, TTexture());
    CRender2D::BindState(context, kBM_Opaque);
    CRender2D::DrawFullTarget_Untransformed_PositionOnly(context, *mFrameBuffer, material);
    context.InsertBarrier(kBT_WaitFor0);
    mFrameBuffer->ClearAttachments();
    context.BindExplicitState(state);
    if (frameBuffer != nullptr) {
      context.BindFrameBuffer(*frameBuffer);
    }
  }
  mCellsMaterial->BindTextureData(kMDI_TCH0, TTexture());
  mCellsMaterial->BindTextureData(kMDI_REFV, TTexture());
  for (uint i = 0; i < count; ++i) {
    mCellsMaterial->BindTextureData(skDensityMapIds[i], TTexture());
  }

  // The vertex shader adds the cells up, once for each column.
  const CScopedRasterizerDiscard discard(context);
  context.ClearBoundVertexBuffer();
  {
    CMaterialInstance material;
    material.Append(mParamsMaterial.get());
    material.Append(mVolumeMaterial.get());
    SMaterialDrawInfo info(kMT_Invalid, kMP_Invalid, nullptr, 0, 0);
    if (const CMaterial* applied = CMaterialExec::ApplyMaterial(context, material, info)) {
      const CVector3i size = CVector3i::FromXYZ(int(mVolume->GetWidth()), int(mVolume->GetHeight()), 1);
      context.DrawPrimitives(EPrimitive(0), 0, uint(size.GetX() * size.GetY() * size.GetZ()));
      context.InsertBarrier(kBT_WaitFor1);
      applied->DetachMaterial(context, info);
    }
  }

  UpdateDepthFxMaterial(*mDepthFxMaterial, camera, dynamicData, mVolume);
  UpdateDepthFxMaterial(*mAdditiveDepthFxMaterial, camera, dynamicData, mVolume);
  return true;
}

bool CRenderPass_VolumetricFog::Initialize(const CSceneRenderContext& renderContext) {
  const uint viewportWidth = uint(renderContext.mViewport.GetWidth());
  const uint viewportHeight = uint(renderContext.mViewport.GetHeight());
  const uint width = rstl::max_val(4u, ((viewportWidth + (skPixelsPerCell - 1)) / skPixelsPerCell) & ~3u);
  const CVector3i size = CVector3i::FromXYZ(
      int(width), int((viewportHeight + (skPixelsPerCell - 1)) / skPixelsPerCell), int(skDepth));
  if (mCells.get() != nullptr && mVolume.get() != nullptr && !(mVolume->GetDimensions3D() != size)) {
    return true;
  }

  if (mCellsTarget.get() == nullptr || mVolumeTarget.get() == nullptr || x40_.get() == nullptr) {
    NRenderTargets::get_volumetric_fog_textures(mCellsTarget, mVolumeTarget, x40_);
  }
  if (mCellsTarget.get() == nullptr || mVolumeTarget.get() == nullptr || x40_.get() == nullptr) {
    return false;
  }
  mCellsTarget->InitializeScaledTexture(SScalableTextureDim(uint(size.GetX() * 8), uint(size.GetY() * 8), 1, 1),
                                        &mCells);
  mVolumeTarget->InitializeScaledTexture(
      SScalableTextureDim(uint(size.GetX()), uint(size.GetY()), uint(size.GetZ()), 1), &mVolume);

  if (mParamsMaterial.get() == nullptr) {
    mParamsMaterial = rstl::single_ptr< CMaterialInstanceData >(
        NEW TGenerateParamsMaterial(skUnknownMaterialId, TMaterialFlags(), kMDI_XCH0, SGenerateParams()));
  }

  if (mCellsMaterial.get() == nullptr) {
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(kMDI_SHID, 0)
        .AddTextureRaw(kMDI_TCH0, TTexture())
        .AddTextureRaw(kMDI_TCH2, TTexture())
        .AddTextureRaw(kMDI_REFV, TTexture())
        .AddTextureRaw(kMDI_TCH4, TTexture())
        .AddTextureRaw(kMDI_TCH5, TTexture())
        .AddTextureRaw(kMDI_FOGR, TTexture())
        .AddTextureRaw(kMDI_TCH3, TTexture())
        .AddTextureRaw(kMDI_SPCT, TTexture())
        .AddTextureRaw(kMDI_LIBD, TTexture())
        .AddTextureRaw(kMDI_LIBS, TTexture())
        .AddTextureRaw(kMDI_REFS, TTexture())
        .EmplaceComplexData< TRegionParamsData >(
            kMDI_XCH1, TRegionParams(skMaxRegions, NMaterialFeatures::SFogDensityRegionParams()))
        .EmplaceComplexData< CRegionValuesData >(kMDI_REFP);
    mCellsMaterial = builder.Finalize(NMaterialVolumetricFog_Generate::get_function_desc().mTypeId, TMaterialFlags());
  }
  mCellsMaterial->BindTextureData(kMDI_TCH2, x40_);

  if (mVolumeMaterial.get() == nullptr) {
    CMaterialInstanceDataBuilder builder;
    builder.AddInt(kMDI_SHID, 1).AddTextureRaw(kMDI_TCH0, TTexture()).AddTextureRaw(kMDI_TCH1, TTexture());
    mVolumeMaterial = builder.Finalize(NMaterialVolumetricFog_Generate::get_function_desc().mTypeId, TMaterialFlags());
  }
  mVolumeMaterial->BindTextureData(kMDI_TCH0, mCells);
  mVolumeMaterial->BindTextureData(kMDI_TCH1, mVolume);

  if (mRenderMaterial.get() == nullptr) {
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(kMDI_TCH0, TTexture())
        .AddTextureRaw(kMDI_TCH1, TTexture())
        .AddColor(kMDI_CCH0, CColor4f(0.f, 0.f, 0.f, 0.f));
    mRenderMaterial = builder.Finalize(NMaterialVolumetricFog_Render::get_function_desc().mTypeId, TMaterialFlags());
  }
  mRenderMaterial->BindTextureData(kMDI_TCH1, mVolume);

  mDepthFxMaterial = rstl::single_ptr< CMaterialInstanceData >(
      NEW TDepthFxMaterial(skUnknownMaterialId, TMaterialFlags(), kMDI_VOLF, 0.f, 0.f, 0.f, 1.f, mVolume));
  mAdditiveDepthFxMaterial = rstl::single_ptr< CMaterialInstanceData >(
      NEW TDepthFxMaterial(skUnknownMaterialId, TMaterialFlags(), kMDI_VOLF, 0.f, 0.f, 0.f, 0.f, mVolume));

  return mCellsMaterial.get() != nullptr && mVolumeMaterial.get() != nullptr && mRenderMaterial.get() != nullptr &&
         mDepthFxMaterial.get() != nullptr && mAdditiveDepthFxMaterial.get() != nullptr;
}

bool CRenderPass_VolumetricFog::Render(CGraphicsDeviceContext& context, const CCameraSceneNode& camera,
                                       const TTexture& depth, const SVolumetricFogDynamicData& dynamicData) {
  if (mVolume.get() == nullptr || depth.get() == nullptr) {
    return false;
  }
  const SProjectionState& projection = camera.GetProjectionState();
  mRenderMaterial->BindTextureData(kMDI_TCH0, depth);
  mRenderMaterial->BindColorData(kMDI_CCH0, CColor4f(projection.mNear, projection.mFar, dynamicData.mDistance, 0.f));
  CRender2D::BindStateWithBlendMode(context, SBlendModeState(kBE_Add, kBF_One, kBF_SourceAlpha, kBE_Add, kBF_Zero,
                                                             kBF_One, STargetBlendMode::skDefaultConstantColor));
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *mRenderMaterial);
  mRenderMaterial->BindTextureData(kMDI_TCH0, TTexture());
  return true;
}

const CMaterialInstanceData* CRenderPass_VolumetricFog::GetDepthFxMtrl() const { return mDepthFxMaterial.get(); }

const CMaterialInstanceData* CRenderPass_VolumetricFog::GetAdditiveDepthFxMtrl() const {
  return mAdditiveDepthFxMaterial.get();
}
