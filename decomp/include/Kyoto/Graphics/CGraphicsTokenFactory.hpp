#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsBufferToken;
class CGraphicsEventToken;
class CGraphicsFrameBufferToken;
class CGraphicsFrameToken;
class CGraphicsIndexBufferToken;
class CGraphicsOcclusionQueryToken;
class CGraphicsStorageBufferToken;
class CGraphicsStreamOutStatsQueryToken;
class CGraphicsTextureBufferToken;
class CGraphicsTextureSampler;
class CGraphicsTextureToken;
class CGraphicsVertexBufferToken;
namespace NGraphicsPerf {
class CGraphicsProfile;
}

// Makes the tokens of the console's graphics library, with nothing in them yet.
class CGraphicsTokenFactory {
public:
  CGraphicsTokenFactory();

  static rstl::ncrc_ptr< CGraphicsFrameToken > BuildFrameToken();
  static rstl::ncrc_ptr< CGraphicsTextureToken > BuildTextureResourceToken();
  static rstl::ncrc_ptr< CGraphicsTextureBufferToken > BuildTextureBufferToken();
  static rstl::ncrc_ptr< CGraphicsBufferToken > BuildBufferToken();
  static rstl::ncrc_ptr< CGraphicsVertexBufferToken > BuildVertexBufferToken();
  static rstl::ncrc_ptr< CGraphicsIndexBufferToken > BuildIndexBufferToken();
  static rstl::ncrc_ptr< CGraphicsFrameBufferToken > BuildFrameBufferToken();
  static rstl::ncrc_ptr< CGraphicsTextureSampler > BuildTextureSampler();
  static rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > BuildOccusionQueryToken();
  static rstl::ncrc_ptr< CGraphicsStorageBufferToken > BuildStorageBufferToken();
  static rstl::ncrc_ptr< CGraphicsStreamOutStatsQueryToken > BuildStreamOutStatsQueryToken();
  static rstl::ncrc_ptr< CGraphicsEventToken > BuildEventToken();
  static rstl::ncrc_ptr< NGraphicsPerf::CGraphicsProfile > BuildProfileToken();
};
