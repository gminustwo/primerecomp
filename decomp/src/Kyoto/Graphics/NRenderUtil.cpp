#include "Kyoto/Graphics/NRenderUtil.hpp"

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/NVariableRateShading.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

NRenderUtil::CScopedContextOverride::CScopedContextOverride(CSceneRenderContext& context,
                                                            const CMaterialInstanceData* data, EOverrideMode mode)
: mContext(context), mPrevious(context.mMaterialInstance) {
  switch (mode) {
  case kOM_After:
    mInstance.Append(mPrevious);
    mInstance.Append(data);
    break;
  case kOM_Before:
    mInstance.Append(data);
    mInstance.Append(mPrevious);
    break;
  case kOM_Replace:
    mInstance.Append(data);
    break;
  }
  mContext.mMaterialInstance = &mInstance;
}

NRenderUtil::CScopedContextOverride::CScopedContextOverride(CSceneRenderContext& context,
                                                            std::initializer_list< const CMaterialInstanceData* > data,
                                                            EOverrideMode mode)
: mContext(context), mPrevious(context.mMaterialInstance) {
  typedef const CMaterialInstanceData* const* TIterator;
  switch (mode) {
  case kOM_After:
    mInstance.Append(mPrevious);
    for (TIterator it = data.begin(); it != data.end(); ++it) {
      mInstance.Append(*it);
    }
    break;
  case kOM_Before:
    for (TIterator it = data.begin(); it != data.end(); ++it) {
      mInstance.Append(*it);
    }
    mInstance.Append(mPrevious);
    break;
  case kOM_Replace:
    for (TIterator it = data.begin(); it != data.end(); ++it) {
      mInstance.Append(*it);
    }
    break;
  }
  mContext.mMaterialInstance = &mInstance;
}

NRenderUtil::CScopedContextOverride::CScopedContextOverride(CSceneRenderContext& context,
                                                            const rstl::auto_ptr< CMaterialInstanceData >& data,
                                                            EOverrideMode mode)
: CScopedContextOverride(context, data.get(), mode) {
  mOwned = data;
}

NRenderUtil::CScopedContextOverride::CScopedContextOverride(CSceneRenderContext& context,
                                                            const CMaterialInstance* instance, EOverrideMode mode)
: mContext(context), mPrevious(context.mMaterialInstance) {
  switch (mode) {
  case kOM_After:
    mInstance.Append(mPrevious);
    mInstance.Append(instance);
    break;
  case kOM_Before:
    mInstance.Append(instance);
    mInstance.Append(mPrevious);
    break;
  case kOM_Replace:
    mInstance.Append(instance);
    break;
  }
  mContext.mMaterialInstance = &mInstance;
}

NRenderUtil::CScopedContextOverride::~CScopedContextOverride() { mContext.mMaterialInstance = mPrevious; }

const CMaterialInstance* NRenderUtil::CScopedContextOverride::GetInstance() const { return &mInstance; }

NRenderUtil::CScopedContextFallback::CScopedContextFallback(CSceneRenderContext& context,
                                                            const CMaterialInstance* instance)
: mContext(context), mPrevious(context.mFallbackMaterialInstance) {
  context.mFallbackMaterialInstance = instance;
}

NRenderUtil::CScopedContextFallback::~CScopedContextFallback() { mContext.mFallbackMaterialInstance = mPrevious; }

NRenderUtil::CScopedLightBufferContextOverride::CScopedLightBufferContextOverride(
    CSceneRenderContext& context, const NLightBuffer::STextures& textures)
: mData(BuildMtrlInstance(textures)), mOverride(context, mData.get(), CScopedContextOverride::kOM_Before) {}

NRenderUtil::CScopedLightBufferContextOverride::~CScopedLightBufferContextOverride() {}

rstl::single_ptr< CMaterialInstanceData >
NRenderUtil::CScopedLightBufferContextOverride::BuildMtrlInstance(const NLightBuffer::STextures& textures) {
  CMaterialInstanceDataBuilder builder;
  builder.AddTextureRaw(kMDI_LIBD, textures.mDiffuse).AddTextureRaw(kMDI_LIBS, textures.mSpecular);
  return builder.Finalize(skUnknownMaterialId, TMaterialFlags());
}

NRenderUtil::CScopedMaterialInstanceOverride::CScopedMaterialInstanceOverride(const CMaterialInstanceData* material,
                                                                              CMaterialData* data)
: mData(rstl::auto_ptr< CMaterialData >(data, false)) {
  mMerged.Append(material);
  mMerged.Append(&mData);
}

NRenderUtil::CScopedMaterialInstanceOverride::~CScopedMaterialInstanceOverride() {}

