#include "Kyoto/Graphics/CGraphicsDescriptorTable_NVN.hpp"

#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"

CGraphicsDescriptorTable_NVN::CGraphicsDescriptorTable_NVN()
: mTextures(), mSamplers(), mMutex(CMutex::kR_Yes) {}

CGraphicsDescriptorTable_NVN::~CGraphicsDescriptorTable_NVN() {}

bool CGraphicsDescriptorTable_NVN::Init(CGraphicsDevice_NVN& device, uint numTextures,
                                        uint numSamplers) {
  // NVN keeps the first ones for itself.
  const int reservedSamplers = device.GetInfo(NVNdeviceInfo(0x12));
  const int reservedTextures = device.GetInfo(NVNdeviceInfo(0x11));
  const int samplerSize = device.GetInfo(NVNdeviceInfo(0x10));
  const int textureSize = device.GetInfo(NVNdeviceInfo(0xf));
  mSamplerIds = CGraphicsHandleIndexer_NVN(uint(reservedSamplers), numSamplers);
  mTextureIds = CGraphicsHandleIndexer_NVN(uint(reservedTextures), numTextures);

  const int samplers = reservedSamplers + int(numSamplers);
  const int textures = reservedTextures + int(numTextures);
  const uint samplerBytes = uint(samplerSize * samplers);
  mMemory = CGraphicsPoolAllocator::Alloc(
      samplerBytes + uint(textureSize * textures), 1,
      SGraphicsAllocCtx(kGMC_4, rstl::string_l("CGraphicsDescriptorTable_NVN")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_descriptor_pool()));
  if (mMemory.get() == nullptr) {
    rs_nvn_error("Failed to initialize pool for descriptor tables.\n");
    return false;
  }
  if (pfnc_nvnSamplerPoolInitialize(&mSamplers, &mMemory->GetMemoryPool(), 0, samplers) != 1) {
    rs_nvn_error("Failed to initialize sampler pool.\n");
    return false;
  }
  if (pfnc_nvnTexturePoolInitialize(&mTextures, &mMemory->GetMemoryPool(), samplerBytes,
                                    textures) != 1) {
    rs_nvn_error("Failed to initialize texture pool.\n");
    return false;
  }
  return true;
}

void CGraphicsDescriptorTable_NVN::Bind(NVNcommandBuffer& commands) const {
  pfnc_nvnCommandBufferSetSamplerPool(&commands, &mSamplers);
  pfnc_nvnCommandBufferSetTexturePool(&commands, &mTextures);
}

bool CGraphicsDescriptorTable_NVN::RegisterSamplers(STextureSamplerRegistrationRequest* requests,
                                                    uint count) {
  mMutex.Lock();
  bool result = true;
  for (uint i = 0; i < count; ++i) {
    STextureSamplerRegistrationRequest& request = requests[i];
    uint id = CGraphicsHandleIndexer_NVN::kInvalidId;
    if (*request.mId == -1) {
      id = mSamplerIds.AllocId();
    }
    if (id == CGraphicsHandleIndexer_NVN::kInvalidId) {
      rs_nvn_error("Failed to register new texture sampler! Ran out of descriptor ids? Reserved: "
                   "%u, Max: %u, Used: %u\n",
                   mSamplerIds.GetFirst(), mSamplerIds.GetCount(), mSamplerIds.GetNumTaken());
      result = false;
      break;
    }
    pfnc_nvnSamplerPoolRegisterSampler(&mSamplers, int(id), request.mSampler);
    *request.mId = int(id);
  }
  mMutex.Unlock();
  return result;
}

bool CGraphicsDescriptorTable_NVN::UnregisterSamplerDescriptors(const uint* ids, uint count) {
  if (count != 0) {
    mMutex.Lock();
    for (uint i = 0; i < count; ++i) {
      if (ids[i] != CGraphicsHandleIndexer_NVN::kInvalidId) {
        mSamplerIds.FreeId(ids[i]);
      }
    }
    mMutex.Unlock();
  }
  return true;
}

bool CGraphicsDescriptorTable_NVN::RegisterTextures(CGraphicsTextureToken_NVN* textures,
                                                    uint count) {
  mMutex.Lock();
  bool result = true;
  for (uint i = 0; i < count; ++i) {
    CGraphicsTextureToken_NVN& texture = textures[i];
    const uint id = mTextureIds.AllocId();
    if (id == CGraphicsHandleIndexer_NVN::kInvalidId) {
      rs_nvn_error("Failed to register new texture! Ran out of descriptor ids? Reserved: %u, Max: "
                   "%u, Used: %u\n",
                   mTextureIds.GetFirst(), mTextureIds.GetCount(), mTextureIds.GetNumTaken());
      result = false;
      break;
    }
    const NVNtexture* const nvnTexture = texture.TextureNVN();
    pfnc_nvnTexturePoolRegisterTexture(&mTextures, int(id), nvnTexture, &texture.TextureViewNVN());
    texture.SetDescriptorId(id);
  }
  mMutex.Unlock();
  return result;
}

bool CGraphicsDescriptorTable_NVN::UnregisterTextureDescriptors(const uint* ids, uint count) {
  if (count != 0) {
    mMutex.Lock();
    for (uint i = 0; i < count; ++i) {
      if (ids[i] != CGraphicsHandleIndexer_NVN::kInvalidId) {
        mTextureIds.FreeId(ids[i]);
      }
    }
    mMutex.Unlock();
  }
  return true;
}

void CGraphicsDescriptorTable_NVN::Destroy() {
  CFrameDelayedKiller_NVN::AddPoolAlloc(mMemory);
  mMemory = rstl::ncrc_ptr< IGraphicsPoolAlloc >();
}
