#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CColor4f;
class CColor4i;
class CGraphicsBufferToken;
class CGraphicsStorageBufferToken;
class CGraphicsTextureBufferToken;
struct SBuildBufferParams;
struct SBuildStorageBufferParams;
struct SBuildTextureBufferParams;

// Makes what is drawn with. All of it is null when the graphics card has no room.
class CGraphicsUtil {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
  typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;
  typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TVertexBuffer;
  typedef rstl::ncrc_ptr< CGraphicsIndexBufferToken > TIndexBuffer;

  static SBuildTextureParams BuildTextureParamsForRenderTarget(uint width, uint height,
                                                               ETextureFormat format);
  static SBuildTextureParams BuildTextureParamsForRenderTarget(uint width, uint height,
                                                               ETextureFormat format,
                                                               ETextureFilter filter,
                                                               ETextureWrap wrap,
                                                               ETextureBorder border);
  static SBuildTextureParams BuildTextureParamsForMippedRenderTarget(
      uint width, uint height, uint mipCount, ETextureFormat format, ETextureFilter filter,
      ETextureWrap wrap, ETextureBorder border);

  static TTexture BuildUninitializedRenderTargetTexture(uint width, uint height);
  static TTexture BuildSolidColorTexture(const CColor4f& color, ETextureFormat format, uint width,
                                         uint height);
  static TTexture BuildSolidColorRenderTargetTexture(const CColor4f& color, uint width,
                                                     uint height);
  static TTexture BuildCheckerTexture(uint width, uint height, uint cellSize, const CColor4i& odd,
                                      const CColor4i& even, ETextureFilter filter);
  static TTexture BuildTexture(const SBuildTextureParams& params);
  static TTexture BuildTextureForReadCPU(uint width, uint height, ETextureFormat format);
  static TTexture BuildTextureForReadCPU(uint width, uint height, ETextureFormat format,
                                         ETextureFilter filter, ETextureWrap wrap);
  static TTexture BuildTextureForRenderTarget(uint width, uint height, ETextureFormat format);
  static TTexture BuildTextureForRenderTarget(uint width, uint height, ETextureFormat format,
                                              ETextureFilter filter, ETextureWrap wrap,
                                              ETextureBorder border);
  static TTexture BuildMultiSampleTextureForRenderTarget(uint width, uint height,
                                                         ETextureFormat format,
                                                         EMultiSample multiSample,
                                                         ETextureFilter filter, ETextureWrap wrap);
  static TTexture BuildTextureMipForRenderTarget(uint width, uint height, uchar mipCount,
                                                 ETextureFormat format);
  static TTexture BuildTextureMipForRenderTarget(uint width, uint height, uchar mipCount,
                                                 ETextureFormat format, ETextureFilter filter,
                                                 ETextureWrap wrap);
  static TTexture BuildCubeTextureForRenderTarget(uint width, uint height, ETextureFormat format);
  static TTexture BuildCubeTextureForRenderTarget(uint width, uint height, ETextureFormat format,
                                                  ETextureFilter filter, ETextureWrap wrap);
  static TTexture BuildCubeTextureMipForRenderTarget(uint width, uint height, uchar mipCount,
                                                     ETextureFormat format, ETextureFilter filter,
                                                     ETextureWrap wrap);
  static TTexture BuildTextureArrayForRenderTarget(uint width, uint height, uint count,
                                                   ETextureFormat format);
  static TTexture BuildTextureArrayForRenderTarget(uint width, uint height, uint count,
                                                   ETextureFormat format, ETextureFilter filter,
                                                   ETextureWrap wrap);
  static TTexture BuildTextureFromBuffer(uint width, uint height, ETextureFormat format,
                                         ETextureFilter filter, ETextureWrap wrap,
                                         rstl::auto_ptr< uchar >& data, uint size);
  // One that another can be copied to.
  static TTexture BuildTextureForCopy(const CGraphicsTextureToken& texture, ETextureFilter filter,
                                      ETextureWrap wrap);
  static bool TexturesMatchForCopy(const CGraphicsTextureToken& a, const CGraphicsTextureToken& b);