CMaterialInstance& NRenderUtil::CScopedMaterialInstanceOverride::MergedMtrlInst() { return mMerged; }

const CMaterialInstance& NRenderUtil::CScopedMaterialInstanceOverride::GetMergedMtrlInst() const { return mMerged; }

float NRenderUtil::GetMaxAxisScale(const CTransform4f& xf) {
  const CVector3f scale = xf.ExtractAxisScale();
  const float xy = scale.GetY() < scale.GetX() ? scale.GetX() : scale.GetY();
  return scale.GetZ() < xy ? xy : scale.GetZ();
}

CMatrix4f NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(CGraphicsDeviceContext& context) {
  const CVector2f* range = context.GetDepthRanges();
  return context.TransformCache().GetClipToView() *
         CGraphicsMath::BuildDepthRangeMatrixInverse(range->GetX(), range->GetY());
}

CVector2f NRenderUtil::BuildZReconstructionParams(const CMatrix4f& inverseProjection) {
  return CVector2f(-inverseProjection.Get(3, 2), -inverseProjection.Get(3, 3));
}

void NRenderUtil::SetBackCullState(CGraphicsDeviceContext& context) {
  CGraphicsState state;
  state.SetCullMode(kCM_Back);
  context.BindState(state);
}

NRenderUtil::CScopedFrameBufferCopyOverride::CScopedFrameBufferCopyOverride(CSceneRenderContext& context, float unknown)
: mColor(kMDI_CBUF, CGraphicsUtilCache::Get()->GetErrorTexture(),
         STextureUsageInfo(0, ETextureFilter(1), kTW_Wrap, kTB_None))
, mDepth(kMDI_ZBUF, CGraphicsUtilCache::Get()->GetDefaultDepthTexture(),
         STextureUsageInfo(0, ETextureFilter(0), kTW_Wrap, kTB_None))
, mSize(EMaterialDataId(0x2d), CColor4f(1.0f, 1.0f, 1.0f, unknown))
, mData(skUnknownMaterialId, TMaterialFlags(), rstl::memory_array< rstl::auto_ptr< const CMaterialData > >()) {
  mData.AddMaterialData(rstl::auto_ptr< const CMaterialData >(&mColor, false));
  mData.AddMaterialData(rstl::auto_ptr< const CMaterialData >(&mDepth, false));
  mData.AddMaterialData(rstl::auto_ptr< const CMaterialData >(&mSize, false));
  mOverride.emplace(context, &mData, CScopedContextOverride::kOM_Before);
}

NRenderUtil::CScopedFrameBufferCopyOverride::~CScopedFrameBufferCopyOverride() {}

void NRenderUtil::CScopedFrameBufferCopyOverride::ChangeData(const CVector2i& size,
                                                             const rstl::ncrc_ptr< CGraphicsTextureToken >& color,
                                                             const rstl::ncrc_ptr< CGraphicsTextureToken >& depth) {
  if (color) {
    mColor.SetTexture(color);
  }
  if (depth) {
    mDepth.SetTexture(depth);
  }
  CColor4f& data = mSize.Color();
  data.SetBlue(color ? float(color->GetMipLevelRange().mCount) : 1.0f);
  data.SetRed(float(size.GetX()));
  data.SetGreen(float(size.GetY()));
}

NRenderUtil::CScopedFrameBufferBinding::CScopedFrameBufferBinding(CGraphicsDeviceContext& context,
                                                                  CGraphicsFrameBufferToken& frameBuffer)
: mContext(context), mPrevious(context.GetBoundFrameBuffer()) {
  mContext.BindFrameBuffer(frameBuffer);
}

NRenderUtil::CScopedFrameBufferBinding::~CScopedFrameBufferBinding() {
  if (mPrevious != nullptr) {
    mContext.BindFrameBuffer(*mPrevious);
  } else {
    mContext.UnBindFrameBuffer();
  }
}

NRenderUtil::CScopedGraphicsStateOverride::CScopedGraphicsStateOverride(CGraphicsDeviceContext& context,
                                                                        const CGraphicsState& state, EBindMode mode)
: mContext(context), mPrevious(context.GetBoundState()) {
  switch (mode) {
  case kBM_State:
    mContext.BindState(state);
    break;
  case kBM_ExplicitState:
    mContext.BindExplicitState(state);
    break;
  }
}

NRenderUtil::CScopedGraphicsStateOverride::~CScopedGraphicsStateOverride() { mContext.BindExplicitState(mPrevious); }

