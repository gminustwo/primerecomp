#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Copies of what was drawn so far, for the materials that read them.
class CSceneBufferCache {
public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture; // the name is a guess

  CSceneBufferCache();
  ~CSceneBufferCache();
  void Clear();

  TTexture x0_;
  TTexture x10_;       // the depth of what isn't transparent, with x30_
  TTexture mColorCopy; // of what isn't transparent. The name is a guess.
  TTexture x30_;
  TTexture x40_;
  TTexture x50_;
  TTexture x60_;
};
CHECK_SIZEOF(CSceneBufferCache, 0x70);
