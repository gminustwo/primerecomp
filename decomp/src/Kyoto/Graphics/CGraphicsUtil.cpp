#include "Kyoto/Graphics/CGraphicsUtil.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsStorageBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsTextureBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/NGraphicsColors.hpp"
#include "Kyoto/Graphics/NGraphicsFormatConversion.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/single_ptr.hpp"

typedef CGraphicsUtil::TTexture TTexture;
typedef CGraphicsUtil::TFrameBuffer TFrameBuffer;
typedef CGraphicsUtil::TVertexBuffer TVertexBuffer;
typedef CGraphicsUtil::TIndexBuffer TIndexBuffer;

// The names of the values are guesses.
static const ETextureFilter kFilterNearest = ETextureFilter(0);
static const ETextureFilter kFilterLinear = ETextureFilter(1);
static const ETextureWrap kWrapClamp = ETextureWrap(0);
static const ETextureWrap kWrapRepeat = ETextureWrap(1);
static const ETextureWrap kWrapBorder = ETextureWrap(4);
static const EMultiSample kNoMultiSample = EMultiSample(0);
static const uchar kAllMips = 0xff;
// What a texture is for: x30 of SBuildTextureParams.
static const uint kUsageRead = 1;
static const uint kUsageReadAndDraw = 3;

static const CColor4f kBlack(0.0f, 0.0f, 0.0f, 1.0f);
static const CColor4f kWhite(1.0f, 1.0f, 1.0f, 1.0f);

static inline SBuildTextureSamplerParams simple_sampler(ETextureFilter filter, ETextureWrap wrap) {
  return SBuildTextureSamplerParams::Simple(filter, wrap,
                                            SBuildTextureSamplerParams::skDefaultBorder);
}

SBuildTextureParams CGraphicsUtil::BuildTextureParamsForRenderTarget(uint width, uint height,
                                                                     ETextureFormat format) {
  return BuildTextureParamsForRenderTarget(width, height, format, kFilterLinear, kWrapClamp,
                                           SBuildTextureSamplerParams::skDefaultBorder);
}

SBuildTextureParams CGraphicsUtil::BuildTextureParamsForRenderTarget(uint width, uint height,
                                                                     ETextureFormat format,
                                                                     ETextureFilter filter,
                                                                     ETextureWrap wrap,
                                                                     ETextureBorder border) {
  return SBuildTextureParams(kTT_2D, format, kNoMultiSample, width, height, 1, kAllMips,
                             kUsageReadAndDraw, 0,
                             SBuildTextureSamplerParams::Simple(filter, wrap, border));
}

SBuildTextureParams CGraphicsUtil::BuildTextureParamsForMippedRenderTarget(
    uint width, uint height, uint mipCount, ETextureFormat format, ETextureFilter filter,
    ETextureWrap wrap, ETextureBorder border) {
  return SBuildTextureParams(kTT_2D, format, kNoMultiSample, width, height, 1, mipCount,
                             kUsageReadAndDraw, 0,
                             SBuildTextureSamplerParams::Simple(filter, wrap, border));
}

TTexture CGraphicsUtil::BuildUninitializedRenderTargetTexture(uint width, uint height) {
  return BuildTexture(SBuildTextureParams(kTT_2D, kTFmt_Rgba8Unorm, kNoMultiSample, width, height,
                                          1, kAllMips, kUsageReadAndDraw, 0,
                                          simple_sampler(kFilterLinear, kWrapRepeat)));
}

static TTexture build_solid_color_texture(const CColor4f& color, ETextureFormat format, uint width,
                                          uint height, uint usage) {
  SBuildTextureParams params(kTT_2D, format, kNoMultiSample, width, height, 1, kAllMips, usage, 0,
                             simple_sampler(kFilterNearest, kWrapRepeat));
  params.mMips.reserve(1);
  const uint count = width * height;
  const uint size = count * 4;
  rstl::auto_ptr< uchar > data(NEW uchar[size]);
  uchar* out = data.get();
  for (uint i = 0; i < count; ++i, out += 4) {
    out[0] = uchar(int(color.GetRed() * 255.0f));
    out[1] = uchar(int(color.GetGreen() * 255.0f));
    out[2] = uchar(int(color.GetBlue() * 255.0f));
    out[3] = uchar(int(color.GetAlpha() * 255.0f));
  }
  params.mMips.push_back(STextureMip(data, size));
  return CGraphicsUtil::BuildTexture(params);
}

TTexture CGraphicsUtil::BuildSolidColorTexture(const CColor4f& color, ETextureFormat format,
                                               uint width, uint height) {
  return build_solid_color_texture(color, format, width, height, kUsageRead);
}

TTexture CGraphicsUtil::BuildSolidColorRenderTargetTexture(const CColor4f& color, uint width,
                                                           uint height) {
  return build_solid_color_texture(color, kTFmt_Rgba8Unorm, width, height, kUsageReadAndDraw);
}

TTexture CGraphicsUtil::BuildCheckerTexture(uint width, uint height, uint cellSize,
                                            const CColor4i& odd, const CColor4i& even,
                                            ETextureFilter filter) {
  SBuildTextureParams params(kTT_2D, kTFmt_Rgba8Unorm, kNoMultiSample, width, height, 1, kAllMips,
                             kUsageRead, 0, simple_sampler(filter, kWrapRepeat));
  params.mMips.reserve(1);
  const uint size = width * height * 4;
  rstl::auto_ptr< uchar > data(NEW uchar[size]);
  uchar* out = data.get();
  for (uint y = 0; y < height; ++y) {
    for (uint x = 0; x < width; ++x, out += 4) {
      const CColor4i& color = ((x / cellSize + y / cellSize) & 1) != 0 ? odd : even;
      out[0] = color.GetRed();
      out[1] = color.GetGreen();
      out[2] = color.GetBlue();
      out[3] = color.GetAlpha();
    }
  }
  params.mMips.push_back(STextureMip(data, size));
  return BuildTexture(params);
}

TTexture CGraphicsUtil::BuildTexture(const SBuildTextureParams& params) {
  TTexture texture = CGraphicsTokenFactory::BuildTextureResourceToken();
  if (!CGraphicsServerDevice::BuildTextureResource(*texture, params)) {
    return TTexture();
  }
  return texture;
}

TTexture CGraphicsUtil::BuildTextureForReadCPU(uint width, uint height, ETextureFormat format) {
  return BuildTextureForReadCPU(width, height, format, kFilterLinear, kWrapClamp);
}

TTexture CGraphicsUtil::BuildTextureForReadCPU(uint width, uint height, ETextureFormat format,
                                               ETextureFilter filter, ETextureWrap wrap) {
  return BuildTexture(SBuildTextureParams(kTT_2D, format, kNoMultiSample, width, height, 1,
                                          kAllMips, kUsageReadAndDraw, 1,
                                          simple_sampler(filter, wrap)));
}

TTexture CGraphicsUtil::BuildTextureForRenderTarget(uint width, uint height,
                                                    ETextureFormat format) {
  return BuildTextureForRenderTarget(width, height, format, kFilterLinear, kWrapClamp,
                                     SBuildTextureSamplerParams::skDefaultBorder);
}

TTexture CGraphicsUtil::BuildTextureForRenderTarget(uint width, uint height, ETextureFormat format,
                                                    ETextureFilter filter, ETextureWrap wrap,
                                                    ETextureBorder border) {
  return BuildTexture(
      BuildTextureParamsForRenderTarget(width, height, format, filter, wrap, border));
}

TTexture CGraphicsUtil::BuildMultiSampleTextureForRenderTarget(uint width, uint height,
                                                               ETextureFormat format,
                                                               EMultiSample multiSample,
                                                               ETextureFilter filter,
                                                               ETextureWrap wrap) {
  return BuildTexture(SBuildTextureParams(kTT_2DMultiSample, format, multiSample, width, height, 1,
                                          kAllMips, kUsageReadAndDraw, 0,
                                          simple_sampler(filter, wrap)));
}

