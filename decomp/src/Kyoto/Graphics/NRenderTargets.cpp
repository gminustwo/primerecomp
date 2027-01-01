#include "Kyoto/Graphics/NRenderTargets.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CGraphicsContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"

namespace NRenderTargets {

// What the frames are drawn in. The names of the fields are guesses.
class CRenderTargetData {
public:
  typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;
  typedef rstl::ncrc_ptr< CScalableRenderTargetTexture > TScalableTexture;

  CRenderTargetData(const TFrameBuffer& main, const CVector2i& contentSize);

  void SetHardwareMode(NHardwareContext::EMode mode);
  const TFrameBuffer* GetMainFrameBufferPtr() const;
  const TFrameBuffer* GetContentFrameBufferPtr() const;
  void GetVolumetricFogTextures(TScalableTexture& cells, TScalableTexture& volume,
                                rstl::ncrc_ptr< CGraphicsTextureToken >& noise);

private:
  TFrameBuffer mMain;
  TFrameBuffer mHandheldContent; // smaller than the screen
  TFrameBuffer mContent;         // one of the two above
  TScalableTexture mFogCells;
  TScalableTexture mFogVolume;
  rstl::ncrc_ptr< CGraphicsTextureToken > mFogNoise;
};
CHECK_SIZEOF(CRenderTargetData, 0x60);

static rstl::optional_object< CRenderTargetData > sData;
static int sRefCount;

void initialize(const CGraphicsContext_NVN& context) {
  sData.emplace(rstl::ncrc_ptr< CGraphicsFrameBufferToken >(context.GetFrameBuffer()),
                context.GetHandheldResolution().mContent);
  initialize_render_target_allocator();
}

void shutdown() {
  shutdown_render_target_allocator();
  sData.clear();
}

void add_ref(const CGraphicsContext_NVN& context) {
  if (sRefCount == 0) {
    initialize(context);
  }
  ++sRefCount;
}

void dec_ref(const CGraphicsContext_NVN&) {
  if (--sRefCount == 0) {
    shutdown();
  }
}

void set_hardware_mode(const CGraphicsContext_NVN& context, CGraphicsDevice_NVN& device, NHardwareContext::EMode mode) {
  sData->SetHardwareMode(mode);
  const SGraphicsContextResolution resolution = context.GetResolutionForMode(mode);
  CGraphicsFrameBufferToken_NVN& main = static_cast< CGraphicsFrameBufferToken_NVN& >(**sData->GetMainFrameBufferPtr());
  CGraphicsFrameBufferToken_NVN& content =
      static_cast< CGraphicsFrameBufferToken_NVN& >(**sData->GetContentFrameBufferPtr());
  main.ResizeWithExistingAllocations(device, resolution.mFull.GetX(), resolution.mFull.GetY());
  content.ResizeWithExistingAllocations(device, resolution.mContent.GetX(), resolution.mContent.GetY());
}

rstl::ncrc_ptr< CGraphicsFrameBufferToken > get_main_frame_buffer() { return *sData->GetMainFrameBufferPtr(); }

rstl::ncrc_ptr< CGraphicsFrameBufferToken > get_content_frame_buffer() { return *sData->GetContentFrameBufferPtr(); }

void get_volumetric_fog_textures(rstl::ncrc_ptr< CScalableRenderTargetTexture >& cells,
                                 rstl::ncrc_ptr< CScalableRenderTargetTexture >& volume,
                                 rstl::ncrc_ptr< CGraphicsTextureToken >& noise) {
  sData->GetVolumetricFogTextures(cells, volume, noise);
}

void generate_perlin_noise(uint width, uint height, uint depth, float scale, rstl::memory_array< uchar > out) {
  for (uint z = 0; z < depth; ++z) {
    for (uint y = 0; y < height; ++y) {
      for (uint x = 0; x < width; ++x) {
        const float noise =
            CMath::Noise3d(float(x) * scale * 4.0f / float(width), float(y) * scale * 4.0f / float(height),
                           float(z) * scale * 4.0f / float(depth), 4);
        out[x + width * (y + height * z)] = uchar(int(CMath::Clamp(0.0f, noise * 0.5f + 0.5f, 1.0f) * 255.0f));
      }
    }
  }
}

rstl::ncrc_ptr< CGraphicsTextureToken > build_perlin_3D_texture(uint width, uint height, uint depth) {
  SBuildTextureParams params(ETextureType(2), ETextureFormat(0), EMultiSample(0), width, height, depth, 1, 1, 0,
                             SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(1),
                                                                SBuildTextureSamplerParams::skDefaultBorder));
  params.mMips.resize(1, STextureMip());
  params.mMips[0].mSize = ulong(width) * height * depth;
  params.mMips[0].mData = rstl::auto_ptr< uchar >(static_cast< uchar* >(
      CMemory::Alloc(params.mMips[0].mSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8")));
  generate_perlin_noise(width, height, depth, 1.0f,
                        rstl::memory_array< uchar >(params.mMips[0].mData.get(), params.mMips[0].mSize));
  return CGraphicsUtil::BuildTexture(params);
}

CRenderTargetData::CRenderTargetData(const TFrameBuffer& main, const CVector2i& contentSize)
: mMain(main)
, mHandheldContent(CGraphicsUtil::BuildFrameBufferSimple(contentSize.GetX(), contentSize.GetY(),
                                                         main->GetColorAttachment(0)->GetFormat(),
                                                         main->GetDepthAttachment()->GetFormat()))
, mContent(mMain) {
  const SScalableTextureDesc cells = {ETextureType(1), kSTU_RenderTarget, ETextureFilter(1)};
  mFogCells = rstl::make_ncrc_ptr< CScalableRenderTargetTexture >(cells);
  const SScalableTextureDesc volume = {ETextureType(2), kSTU_Compute, ETextureFilter(1)};
  mFogVolume = rstl::make_ncrc_ptr< CScalableRenderTargetTexture >(volume);
  mFogCells->InitializeMaximumTexture(SScalableTextureDim(800, 456, 1, 1), ETextureFormat(14));
  mFogVolume->InitializeMaximumTexture(SScalableTextureDim(100, 57, 64, 1), ETextureFormat(14));
  mFogNoise = build_perlin_3D_texture(32, 32, 32);
}

void CRenderTargetData::SetHardwareMode(NHardwareContext::EMode mode) {
  switch (int(mode)) {
  case 0:
    mContent = mHandheldContent;
    break;
  case 1:
    mContent = mMain;
    break;
  }
}

const CRenderTargetData::TFrameBuffer* CRenderTargetData::GetMainFrameBufferPtr() const { return &mMain; }

const CRenderTargetData::TFrameBuffer* CRenderTargetData::GetContentFrameBufferPtr() const { return &mContent; }

void CRenderTargetData::GetVolumetricFogTextures(TScalableTexture& cells, TScalableTexture& volume,
                                                 rstl::ncrc_ptr< CGraphicsTextureToken >& noise) {
  cells = mFogCells;
  volume = mFogVolume;
  noise = mFogNoise;
}

} // namespace NRenderTargets