  static rstl::rc_ptr< CGraphicsTextureSampler >
  BuildTextureSampler(const SBuildTextureSamplerParams& params);
  static rstl::rc_ptr< CGraphicsTextureSampler >
  BuildTextureSamplerOverride(const CGraphicsTextureToken& texture,
                              const SBuildTextureSamplerParams& overrides);
  static rstl::rc_ptr< CGraphicsTextureSampler >
  BuildTextureSamplerOverride(const CGraphicsTextureToken& texture, ETextureFilter filter,
                              ETextureWrap wrap);
  static rstl::rc_ptr< CGraphicsTextureSampler >
  BuildTextureSamplerOverride(const CGraphicsTextureToken& texture, ETextureFilter filter,
                              ETextureWrap wrapU, ETextureWrap wrapV, ETextureWrap wrapW);

  static rstl::ncrc_ptr< CGraphicsTextureBufferToken >
  BuildTextureBuffer(const SBuildTextureBufferParams& params);

  static TFrameBuffer BuildFrameBufferFromParams(const SBuildFrameBufferParams& params);
  static TFrameBuffer BuildFrameBufferFromTextures(std::initializer_list< TTexture > textures);
  static TFrameBuffer BuildFrameBufferSimple(uint width, uint height, ETextureFormat format);
  static TFrameBuffer BuildFrameBufferSimple(uint width, uint height, ETextureFormat format0,
                                             ETextureFormat format1);
  template < typename... Textures >
  static const TFrameBuffer BuildFrameBufferFromTexture(const TTexture& texture,
                                                        Textures&&... more);
  // One for each size of the texture.
  static rstl::vector< TFrameBuffer > BuildFrameBuffersFromTextureMipLevels(const TTexture& texture);
  static TFrameBuffer DuplicateFrameBufferWithNewSize(const CGraphicsFrameBufferToken& frameBuffer,
                                                      uint width, uint height);
  static TFrameBuffer BuildEmptyFrameBuffer();

  static rstl::ncrc_ptr< CGraphicsBufferToken > BuildBufferFromParams(SBuildBufferParams& params);
  static TVertexBuffer BuildVertexBufferFromParams(SBuildVertexBufferParams& params);
  // These two take the components away from the caller.
  static TVertexBuffer BuildVertexBuffer(TVertexDataComponents& components,
                                         rstl::auto_ptr< uchar >& data, uint vertexCount,
                                         uint stride);
  static TVertexBuffer BuildEmptyVertexBuffer(TVertexDataComponents& components);
  static void ExpandVertexBufferIfRequired(CGraphicsVertexBufferToken& vertexBuffer, uint buffer,
                                           uint& size, uint neededSize);
  static TIndexBuffer BuildIndexBufferFromParams(const SBuildIndexBufferParams& params);
  static TIndexBuffer BuildIndexBuffer(EBufferType type,
                                       CGraphicsIndexBufferToken::EDataType dataType,
                                       rstl::auto_ptr< uchar >& data, uint size);
  static void ExpandIndexBufferIfRequired(TIndexBuffer& indexBuffer,
                                          CGraphicsIndexBufferToken::EDataType dataType,
                                          uint count);
  static rstl::ncrc_ptr< CGraphicsStorageBufferToken >
  BuildShaderStorageBuffer(const SBuildStorageBufferParams& params);
};

template < typename... Textures >
const CGraphicsUtil::TFrameBuffer CGraphicsUtil::BuildFrameBufferFromTexture(const TTexture& texture,
                                                                             Textures&&... more) {
  SBuildFrameBufferParams params(sizeof...(more));
  params.AttachTexture(SRenderTargetBuildParams::BuildTextureTarget(
      NTextureFormat::is_depth_format(texture->GetFormat()) ? kTA_Depth : kTA_Color, texture));
  return BuildFrameBufferFromParams(params);
}
// CGraphicsUtil.cpp has the one for a single texture.
extern template const CGraphicsUtil::TFrameBuffer CGraphicsUtil::BuildFrameBufferFromTexture<>(const TTexture& texture);