TTexture CGraphicsUtil::BuildTextureMipForRenderTarget(uint width, uint height, uchar mipCount,
                                                       ETextureFormat format) {
  return BuildTextureMipForRenderTarget(width, height, mipCount, format, kFilterLinear, kWrapClamp);
}

TTexture CGraphicsUtil::BuildTextureMipForRenderTarget(uint width, uint height, uchar mipCount,
                                                       ETextureFormat format, ETextureFilter filter,
                                                       ETextureWrap wrap) {
  return BuildTexture(SBuildTextureParams(kTT_2D, format, kNoMultiSample, width, height, 1,
                                          mipCount, kUsageReadAndDraw, 0,
                                          simple_sampler(filter, wrap)));
}

TTexture CGraphicsUtil::BuildCubeTextureForRenderTarget(uint width, uint height,
                                                        ETextureFormat format) {
  return BuildCubeTextureForRenderTarget(width, height, format, kFilterLinear, kWrapClamp);
}

TTexture CGraphicsUtil::BuildCubeTextureForRenderTarget(uint width, uint height,
                                                        ETextureFormat format,
                                                        ETextureFilter filter, ETextureWrap wrap) {
  return BuildTexture(SBuildTextureParams(kTT_Cube, format, kNoMultiSample, width, height, 6,
                                          kAllMips, kUsageReadAndDraw, 0,
                                          simple_sampler(filter, wrap)));
}

TTexture CGraphicsUtil::BuildCubeTextureMipForRenderTarget(uint width, uint height, uchar mipCount,
                                                           ETextureFormat format,
                                                           ETextureFilter filter,
                                                           ETextureWrap wrap) {
  return BuildTexture(SBuildTextureParams(kTT_Cube, format, kNoMultiSample, width, height, 6,
                                          mipCount, kUsageReadAndDraw, 0,
                                          simple_sampler(filter, wrap)));
}

TTexture CGraphicsUtil::BuildTextureArrayForRenderTarget(uint width, uint height, uint count,
                                                         ETextureFormat format) {
  return BuildTextureArrayForRenderTarget(width, height, count, format, kFilterLinear, kWrapClamp);
}

TTexture CGraphicsUtil::BuildTextureArrayForRenderTarget(uint width, uint height, uint count,
                                                         ETextureFormat format,
                                                         ETextureFilter filter, ETextureWrap wrap) {
  return BuildTexture(SBuildTextureParams(kTT_2DArray, format, kNoMultiSample, width, height, count,
                                          kAllMips, kUsageReadAndDraw, 0,
                                          simple_sampler(filter, wrap)));
}

TTexture CGraphicsUtil::BuildTextureFromBuffer(uint width, uint height, ETextureFormat format,
                                               ETextureFilter filter, ETextureWrap wrap,
                                               rstl::auto_ptr< uchar >& data, uint size) {
  SBuildTextureParams params(kTT_2D, format, kNoMultiSample, width, height, 1, kAllMips, kUsageRead,
                             0, simple_sampler(filter, wrap));
  params.mMips.reserve(1);
  params.mMips.push_back(STextureMip(data, size));
  return BuildTexture(params);
}

TTexture CGraphicsUtil::BuildTextureForCopy(const CGraphicsTextureToken& texture,
                                            ETextureFilter filter, ETextureWrap wrap) {
  return BuildTexture(SBuildTextureParams(texture.GetType(), texture.GetFormat(),
                                          texture.GetMultiSample(), texture.GetWidth(),
                                          texture.GetHeight(), texture.GetDepthRange().mCount,
                                          texture.GetMipLevelRange().mCount, kUsageReadAndDraw, 0,
                                          simple_sampler(filter, wrap)));
}

bool CGraphicsUtil::TexturesMatchForCopy(const CGraphicsTextureToken& a,
                                         const CGraphicsTextureToken& b) {
  return a.GetType() == b.GetType() && a.GetWidth() == b.GetWidth() &&
         a.GetHeight() == b.GetHeight() && a.GetFormat() == b.GetFormat();
}

rstl::rc_ptr< CGraphicsTextureSampler >
CGraphicsUtil::BuildTextureSampler(const SBuildTextureSamplerParams& params) {
  return CGraphicsServerDevice::BuildTextureSampler(params);
}

rstl::rc_ptr< CGraphicsTextureSampler >
CGraphicsUtil::BuildTextureSamplerOverride(const CGraphicsTextureToken& texture,
                                           const SBuildTextureSamplerParams& overrides) {
  return CGraphicsServerDevice::BuildTextureSamplerOverride(overrides, texture);
}

rstl::rc_ptr< CGraphicsTextureSampler >
CGraphicsUtil::BuildTextureSamplerOverride(const CGraphicsTextureToken& texture,
                                           ETextureFilter filter, ETextureWrap wrap) {
  return BuildTextureSamplerOverride(texture, filter, wrap, wrap, wrap);
}

rstl::rc_ptr< CGraphicsTextureSampler >
CGraphicsUtil::BuildTextureSamplerOverride(const CGraphicsTextureToken& texture,
                                           ETextureFilter filter, ETextureWrap wrapU,
                                           ETextureWrap wrapV, ETextureWrap wrapW) {
  return CGraphicsServerDevice::BuildTextureSamplerOverride(
      SBuildTextureSamplerParams::Simple(filter, wrapU, wrapV, wrapW,
                                         SBuildTextureSamplerParams::skDefaultBorder),
      texture);
}

rstl::ncrc_ptr< CGraphicsTextureBufferToken >
CGraphicsUtil::BuildTextureBuffer(const SBuildTextureBufferParams& params) {
  rstl::ncrc_ptr< CGraphicsTextureBufferToken > buffer =
      CGraphicsTokenFactory::BuildTextureBufferToken();
  if (!CGraphicsServerDevice::BuildTextureBufferResource(*buffer, params)) {
    return rstl::ncrc_ptr< CGraphicsTextureBufferToken >();
  }
  return buffer;
}

TFrameBuffer CGraphicsUtil::BuildFrameBufferFromParams(const SBuildFrameBufferParams& params) {
  TFrameBuffer frameBuffer = CGraphicsTokenFactory::BuildFrameBufferToken();
  if (!CGraphicsServerDevice::BuildFrameBufferResource(*frameBuffer, params)) {
    return TFrameBuffer();
  }
  return frameBuffer;
}

TFrameBuffer
CGraphicsUtil::BuildFrameBufferFromTextures(std::initializer_list< TTexture > textures) {
  return BuildFrameBufferFromParams(SBuildFrameBufferParams::FromTextures(textures));
}

TFrameBuffer CGraphicsUtil::BuildFrameBufferSimple(uint width, uint height, ETextureFormat format) {
  return BuildFrameBufferFromTexture(
      BuildTextureForRenderTarget(width, height, format, kFilterLinear, kWrapClamp,
                                  SBuildTextureSamplerParams::skDefaultBorder));
}

TFrameBuffer CGraphicsUtil::BuildFrameBufferSimple(uint width, uint height, ETextureFormat format0,
                                                   ETextureFormat format1) {
  const TTexture texture0 =
      BuildTextureForRenderTarget(width, height, format0, kFilterLinear, kWrapClamp,
                                  SBuildTextureSamplerParams::skDefaultBorder);
  const TTexture texture1 =
      BuildTextureForRenderTarget(width, height, format1, kFilterLinear, kWrapClamp,
                                  SBuildTextureSamplerParams::skDefaultBorder);
  return BuildFrameBufferFromTextures({texture0, texture1});
}