namespace {
typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

// The names are guesses.
class COpaqueColorCopy : public NRenderUtil::IOpaqueColorCopy {
public:
  inline COpaqueColorCopy()
  : mUnused(SScalableTextureDesc::RenderTarget()), mTextures(SScalableTextureDesc::RenderTarget()) {}

  CScalableRenderTargetTexture mUnused;
  CScalableRenderTargetTexture mTextures;
  TTexture mCopy;
  rstl::reserved_vector< TTexture, 16 > mMips; // of the copy
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
};
CHECK_SIZEOF(COpaqueColorCopy, 0x628);
} // namespace

void NRenderUtil::copy_opaque_depth_buffer_for_context(CGraphicsDeviceContext& context,
                                                       CSceneRenderContext& renderContext,
                                                       const CGraphicsFrameBufferToken& frameBuffer,
                                                       NVariableRateShading::SData* shading,
                                                       CScalableRenderTargetTexture& copy,
                                                       CScopedFrameBufferCopyOverride* override) {
  const NSceneRenderContext::TFlags flags = renderContext.mBins.GetFlags();
  if (!flags.Has(NSceneRenderContext::kF_0) && !flags.Has(NSceneRenderContext::kF_ReadsDepth)) {
    return;
  }
  CVector2i size = frameBuffer.GetViewportDimensions();
  const TTexture depth = frameBuffer.GetDepthAttachment();
  const ETextureFormat format = depth->GetFormat();
  if (!copy.IsInitialized() || depth->GetFormat() != format) {
    copy.InitializeMaximumTexture(SScalableTextureDim(1600, 900, 1, 1), format);
  }
  if (shading != nullptr && NVariableRateShading::is_vrs_buffer(frameBuffer)) {
    size = NVariableRateShading::get_effective_resolution(frameBuffer);
    TTexture texture;
    copy.InitializeScaledTexture(SScalableTextureDim(size.GetX(), size.GetY(), 1, 1), &texture);
    NVariableRateShading::resolve_depth_full_res(*shading, context, &texture);
    renderContext.mBuffers.x30_ = texture;
  } else if (frameBuffer.CanDepthBeUsedAsTextureWhileBoundAsTarget()) {
    renderContext.mBuffers.x10_ = depth;
    renderContext.mBuffers.x30_ = depth;
  } else {
    context.InsertBarrier(kBT_WaitFor1);
    TTexture texture;
    copy.InitializeScaledTexture(SScalableTextureDim(size.GetX(), size.GetY(), 1, 1), &texture);
    context.CopyTexture(*depth, 0, 0, *texture, 0, 0);
    renderContext.mBuffers.x10_ = depth;
    renderContext.mBuffers.x30_ = texture;
  }
  if (override != nullptr) {
    override->ChangeData(size, renderContext.mBuffers.mColorCopy, renderContext.mBuffers.x30_);
  }
}

namespace NTextureUtil {
bool size_and_format_match_2D(const CGraphicsTextureToken& texture, ETextureFormat format, uint width, uint height);
}

