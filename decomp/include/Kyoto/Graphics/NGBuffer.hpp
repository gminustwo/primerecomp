#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// The textures of the deferred passes. The names of the fields are guesses.
namespace NGBuffer {
struct STextures {
  rstl::ncrc_ptr< CGraphicsTextureToken > mMaterial;
  rstl::ncrc_ptr< CGraphicsTextureToken > mFlags;
  rstl::ncrc_ptr< CGraphicsTextureToken > mDepth;
};
CHECK_SIZEOF(STextures, 0x30);
} // namespace NGBuffer

namespace NLightBuffer {
struct STextures {
  STextures();
  STextures(const rstl::ncrc_ptr< CGraphicsTextureToken >& diffuse,
            const rstl::ncrc_ptr< CGraphicsTextureToken >& specular);

  rstl::ncrc_ptr< CGraphicsTextureToken > mDiffuse;
  rstl::ncrc_ptr< CGraphicsTextureToken > mSpecular;
};
CHECK_SIZEOF(STextures, 0x20);
} // namespace NLightBuffer