rstl::vector< TFrameBuffer >
CGraphicsUtil::BuildFrameBuffersFromTextureMipLevels(const TTexture& texture) {
  rstl::vector< TFrameBuffer > frameBuffers;
  frameBuffers.reserve(texture->GetMipLevelRange().mCount);
  for (uchar i = 0; i < texture->GetMipLevelRange().mCount; ++i) {
    frameBuffers.push_back(BuildFrameBufferFromTexture(
        CGraphicsServerDevice::BuildTextureViewFromMipLevel(*texture, i)));
  }
  return frameBuffers;
}

static inline TTexture build_with_new_size(const CGraphicsTextureToken& texture, uint width,
                                           uint height) {
  const ETextureFormat format = texture.GetFormat();
  const ETextureFilter filter = texture.GetDefaultSampler()->GetParams().mFilter;
  const ETextureWrap wrap = texture.GetDefaultSampler()->GetParams().mWrapU;
  return CGraphicsUtil::BuildTextureForRenderTarget(width, height, format, filter, wrap,
                                                    SBuildTextureSamplerParams::skDefaultBorder);
}

TFrameBuffer
CGraphicsUtil::DuplicateFrameBufferWithNewSize(const CGraphicsFrameBufferToken& frameBuffer,
                                               uint width, uint height) {
  SBuildFrameBufferParams params(0);
  for (uint i = 0; i < frameBuffer.GetColorAttachmentCount(); ++i) {
    const TTexture color = frameBuffer.GetColorAttachment(i);
    params.AttachTexture(SRenderTargetBuildParams::BuildTextureTarget(
        kTA_Color, build_with_new_size(*color, width, height)));
  }
  const TTexture depth = frameBuffer.GetDepthAttachment();
  if (depth) {
    params.AttachTexture(SRenderTargetBuildParams::BuildTextureTarget(
        kTA_Depth, build_with_new_size(*depth, width, height)));
  }
  return BuildFrameBufferFromParams(params);
}

TFrameBuffer CGraphicsUtil::BuildEmptyFrameBuffer() {
  return BuildFrameBufferFromParams(SBuildFrameBufferParams::Empty());
}

rstl::ncrc_ptr< CGraphicsBufferToken >
CGraphicsUtil::BuildBufferFromParams(SBuildBufferParams& params) {
  rstl::ncrc_ptr< CGraphicsBufferToken > buffer = CGraphicsTokenFactory::BuildBufferToken();
  if (!CGraphicsServerDevice::BuildBufferResource(*buffer, params)) {
    return rstl::ncrc_ptr< CGraphicsBufferToken >();
  }
  return buffer;
}

TVertexBuffer CGraphicsUtil::BuildVertexBufferFromParams(SBuildVertexBufferParams& params) {
  TVertexBuffer buffer = CGraphicsTokenFactory::BuildVertexBufferToken();
  if (!CGraphicsServerDevice::BuildVertexBufferResource(*buffer, params)) {
    return TVertexBuffer();
  }
  return buffer;
}

TVertexBuffer CGraphicsUtil::BuildVertexBuffer(TVertexDataComponents& components,
                                               rstl::auto_ptr< uchar >& data, uint vertexCount,
                                               uint stride) {
  SBuildVertexBufferParams params;
  params.mVertexCount = vertexCount;
  params.x24_ = 0;
  params.mComponents.swap(components);
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(SVertexDataBuffer(0, kBT_0, data, stride * vertexCount));
  return BuildVertexBufferFromParams(params);
}

TVertexBuffer CGraphicsUtil::BuildEmptyVertexBuffer(TVertexDataComponents& components) {
  SBuildVertexBufferParams params;
  params.mVertexCount = 0;
  params.x24_ = 2;
  params.mComponents.swap(components);
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(SVertexDataBuffer(0, kBT_1, rstl::auto_ptr< uchar >(), 0));
  return BuildVertexBufferFromParams(params);
}

void CGraphicsUtil::ExpandVertexBufferIfRequired(CGraphicsVertexBufferToken& vertexBuffer,
                                                 uint buffer, uint& size, uint neededSize) {
  if (size < neededSize) {
    SVertexDataBuffer data(buffer, kBT_1, rstl::auto_ptr< uchar >(), neededSize);
    vertexBuffer.ReplaceBuffer(data);
    size = neededSize;
  }
}

TIndexBuffer CGraphicsUtil::BuildIndexBufferFromParams(const SBuildIndexBufferParams& params) {
  const TIndexBuffer buffer = CGraphicsTokenFactory::BuildIndexBufferToken();
  if (!CGraphicsServerDevice::BuildIndexBufferResource(*buffer, params)) {
    return TIndexBuffer();
  }
  return buffer;
}

TIndexBuffer CGraphicsUtil::BuildIndexBuffer(EBufferType type,
                                             CGraphicsIndexBufferToken::EDataType dataType,
                                             rstl::auto_ptr< uchar >& data, uint size) {
  return BuildIndexBufferFromParams(SBuildIndexBufferParams(dataType, data, size, type));
}

void CGraphicsUtil::ExpandIndexBufferIfRequired(TIndexBuffer& indexBuffer,
                                                CGraphicsIndexBufferToken::EDataType dataType,
                                                uint count) {
  const uint size = count << dataType;
  if (!indexBuffer || size > indexBuffer->GetSize()) {
    rstl::auto_ptr< uchar > data;
    indexBuffer = BuildIndexBuffer(kBT_1, dataType, data, size);
  }
}

rstl::ncrc_ptr< CGraphicsStorageBufferToken >
CGraphicsUtil::BuildShaderStorageBuffer(const SBuildStorageBufferParams& params) {
  rstl::ncrc_ptr< CGraphicsStorageBufferToken > buffer =
      CGraphicsTokenFactory::BuildStorageBufferToken();
  if (!CGraphicsServerDevice::BuildShaderStorageBufferResource(*buffer, params)) {
    return rstl::ncrc_ptr< CGraphicsStorageBufferToken >();
  }
  return buffer;
}

template const TFrameBuffer CGraphicsUtil::BuildFrameBufferFromTexture<>(const TTexture& texture);

// Pictures of the game's own: whoever builds a program from this has to read them from the player's
// copy first. A reflection's strength and tint by angle and roughness, and noise in five sizes.
__attribute__((used)) static uchar sReflectionBrdf[256];
__attribute__((used)) static uchar sNoise4[4 * 4];
__attribute__((used)) static uchar sNoise8[8 * 8];
__attribute__((used)) static uchar sNoise16[16 * 16];
__attribute__((used)) static uchar sNoise32[32 * 32];
__attribute__((used)) static uchar sNoise64[64 * 64];

static const TIndexBuffer sNoIndexBuffer;

CGraphicsUtilCache* CGraphicsUtilCache::spInstance;

SParticleBufferInfo::SParticleBufferInfo() : mPrimitive(kPrim_Invalid), mIndexCount(0) {}

void CGraphicsUtilCache::Initialize() {
  if (spInstance == nullptr) {
    spInstance = NEW CGraphicsUtilCache();
  }
}

void CGraphicsUtilCache::Shutdown() {
  if (spInstance != nullptr) {
    delete spInstance;
    spInstance = nullptr;
  }
}

static TTexture build_solid_color_cube_map(const CColor4f& color) {
  SBuildTextureParams params(kTT_Cube, kTFmt_Rgba8Unorm, kNoMultiSample, 1, 1, 6, 0, kUsageRead, 0,
                             simple_sampler(kFilterNearest, kWrapRepeat));
  params.mMips.reserve(6);
  for (int side = 0; side < 6; ++side) {
    rstl::auto_ptr< uchar > data(NEW uchar[4]);
    data.get()[0] = uchar(int(color.GetRed() * 255.0f));
    data.get()[1] = uchar(int(color.GetGreen() * 255.0f));
    data.get()[2] = uchar(int(color.GetBlue() * 255.0f));
    data.get()[3] = uchar(int(color.GetAlpha() * 255.0f));
    params.mMips.push_back(STextureMip(data, 4));
  }
  return CGraphicsUtil::BuildTexture(params);
}

// The next ones are parts of the constructor below, which has all of them built in.