void NRenderUtil::copy_opaque_color_buffer_for_context(CGraphicsDeviceContext& context,
                                                       CSceneRenderContext& renderContext,
                                                       const CGraphicsFrameBufferToken& frameBuffer,
                                                       rstl::single_ptr< IOpaqueColorCopy >& copy,
                                                       NVariableRateShading::SData* shading,
                                                       TOpaqueColorBufferCopyFlags flags,
                                                       CScopedFrameBufferCopyOverride* override) {
  if (copy.get() == nullptr) {
    copy.reset(NEW COpaqueColorCopy());
  }
  COpaqueColorCopy& own = static_cast< COpaqueColorCopy& >(*copy);
  if (!renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_ReadsColor)) {
    return;
  }
  CGraphicsFrameBufferToken* const bound = context.GetBoundFrameBuffer();
  const CGraphicsTransformCache transforms(context.TransformCache());
  const TTexture color = frameBuffer.GetColorAttachment(0);
  uint width = frameBuffer.GetWidth();
  uint height = frameBuffer.GetHeight();
  const ETextureFormat format = color->GetFormat();
  context.InsertBarrier(kBT_WaitFor1);

  TTexture source;
  if (shading != nullptr && NVariableRateShading::is_vrs_buffer(frameBuffer)) {
    const CVector2i size = NVariableRateShading::get_effective_resolution(frameBuffer);
    width = size.GetX() / 2;
    height = size.GetY() / 2;
    if (!source || !NTextureUtil::size_and_format_match_2D(*source, format, width, height)) {
      source = CGraphicsUtil::BuildTextureForRenderTarget(width, height, format);
    }
    NVariableRateShading::resolve_color_quarter_res(*shading, context, &source);
  } else {
    source = color;
    if (flags.Has(kOCF_Half)) {
      width = rstl::max_val(width >> 1, 1u);
      height = rstl::max_val(height >> 1, 1u);
    }
  }

  if (!own.mTextures.IsInitialized() || own.mTextures.GetFormat() != format) {
    const uint most = CMath::CeilingPowerOfTwo(1600u);
    const uint high = CMath::CeilingPowerOfTwo(900u);
    own.mTextures.InitializeMaximumTexture(
        SScalableTextureDim(most, high, 1, CGraphicsMath::CalcMipCount(rstl::max_val(most, high))), format);
  }
  uint mips = 1;
  if (flags.Has(kOCF_Mips)) {
    width = CMath::CeilingPowerOfTwo(rstl::max_val(width, 1u));
    height = CMath::CeilingPowerOfTwo(rstl::max_val(height, 1u));
    mips = CGraphicsMath::CalcMipCount(rstl::max_val(width, height));
  }
  if (!own.mFrameBuffer) {
    own.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  }
  if (own.mMaterial.get() == nullptr) {
    own.mMaterial = NMaterialSimpleTexture::build_texture_sample_untransformed_instance(TTexture());
  }
  const SScalableTextureDim dim(width, height, 1, mips);
  own.mMips.resize(mips, TTexture());
  own.mTextures.InitializeScaledTextureWithMipChain(dim, &own.mCopy,
                                                    rstl::memory_array< TTexture >(own.mMips.data(), own.mMips.size()));
  own.mFrameBuffer->ReplaceAttachments(own.mMips[0], TTexture());

  CMaterialInstanceData& material = *own.mMaterial;
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::SetupTransforms(context.TransformCache());
  material.BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), source);
  own.mFrameBuffer->ReplaceAttachments(own.mMips[0], TTexture());
  CRender2D::DrawFullTarget_Untransformed(context, *own.mFrameBuffer, material);
  context.InsertBarrier(kBT_WaitFor1);
  for (uint i = 1; i < uint(own.mMips.size()); ++i) {
    material.BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), own.mMips[i - 1]);
    own.mFrameBuffer->ReplaceAttachments(own.mMips[i], TTexture());
    CRender2D::DrawFullTarget_Untransformed(context, *own.mFrameBuffer, material);
    context.InsertBarrier(kBT_WaitFor1);
  }

  if (bound != nullptr) {
    context.BindFrameBuffer(*bound);
  }
  context.TransformCache() = transforms;
  context.TransformCache().MarkChanged();
  renderContext.mBuffers.x0_ = source;
  renderContext.mBuffers.mColorCopy = own.mCopy;
  if (override != nullptr) {
    override->ChangeData(source->GetDimensions2D(), renderContext.mBuffers.mColorCopy, renderContext.mBuffers.x30_);
  }
}

CGraphicsTextureToken* NRenderUtil::get_smallest_color_copy_mip(const IOpaqueColorCopy& copy) {
  const COpaqueColorCopy& own = static_cast< const COpaqueColorCopy& >(copy);
  return own.mMips.empty() ? nullptr : own.mMips[own.mMips.size() - 1].get();
}

ETextureFormat
NRenderUtil::convert_hdr_content_format_to_texture_format(NRenderDebugDefaults::EHdrContentFormat format) {
  switch (format) {
  case NRenderDebugDefaults::kHCF_0:
    return ETextureFormat(0x1e);
  case NRenderDebugDefaults::kHCF_1:
  default:
    return ETextureFormat(0xe);
  }
}

void NRenderUtil::stall_gpu_for_time(CGraphicsDeviceContext& context, const CVector2i& size, uint milliseconds) {
  const NHardwareContext::SClockRates& rates = CGraphicsServerDevice::GetHardwareClockRates();
  if (rates.mGraphics == 0) {
    return;
  }
  // How often a buffer of 1280 by 720 is cleared in a millisecond at 768 MHz.
  float clears = 0.0f;
  switch (CGraphicsServerDevice::GetHardwareMode()) {
  case NHardwareContext::kM_Handheld:
    clears = 8.5f;
    break;
  case NHardwareContext::kM_Console:
    clears = 19.75f;
    break;
  default:
    break;
  }
  const uint area = size.GetX() * size.GetY();
  uint count = uint(__builtin_floorf((float(rates.mGraphics) / 768.0f) *
                                     ((921600.0f / float(area)) * (clears * float(milliseconds)))));
  for (; count != 0; --count) {
    context.ClearTarget(CClearTargets(1 << kCT_Depth));
  }
}
