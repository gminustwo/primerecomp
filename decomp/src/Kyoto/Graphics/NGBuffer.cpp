#include "Kyoto/Graphics/NGBuffer.hpp"

NLightBuffer::STextures::STextures() {}

NLightBuffer::STextures::STextures(const rstl::ncrc_ptr< CGraphicsTextureToken >& diffuse,
                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& specular)
: mDiffuse(diffuse), mSpecular(specular) {}
