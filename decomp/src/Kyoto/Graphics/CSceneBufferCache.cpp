#include "Kyoto/Graphics/CSceneBufferCache.hpp"

CSceneBufferCache::CSceneBufferCache() {}

CSceneBufferCache::~CSceneBufferCache() {}

void CSceneBufferCache::Clear() {
  x0_ = TTexture();
  x10_ = TTexture();
  mColorCopy = TTexture();
  x30_ = TTexture();
  x40_ = TTexture();
  x50_ = TTexture();
  x60_ = TTexture();
}