// How to make a picture for reading, with room for its only size.
[[gnu::always_inline]] static inline SBuildTextureParams
picture_params(ETextureType type, ETextureFormat format, uint width, uint height,
               ETextureFilter filter, ETextureWrap wrap) {
  SBuildTextureParams params(type, format, kNoMultiSample, width, height, 1, kAllMips, kUsageRead,
                             0, simple_sampler(filter, wrap));
  params.mMips.reserve(1);
  return params;
}

[[gnu::always_inline]] static inline TTexture build_black_pixel(ETextureType type) {
  SBuildTextureParams params =
      picture_params(type, kTFmt_Rgba8Unorm, 1, 1, kFilterNearest, kWrapRepeat);
  rstl::auto_ptr< uchar > data(NEW uchar[4]);
  data.get()[0] = 0;
  data.get()[1] = 0;
  data.get()[2] = 0;
  data.get()[3] = 0xff;
  params.mMips.push_back(STextureMip(data, 4));
  return CGraphicsUtil::BuildTexture(params);
}

[[gnu::always_inline]] static inline TTexture
build_white_volume(const SBuildTextureSamplerParams& sampler) {
  SBuildTextureParams params(kTT_3D, kTFmt_Rgba8Unorm, kNoMultiSample, 1, 1, 1, 1, kUsageRead, 0,
                             sampler);
  params.mMips.resize(1, STextureMip());
  params.mMips[0].mSize = 4;
  params.mMips[0].mData = rstl::auto_ptr< uchar >(static_cast< uchar* >(CMemory::Alloc(
      params.mMips[0].mSize, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8")));
  CBasics::FastMemSet(params.mMips[0].mData.get(), 0xff, params.mMips[0].mSize);
  return CGraphicsUtil::BuildTexture(params);
}

static inline TTexture build_fog_region_volume() {
  SBuildTextureSamplerParams sampler = simple_sampler(kFilterLinear, kWrapBorder);
  sampler.mBorder = ETextureBorder(0);
  return build_white_volume(sampler);
}

[[gnu::always_inline]] static inline TTexture build_four_pixels(uint first, uint second,
                                                                uint third, uint fourth) {
  SBuildTextureParams params =
      picture_params(kTT_2D, kTFmt_Rgba8Unorm, 2, 2, kFilterNearest, kWrapRepeat);
  rstl::auto_ptr< uchar > data(NEW uchar[16]);
  uint* const pixels = reinterpret_cast< uint* >(data.get());
  pixels[0] = first;
  pixels[1] = second;
  pixels[2] = third;
  pixels[3] = fourth;
  params.mMips.push_back(STextureMip(data, 16));
  return CGraphicsUtil::BuildTexture(params);
}

static inline TTexture build_scalar_ramp() {
  rstl::auto_ptr< uchar > data(NEW uchar[128]);
  for (uint i = 0; i < 128; ++i) {
    data.get()[i] = uchar(int(float(i) * (255.0f / 127.0f)));
  }
  SBuildTextureParams params =
      picture_params(kTT_2D, kTFmt_R8Unorm, 128, 1, kFilterLinear, kWrapClamp);
  params.mMips.push_back(STextureMip(data, 128));
  return CGraphicsUtil::BuildTexture(params);
}

static inline TTexture build_zero_texture() {
  SBuildTextureParams params =
      picture_params(kTT_2D, kTFmt_50, 1, 1, kFilterNearest, kWrapRepeat);
  uchar zeros[16] = {};
  params.mMips.push_back(STextureMip(rstl::auto_ptr< uchar >(zeros, false), sizeof(zeros)));
  return CGraphicsUtil::BuildTexture(params);
}

static inline TTexture build_reflection_brdf() {
  uchar data[sizeof(sReflectionBrdf)];
  __builtin_memcpy(data, sReflectionBrdf, sizeof(data));
  SBuildTextureParams params =
      picture_params(kTT_2D, kTFmt_Rg8Unorm, 16, 8, kFilterLinear, kWrapClamp);
  params.mMips.push_back(STextureMip(rstl::auto_ptr< uchar >(data, false), sizeof(data)));
  return CGraphicsUtil::BuildTexture(params);
}

static inline TTexture build_disc() {
  SBuildTextureParams params =
      picture_params(kTT_2D, kTFmt_Rgba8Unorm, 64, 64, kFilterNearest, kWrapRepeat);
  rstl::auto_ptr< uchar > data(NEW uchar[64 * 64 * 4]);
  uchar* out = data.get();
  for (int y = 0; y < 64; ++y) {
    for (int x = 0; x < 64; ++x, out += 4) {
      const uchar value = (x - 32) * (x - 32) + (y - 32) * (y - 32) <= 32 * 32 ? 0xff : 0;
      out[0] = value;
      out[1] = value;
      out[2] = value;
      out[3] = 0xff;
    }
  }
  params.mMips.push_back(STextureMip(data, 64 * 64 * 4));
  return CGraphicsUtil::BuildTexture(params);
}

static inline TTexture build_noise(int which) {
  static uchar* const kNoise[] = {sNoise4, sNoise8, sNoise16, sNoise32, sNoise64};
  static const uint kNoiseSizes[] = {4, 8, 16, 32, 64};
  const uint size = kNoiseSizes[which];
  SBuildTextureParams params =
      picture_params(kTT_2D, kTFmt_R8Unorm, size, size, kFilterNearest, kWrapRepeat);
  params.mMips.push_back(
      STextureMip(rstl::auto_ptr< uchar >(kNoise[which], false), size * size));
  return CGraphicsUtil::BuildTexture(params);
}

static const uint kMaxRibbonQuads = 0x1a94;

static inline TIndexBuffer build_ribbon_index_buffer() {
  const uint size = kMaxRibbonQuads * 6 * sizeof(ushort);
  rstl::auto_ptr< uchar > data(static_cast< uchar* >(CMemory::Alloc(
      size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8")));
  ushort* out = reinterpret_cast< ushort* >(data.get());
  for (uint i = 0; i < kMaxRibbonQuads; ++i, out += 6) {
    const uint first = i * 4;
    out[0] = ushort(first);
    out[1] = ushort(first + 2);
    out[2] = ushort(first + 1);
    out[3] = ushort(first);
    out[4] = ushort(first + 3);
    out[5] = ushort(first + 2);
  }
  return CGraphicsUtil::BuildIndexBufferFromParams(
      SBuildIndexBufferParams(CGraphicsIndexBufferToken::kDT_Uint16, data, size, kBT_0));
}

static TIndexBuffer build_swoosh_index_buffer(const SSwooshIndexBufferParameters& params,
                                              uint count, rstl::memory_array< uint > breaks) {
  const int strips = params.mSides < 3 ? 1 : params.mSides >> int(params.mSeparateSides);
  // The vertices of one piece's cross section.
  const uint stride =
      params.mSeparateSides ? strips * (params.mSegments + 1) : strips * params.mSegments + 1;
  const uint size = count * (strips * params.mSegments) * 6 * sizeof(ushort);
  rstl::auto_ptr< uchar > data(static_cast< uchar* >(CMemory::Alloc(
      size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8")));
  ushort* out = reinterpret_cast< ushort* >(data.get());
  uint vertex = 0;
  for (uint i = 0; i < count; ++i) {
    if (breaks.size() != 0 && rstl::find(breaks.begin(), breaks.end(), i + 1) != breaks.end()) {
      vertex += stride;
    }
    for (int strip = 0; strip < strips; ++strip) {
      for (int segment = 0; segment < params.mSegments; ++segment, ++vertex, out += 6) {
        out[0] = ushort(vertex);
        out[1] = ushort(vertex + stride);
        out[2] = ushort(vertex + 1);
        out[3] = ushort(vertex + 1);
        out[4] = ushort(vertex + stride);
        out[5] = ushort(vertex + stride + 1);
      }
      vertex += params.mSeparateSides;
    }
    vertex += !params.mSeparateSides;
  }
  return CGraphicsUtil::BuildIndexBufferFromParams(
      SBuildIndexBufferParams(CGraphicsIndexBufferToken::kDT_Uint16, data, size, kBT_0));
}

static inline SSwooshIndexBufferParameters swoosh(int sides, int segments, bool separateSides) {
  return SSwooshIndexBufferParameters(sides, segments, separateSides);
}

CGraphicsUtilCache::CGraphicsUtilCache()
: mWhite(build_solid_color_texture(kWhite, kTFmt_Rgba8Unorm, 1, 1, kUsageRead))
, mBlack(build_solid_color_texture(kBlack, kTFmt_Rgba8Unorm, 1, 1, kUsageRead))
, mGrey(build_solid_color_texture(CColor4f(0.5f, 0.5f, 0.5f, 1.0f), kTFmt_Rgba8Unorm, 1, 1,
                                  kUsageRead))
, mGreySrgb(build_solid_color_texture(CColor4f(0.5f, 0.5f, 0.5f, 1.0f), kTFmt_Rgba8Srgb, 1, 1,
                                      kUsageRead))
, mError(build_solid_color_texture(NGraphicsColors::get_error_color_sRGB(), kTFmt_Rgba8Srgb, 1, 1,
                                   kUsageRead))
, mBlackCubeMap(build_solid_color_cube_map(kBlack))
, mWhiteCubeMap(build_solid_color_cube_map(kWhite))
, mBlackArray(build_black_pixel(kTT_2DArray))
, mBlackVolume(build_black_pixel(kTT_3D))
, mDefaultFogRegionVolume(build_fog_region_volume())
, mDefaultFogProbeLightingVolume(build_white_volume(simple_sampler(kFilterLinear, kWrapClamp)))
, mChecker(build_four_pixels(0xaaaaaaaa, 0xff000000, 0xff000000, 0xffaaaaaa))
, mCheckerColor(build_four_pixels(0xaa0000aa, 0xff00aa00, 0xffaa0000, 0xffaaaaaa))
, mLinearScalarRamp128(build_scalar_ramp())
, mNeutralNormalMap(build_solid_color_texture(CColor4f(0.5f, 0.5f, 1.0f, 1.0f), kTFmt_Rgba8Unorm, 1,
                                              1, kUsageRead))
, mDebugScreenFill(build_solid_color_texture(CColor4f(0.0f, 0.5f, 0.0f, 0.1f), kTFmt_Rgba8Unorm, 1,
                                             1, kUsageRead))
, mZero(build_zero_texture())
, mReflectionBrdf(build_reflection_brdf())
, mDefaultDepth(CGraphicsUtil::BuildTextureForRenderTarget(
      4, 4, kTFmt_Depth24Stencil8, kFilterLinear, kWrapClamp,
      SBuildTextureSamplerParams::skDefaultBorder))
, mDisc(build_disc())
, mPureDielectricMaxRough(
      build_solid_color_texture(CGraphicsMath::BuildPackedMetalValue(0.0f, 1.0f, 1.0f),
                                kTFmt_Rgba8Unorm, 1, 1, kUsageRead))
, mPureMetalMidRough(
      build_solid_color_texture(CGraphicsMath::BuildPackedMetalValue(1.0f, 0.5f, 1.0f),
                                kTFmt_Rgba8Unorm, 1, 1, kUsageRead))
, mParticleRibbonIB(build_ribbon_index_buffer())
, mSwooshIndexBuffers(53)
, mThermalInstanceInputMapping(kVIM_None)
, mSkinnedThermalInstanceInputMapping(kVIM_None) {
  for (int i = 0; i < 5; ++i) {
    mNoise.push_back(build_noise(i));
  }
  BuildQuadPositionVB();
  BuildUniformQuadPositionVB();
  BuildUniformQuadPositionTexCoordVB();
  BuildUniformQuadPositionUntransformedVB();
  BuildUniformQuadPositionTexCoordUntransformedVB();
  BuildUniformQuadPositionTexCoordUntransformedNoFlipVB();
  BuildOneTriangleFullscreenPositionTexCoordUntransformedVB();
  BuildUniformCubePositionVBIB();
  BuildApproxConeVBIB();
  BuildApproxSphereVBIB();
  BuildParticleInstancingBuffers();
  BuildThermalInstanceBufferInputMappingID();
  BuildSkinnedThermalInstanceBufferInputMappingID();

  AddSwooshIndexBuffer(swoosh(2, 1, false), 0x80);
  AddSwooshIndexBuffer(swoosh(2, 2, false), 0x80);
  AddSwooshIndexBuffer(swoosh(2, 4, false), 0x80);
  AddSwooshIndexBuffer(swoosh(3, 1, false), 0x80);
  AddSwooshIndexBuffer(swoosh(3, 4, false), 0x80);
  AddSwooshIndexBuffer(swoosh(4, 1, false), 0x80);
  AddSwooshIndexBuffer(swoosh(4, 1, true), 0x80);
  AddSwooshIndexBuffer(swoosh(5, 1, false), 0x80);
  AddSwooshIndexBuffer(swoosh(6, 1, false), 0x80);
  AddSwooshIndexBuffer(swoosh(6, 1, true), 0x80);
  AddSwooshIndexBuffer(swoosh(7, 1, false), 0x100);
  AddSwooshIndexBuffer(swoosh(8, 1, true), 0x80);
  AddSwooshIndexBuffer(swoosh(12, 1, false), 0x80);
}

inline void CGraphicsUtilCache::AddSwooshIndexBuffer(const SSwooshIndexBufferParameters& params,
                                                     uint count) {
  mSwooshIndexBuffers.insert(TSwooshIndexBuffer(
      params, build_swoosh_index_buffer(params, count, rstl::memory_array< uint >())));
}

void CGraphicsUtilCache::BuildQuadPositionVB() {
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(0.0f, 1.0f, 0.0f));
  builder.StreamPosition(CVector3f(0.0f, 0.0f, 0.0f));
  builder.StreamPosition(CVector3f(1.0f, 1.0f, 0.0f));
  builder.StreamPosition(CVector3f(1.0f, 0.0f, 0.0f));
  mQuadPositionVB = builder.BuildVertexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildUniformQuadPositionVB() {
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(1.0f, 1.0f, 0.0f));
  builder.StreamPosition(CVector3f(1.0f, -1.0f, 0.0f));
  builder.StreamPosition(CVector3f(-1.0f, 1.0f, 0.0f));
  builder.StreamPosition(CVector3f(-1.0f, -1.0f, 0.0f));
  mUniformQuadPositionVB = builder.BuildVertexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildUniformQuadPositionTexCoordVB() {
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(1.0f, 1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 1.0f));
  builder.StreamPosition(CVector3f(1.0f, -1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 0.0f));
  builder.StreamPosition(CVector3f(-1.0f, 1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, -1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 0.0f));
  mUniformQuadPositionTexCoordVB = builder.BuildVertexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildUniformQuadPositionUntransformedVB() {
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(-1.0f, 1.0f, 0.0f));
  builder.StreamPosition(CVector3f(-1.0f, -1.0f, 0.0f));
  builder.StreamPosition(CVector3f(1.0f, 1.0f, 0.0f));
  builder.StreamPosition(CVector3f(1.0f, -1.0f, 0.0f));
  mUniformQuadPositionUntransformedVB = builder.BuildVertexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildUniformQuadPositionTexCoordUntransformedVB() {
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(-1.0f, 1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, -1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 0.0f));
  builder.StreamPosition(CVector3f(1.0f, 1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 1.0f));
  builder.StreamPosition(CVector3f(1.0f, -1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 0.0f));
  mUniformQuadPositionTexCoordUntransformedVB = builder.BuildVertexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildUniformQuadPositionTexCoordUntransformedNoFlipVB() {
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(-1.0f, 1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, -1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(0.0f, 0.0f));
  builder.StreamPosition(CVector3f(1.0f, 1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 1.0f));
  builder.StreamPosition(CVector3f(1.0f, -1.0f, 0.0f));
  builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, CVector2f(1.0f, 0.0f));
  mUniformQuadPositionTexCoordUntransformedNoFlipVB = builder.BuildVertexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildOneTriangleFullscreenPositionTexCoordUntransformedVB() {
  const CVector3f positions[] = {CVector3f(-3.0f, -1.0f, 0.0f), CVector3f(1.0f, -1.0f, 0.0f),
                                 CVector3f(1.0f, 3.0f, 0.0f)};
  const CVector2f texCoords[] = {CVector2f(-1.0f, 0.0f), CVector2f(1.0f, 0.0f),
                                 CVector2f(1.0f, 2.0f)};
  CGraphicsStreamBuilder builder;
  for (int i = 0; i < 3; ++i) {
    builder.StreamPosition(positions[i]);
    builder.StreamTexCoord2f(CGraphicsStreamBuilder::kTCS_0, texCoords[i]);
  }
  mOneTriangleFullscreenVB = builder.BuildVertexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildUniformCubePositionVBIB() {
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(-1.0f, -1.0f, -1.0f));
  builder.StreamPosition(CVector3f(1.0f, -1.0f, -1.0f));
  builder.StreamPosition(CVector3f(1.0f, -1.0f, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, -1.0f, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, 1.0f, -1.0f));
  builder.StreamPosition(CVector3f(1.0f, 1.0f, -1.0f));
  builder.StreamPosition(CVector3f(1.0f, 1.0f, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, 1.0f, 1.0f));
  static const uchar kIndices[] = {
      0, 1, 2, 0, 2, 3, 4, 6, 5, 4, 7, 6,
      3, 4, 0, 3, 7, 4, 1, 6, 2, 1, 5, 6,
      3, 2, 6, 3, 6, 7, 0, 5, 1, 0, 4, 5};
  for (uchar index : kIndices) {
    builder.StreamIndex(index);
  }
  mUniformCubeVB = builder.BuildVertexBuffer(kBT_0);
  mUniformCubeIB = builder.BuildIndexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildApproxConeVBIB() {
  const float kSide = 0.41421354f; // half the side of an octagon as wide as the cone
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f::skZeroVector);
  builder.StreamPosition(CVector3f(1.0f, -kSide, 1.0f));
  builder.StreamPosition(CVector3f(1.0f, kSide, 1.0f));
  builder.StreamPosition(CVector3f(kSide, 1.0f, 1.0f));
  builder.StreamPosition(CVector3f(-kSide, 1.0f, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, kSide, 1.0f));
  builder.StreamPosition(CVector3f(-1.0f, -kSide, 1.0f));
  builder.StreamPosition(CVector3f(-kSide, -1.0f, 1.0f));
  builder.StreamPosition(CVector3f(kSide, -1.0f, 1.0f));
  static const uchar kIndices[] = {
      1, 0, 2, 2, 0, 3, 3, 0, 4, 4, 0, 5,
      5, 0, 6, 6, 0, 7, 7, 0, 8, 8, 0, 1,
      7, 8, 6, 6, 8, 1, 6, 1, 5, 5, 1, 2,
      5, 2, 4, 4, 2, 3};
  for (uchar index : kIndices) {
    builder.StreamIndex(index);
  }
  mApproxConeVB = builder.BuildVertexBuffer(kBT_0);
  mApproxConeIB = builder.BuildIndexBuffer(kBT_0);
}

void CGraphicsUtilCache::BuildApproxSphereVBIB() {
  // The corners of an icosahedron.
  const float kShort = 0.66158456f;
  const float kLong = 1.0704663f;
  CGraphicsStreamBuilder builder;
  builder.StreamPosition(CVector3f(-kShort, kLong, 0.0f));
  builder.StreamPosition(CVector3f(kShort, kLong, 0.0f));
  builder.StreamPosition(CVector3f(-kShort, -kLong, 0.0f));
  builder.StreamPosition(CVector3f(kShort, -kLong, 0.0f));
  builder.StreamPosition(CVector3f(0.0f, -kShort, kLong));
  builder.StreamPosition(CVector3f(0.0f, kShort, kLong));
  builder.StreamPosition(CVector3f(0.0f, -kShort, -kLong));
  builder.StreamPosition(CVector3f(0.0f, kShort, -kLong));
  builder.StreamPosition(CVector3f(kLong, 0.0f, -kShort));
  builder.StreamPosition(CVector3f(kLong, 0.0f, kShort));
  builder.StreamPosition(CVector3f(-kLong, 0.0f, -kShort));
  builder.StreamPosition(CVector3f(-kLong, 0.0f, kShort));
  static const uchar kIndices[] = {
      0, 11, 5, 0, 5, 1, 0, 1, 7, 0, 7, 10,
      0, 10, 11, 1, 5, 9, 5, 11, 4, 11, 10, 2,
      10, 7, 6, 7, 1, 8, 3, 9, 4, 3, 4, 2,
      3, 2, 6, 3, 6, 8, 3, 8, 9, 4, 9, 5,
      2, 4, 11, 6, 2, 10, 8, 6, 7, 9, 8, 1};
  for (uchar index : kIndices) {
    builder.StreamIndex(index);
  }
  mApproxSphereVB = builder.BuildVertexBuffer(kBT_0);
  mApproxSphereIB = builder.BuildIndexBuffer(kBT_0);
}

// Corners of two half floats each.
static TVertexBuffer build_particle_vertex_buffer(uint vertexCount, uint size,
                                                  rstl::single_ptr< uchar >&& data) {
  CGraphicsVertexComponentCollector collector(1);
  collector.Add(kVC_19, kVDF_20);
  collector.Finalize();
  SBuildVertexBufferParams params;
  params.mComponents.swap(collector.Components());
  params.mVertexCount = vertexCount;
  params.x24_ = 0;
  params.mBuffers.reserve(1);
  params.mBuffers.push_back(
      SVertexDataBuffer(0, kBT_0, rstl::auto_ptr< uchar >(data.release()), size));
  return CGraphicsUtil::BuildVertexBufferFromParams(params);
}

static TIndexBuffer build_particle_index_buffer(uint size, rstl::single_ptr< uchar >&& data) {
  SBuildIndexBufferParams params;
  params.mDataType = CGraphicsIndexBufferToken::kDT_Uint16;
  params.mData = rstl::auto_ptr< uchar >(data.release());
  params.mSize = size;
  params.mType = kBT_0;
  return CGraphicsUtil::BuildIndexBufferFromParams(params);
}

static inline uchar* allocate_particle_bytes(uint size) {
  return static_cast< uchar* >(CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default,
                                              8, "NA", "uint8_t"));
}

static inline uint pack_corner(float x, float y) {
  using NGraphicsFormatConversion::convert_float32_to_float16;
  const uint packed = convert_float32_to_float16(x) & 0xffff;
  return packed | convert_float32_to_float16(y) << 16;
}

// A square of n by n cells.
static SParticleBufferInfo build_particle_grid(uint n) {
  SParticleBufferInfo info;
  info.mPrimitive = kPrim_Triangles;
  const uint side = n + 1;
  {
    const uint count = side * side;
    const uint size = count * sizeof(uint);
    rstl::single_ptr< uchar > data(allocate_particle_bytes(size));
    uint* const corners = reinterpret_cast< uint* >(data.get());
    for (uint row = 0; row < side; ++row) {
      const float y = float(row) / float(n);
      for (uint column = 0; column < side; ++column) {
        corners[row * side + column] = pack_corner(float(column) / float(n), y);
      }
    }
    info.mVertexBuffer = build_particle_vertex_buffer(count, size, rstl::move(data));
  }
  {
    const uint count = n * n * 6;
    const uint size = count * sizeof(ushort);
    rstl::single_ptr< uchar > data(allocate_particle_bytes(size));
    ushort* const indices = reinterpret_cast< ushort* >(data.get());
    ushort at = 0;
    for (uint row = 0; row < n; ++row) {
      for (uint column = 0; column < n; ++column) {
        const uint corner = row * side + column;
        indices[at + 0] = ushort(corner);
        indices[at + 1] = ushort(corner + 1);
        indices[at + 2] = ushort(corner + side);
        indices[at + 3] = ushort(corner + side);
        indices[at + 4] = ushort(corner + 1);
        indices[at + 5] = ushort(corner + side + 1);
        at += 6;
      }
    }
    info.mIndexBuffer = build_particle_index_buffer(size, rstl::move(data));
    info.mIndexCount = count;
  }
  return info;
}

template < uint CornerCount, uint IndexCount >
static inline SParticleBufferInfo build_particle_shape(const float (&corners)[CornerCount][2],
                                                       const uchar (&indices)[IndexCount]) {
  SParticleBufferInfo info;
  {
    const uint size = CornerCount * sizeof(uint);
    rstl::single_ptr< uchar > data(allocate_particle_bytes(size));
    uint* out = reinterpret_cast< uint* >(data.get());
    for (const float(&corner)[2] : corners) {
      *out++ = pack_corner(corner[0], corner[1]);
    }
    info.mVertexBuffer = build_particle_vertex_buffer(CornerCount, size, rstl::move(data));
  }
  {
    const uint size = IndexCount * sizeof(ushort);
    rstl::single_ptr< uchar > data(allocate_particle_bytes(size));
    ushort* out = reinterpret_cast< ushort* >(data.get());
    for (uchar index : indices) {
      *out++ = index;
    }
    info.mIndexBuffer = build_particle_index_buffer(size, rstl::move(data));
  }
  info.mPrimitive = kPrim_Triangles;
  info.mIndexCount = IndexCount;
  return info;
}

static inline SParticleBufferInfo build_particle_triangle() {
  static const float kCorners[][2] = {{0.0f, 1.0f}, {1.0f, 1.0f}, {0.5f, 0.0f}};
  static const uchar kIndices[] = {0, 1, 2};
  return build_particle_shape(kCorners, kIndices);
}

static inline SParticleBufferInfo build_particle_pentagon() {
  static const float kCorners[][2] = {
      {0.2f, 0.0f}, {0.8f, 0.0f}, {1.0f, 0.6f}, {0.5f, 1.0f}, {0.0f, 0.6f}};
  static const uchar kIndices[] = {0, 3, 4, 0, 1, 3, 1, 2, 3};
  return build_particle_shape(kCorners, kIndices);
}

static inline SParticleBufferInfo build_particle_hexagon() {
  static const float kCorners[][2] = {{0.24f, 0.0f}, {0.76f, 0.0f}, {1.0f, 0.5f},
                                      {0.76f, 1.0f}, {0.24f, 1.0f}, {0.0f, 0.5f}};
  static const uchar kIndices[] = {0, 1, 5, 1, 2, 3, 3, 4, 5, 1, 3, 5};
  return build_particle_shape(kCorners, kIndices);
}

static inline SParticleBufferInfo build_particle_octagon() {
  static const float kNear = 0.2928932f;
  static const float kFar = 0.7071068f;
  static const float kCorners[][2] = {{kNear, 0.0f}, {kFar, 0.0f}, {1.0f, kNear}, {1.0f, kFar},
                                      {kFar, 1.0f},  {kNear, 1.0f}, {0.0f, kFar}, {0.0f, kNear}};
  static const uchar kIndices[] = {0, 1, 7, 1, 2, 3, 1, 3, 4, 1, 4, 7, 7, 4, 5, 7, 5, 6};
  return build_particle_shape(kCorners, kIndices);
}

void CGraphicsUtilCache::BuildParticleInstancingBuffers() {
  mParticleBuffers[0] = build_particle_grid(1);
  mParticleBuffers[1] = build_particle_grid(2);
  mParticleBuffers[2] = build_particle_grid(3);
  mParticleBuffers[3] = build_particle_triangle();
  mParticleBuffers[4] = build_particle_pentagon();
  mParticleBuffers[5] = build_particle_hexagon();
  mParticleBuffers[6] = build_particle_octagon();
}

void CGraphicsUtilCache::BuildThermalInstanceBufferInputMappingID() {
  CGraphicsVertexComponentCollector collector(5);
  collector.Add(kVC_16, kVDF_Float4);
  collector.Add(kVC_17, kVDF_Float4);
  collector.Add(kVC_18, kVDF_Float4);
  collector.Add(kVC_Color1, kVDF_Float4);
  collector.Add(kVC_24, kVDF_15);
  collector.MarkInstanced(1);
  collector.Finalize();
  mThermalInstanceInputMapping = collector.ComputeVertexInputMappingID();
}

void CGraphicsUtilCache::BuildSkinnedThermalInstanceBufferInputMappingID() {
  CGraphicsVertexComponentCollector collector(6);
  collector.Add(kVC_16, kVDF_Float4);
  collector.Add(kVC_17, kVDF_Float4);
  collector.Add(kVC_18, kVDF_Float4);
  collector.Add(kVC_Color1, kVDF_Float4);
  collector.Add(kVC_24, kVDF_15);
  collector.Add(kVC_14, kVDF_22);
  collector.MarkInstanced(1);
  collector.Finalize();
  mSkinnedThermalInstanceInputMapping = collector.ComputeVertexInputMappingID();
}

CGraphicsUtilCache::~CGraphicsUtilCache() {}

const TTexture& CGraphicsUtilCache::GetWhiteTexture() const { return mWhite; }

const TTexture& CGraphicsUtilCache::GetBlackTexture() const { return mBlack; }

const TTexture& CGraphicsUtilCache::GetGreyTexture() const { return mGrey; }

const TTexture& CGraphicsUtilCache::GetGreyTextureSrgb() const { return mGreySrgb; }

const TTexture& CGraphicsUtilCache::GetErrorTexture() const { return mError; }

const TTexture& CGraphicsUtilCache::GetBlackCubeMap() const { return mBlackCubeMap; }

const TTexture& CGraphicsUtilCache::GetWhiteCubeMap() const { return mWhiteCubeMap; }

const TTexture& CGraphicsUtilCache::GetBlackTextureArray() const { return mBlackArray; }

const TTexture& CGraphicsUtilCache::GetBlackTextureVolume() const { return mBlackVolume; }

const TTexture& CGraphicsUtilCache::GetDefaultFogRegionTextureVolume() const {
  return mDefaultFogRegionVolume;
}

const TTexture& CGraphicsUtilCache::GetDefaultFogProbeLightingTextureVolume() const {
  return mDefaultFogProbeLightingVolume;
}

const TTexture& CGraphicsUtilCache::GetNeutralNormalMap() const { return mNeutralNormalMap; }

const TTexture& CGraphicsUtilCache::GetDebugScreenFillTexture() const { return mDebugScreenFill; }

const TTexture& CGraphicsUtilCache::GetDiscTexture() const { return mDisc; }

const TTexture& CGraphicsUtilCache::GetPureDielectricMaxRoughTexture() const {
  return mPureDielectricMaxRough;
}

const TTexture& CGraphicsUtilCache::GetPureMetalMidRoughTexture() const {
  return mPureMetalMidRough;
}

const TTexture& CGraphicsUtilCache::GetCheckerTexture() const { return mChecker; }

const TTexture& CGraphicsUtilCache::GetCheckerColorTexture() const { return mCheckerColor; }

const TTexture& CGraphicsUtilCache::GetNoiseTexture(ENoiseTextureType type) const {
  return mNoise[type];
}

const TTexture& CGraphicsUtilCache::GetLinearScalarRampTexture128() const {
  return mLinearScalarRamp128;
}

const TTexture& CGraphicsUtilCache::GetZeroTexture() const { return mZero; }

const TTexture& CGraphicsUtilCache::GetReflectionBrdfTexture() const { return mReflectionBrdf; }

const TTexture& CGraphicsUtilCache::GetDefaultDepthTexture() const { return mDefaultDepth; }

const TIndexBuffer& CGraphicsUtilCache::GetParticleRibbonIndexBuffer(uint quads) const {
  return quads <= kMaxRibbonQuads ? mParticleRibbonIB : sNoIndexBuffer;
}

TIndexBuffer
CGraphicsUtilCache::GetParticleSwooshIndexBuffer(const SSwooshIndexBufferParameters& params,
                                                 uint count,
                                                 rstl::memory_array< uint > breaks) const {
  const uint size = count * params.mSides * params.mSegments * 6 * sizeof(ushort);
  TIndexBuffer kept;
  if (breaks.size() == 0) {
    const auto found = mSwooshIndexBuffers.find(params);
    if (found != mSwooshIndexBuffers.end() && found->second && found->second->GetSize() >= size) {
      kept = found->second;
    }
  }
  if (kept) {
    return kept;
  }
  return build_swoosh_index_buffer(params, count, breaks);
}

void CGraphicsUtilCache::DrawQuad_PositionOnly(CGraphicsDeviceContext& context,
                                               const CMaterialInstance& material) const {
  CMaterialExec::DrawMesh(context, *mQuadPositionVB, material, kPrim_TriangleStrip, 0, 4,
                          kMT_Invalid);
}

void CGraphicsUtilCache::DrawQuad_PositionOnly(CGraphicsDeviceContext& context,
                                               const CMaterialInstanceData& material) const {
  CMaterialExec::DrawMesh(context, *mQuadPositionVB, material, kPrim_TriangleStrip, 0, 4,
                          kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionOnly(CGraphicsDeviceContext& context,
                                                      const CMaterialInstance& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionVB, material, kPrim_TriangleStrip, 0, 4,
                          kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionOnly(CGraphicsDeviceContext& context,
                                                      const CMaterialInstanceData& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionVB, material, kPrim_TriangleStrip, 0, 4,
                          kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionTexCoordOnly(
    CGraphicsDeviceContext& context, const CMaterialInstance& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionTexCoordVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionTexCoordOnly(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionTexCoordVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_Instanced_PositionTexCoordOnly(
    CGraphicsDeviceContext& context, const CMaterialInstance& material,
    const CGraphicsVertexBufferToken& instances, uint firstInstance, uint count) const {
  CMaterialExec::DrawInstancedMesh(context, *mUniformQuadPositionTexCoordVB, instances, material,
                                   kPrim_TriangleStrip, 0, 4, firstInstance, count, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_Instanced_PositionTexCoordOnly(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material,
    const CGraphicsVertexBufferToken& instances, uint firstInstance, uint count) const {
  CMaterialExec::DrawInstancedMesh(context, *mUniformQuadPositionTexCoordVB, instances, material,
                                   kPrim_TriangleStrip, 0, 4, firstInstance, count, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionOnly_Untransformed(
    CGraphicsDeviceContext& context, const CMaterialInstance& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionUntransformedVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionOnly_Untransformed(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionUntransformedVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionTexCoordOnly_Untransformed(
    CGraphicsDeviceContext& context, const CMaterialInstance& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionTexCoordUntransformedVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionTexCoordOnly_Untransformed(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionTexCoordUntransformedVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionTexCoordOnly_Untransformed_NoFlip(
    CGraphicsDeviceContext& context, const CMaterialInstance& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionTexCoordUntransformedNoFlipVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformQuad_PositionTexCoordOnly_Untransformed_NoFlip(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material) const {
  CMaterialExec::DrawMesh(context, *mUniformQuadPositionTexCoordUntransformedNoFlipVB, material,
                          kPrim_TriangleStrip, 0, 4, kMT_Invalid);
}

void CGraphicsUtilCache::DrawOneTriangleFullscreen_PositionTexCoord(
    CGraphicsDeviceContext& context, const CMaterialInstance& material) const {
  CMaterialExec::DrawMesh(context, *mOneTriangleFullscreenVB, material, kPrim_Triangles, 0, 3,
                          kMT_Invalid);
}

void CGraphicsUtilCache::DrawOneTriangleFullscreen_PositionTexCoord(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material) const {
  CMaterialExec::DrawMesh(context, *mOneTriangleFullscreenVB, material, kPrim_Triangles, 0, 3,
                          kMT_Invalid);
}

void CGraphicsUtilCache::DrawUniformCube_PositionOnly(CGraphicsDeviceContext& context,
                                                      const CMaterialInstance& material,
                                                      EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedMesh(context, *mUniformCubeVB, *mUniformCubeIB, material,
                                 kPrim_Triangles, 0, 36, technique);
}

void CGraphicsUtilCache::DrawUniformCube_PositionOnly(CGraphicsDeviceContext& context,
                                                      const CMaterialInstanceData& material,
                                                      EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedMesh(context, *mUniformCubeVB, *mUniformCubeIB, material,
                                 kPrim_Triangles, 0, 36, technique);
}

void CGraphicsUtilCache::DrawUniformCube_Instanced_PositionOnly(
    CGraphicsDeviceContext& context, const CMaterialInstance& material,
    const CGraphicsVertexBufferToken& instances, uint firstInstance, uint count,
    EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedInstancedMesh(context, *mUniformCubeVB, *mUniformCubeIB, instances,
                                          material, kPrim_Triangles, 0, 36, firstInstance, count,
                                          technique);
}

void CGraphicsUtilCache::DrawUniformCube_Instanced_PositionOnly(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material,
    const CGraphicsVertexBufferToken& instances, uint firstInstance, uint count,
    EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedInstancedMesh(context, *mUniformCubeVB, *mUniformCubeIB, instances,
                                          material, kPrim_Triangles, 0, 36, firstInstance, count,
                                          technique);
}

void CGraphicsUtilCache::DrawApproxCone_PositionOnly(CGraphicsDeviceContext& context,
                                                     const CMaterialInstance& material,
                                                     EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedMesh(context, *mApproxConeVB, *mApproxConeIB, material, kPrim_Triangles,
                                 0, mApproxConeIB->GetIndexCount(), technique);
}

void CGraphicsUtilCache::DrawApproxCone_PositionOnly(CGraphicsDeviceContext& context,
                                                     const CMaterialInstanceData& material,
                                                     EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedMesh(context, *mApproxConeVB, *mApproxConeIB, material, kPrim_Triangles,
                                 0, mApproxConeIB->GetIndexCount(), technique);
}

void CGraphicsUtilCache::DrawApproxSphere_PositionOnly(CGraphicsDeviceContext& context,
                                                       const CMaterialInstance& material,
                                                       EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedMesh(context, *mApproxSphereVB, *mApproxSphereIB, material,
                                 kPrim_Triangles, 0, mApproxSphereIB->GetIndexCount(), technique);
}

void CGraphicsUtilCache::DrawApproxSphere_PositionOnly(
    CGraphicsDeviceContext& context, const CMaterialInstanceData& material,
    EMaterialTechnique technique) const {
  CMaterialExec::DrawIndexedMesh(context, *mApproxSphereVB, *mApproxSphereIB, material,
                                 kPrim_Triangles, 0, mApproxSphereIB->GetIndexCount(), technique);
}

TVertexInputMappingID CGraphicsUtilCache::GetThermalInstanceBufferInputMappingID() const {
  return mThermalInstanceInputMapping;
}

TVertexInputMappingID CGraphicsUtilCache::GetSkinnedThermalInstanceBufferInputMappingID() const {
  return mSkinnedThermalInstanceInputMapping;
}

void CGraphicsUtilCache::BuildUniqueSolidColorTextureMaterials() {}
