#pragma once

#include "Kyoto/Graphics/CGraphicsHandleIndexer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "nvn/nvn.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;
class CGraphicsTextureToken_NVN;

struct STextureSamplerRegistrationRequest {
  const NVNsampler* mSampler;
  int* mId; // -1, until it has one
};

// Where the shaders find textures and samplers by number.
class CGraphicsDescriptorTable_NVN {
public:
  CGraphicsDescriptorTable_NVN();
  ~CGraphicsDescriptorTable_NVN();

  bool Init(CGraphicsDevice_NVN& device, uint numTextures, uint numSamplers);
  void Destroy();
  void Bind(NVNcommandBuffer& commands) const;

  // False when there is no room.
  bool RegisterSamplers(STextureSamplerRegistrationRequest* requests, uint count);
  bool UnregisterSamplerDescriptors(const uint* ids, uint count);
  bool RegisterTextures(CGraphicsTextureToken_NVN* textures, uint count);
  bool UnregisterTextureDescriptors(const uint* ids, uint count);

private:
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mMemory;
  CGraphicsHandleIndexer_NVN mTextureIds;
  CGraphicsHandleIndexer_NVN mSamplerIds;
  NVNtexturePool mTextures;
  NVNsamplerPool mSamplers;
  mutable CMutex mMutex;
};
CHECK_SIZEOF(CGraphicsDescriptorTable_NVN, 0xc0);
