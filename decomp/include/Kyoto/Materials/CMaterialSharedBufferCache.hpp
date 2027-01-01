#pragma once

#include "Kyoto/Graphics/IShaderSharedBufferCache.hpp"
#include "Kyoto/Graphics/NShaderCore.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "rstl/listpool.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The shared buffers of one material's shaders, or of all materials' shaders.
class CMaterialSharedBufferCache : public IShaderSharedBufferCache {
public:
  enum EStorage : int { kS_Material, kS_Global };

  // What isn't this one's storage goes to the other cache.
  CMaterialSharedBufferCache(EStorage storage,
                             const rstl::ncrc_ptr< IShaderSharedBufferCache >& global);
  ~CMaterialSharedBufferCache() override;

  uint AddControlShader(CShader& shader, const NShaderCore::SConstantBuffer& buffer,
                        uint slot) override;
  void RemoveControlShader(CShader& shader) override;
  bool BindCacheData(CGraphicsDeviceContext& context, const CMaterialInstance& instance,
                     TMaterialDataMask mask) const override;
  bool UnbindCacheData(CGraphicsDeviceContext& context, const CMaterialInstance& instance,
                       TMaterialDataMask mask) const override;
  rstl::ncrc_ptr< CGraphicsConstantBufferToken > GetCachedBuffer(CGraphicsDeviceContext& context,
                                                                 uint handle) const override;

private:
  // A shader that can fill in the buffer.
  struct SSharedBufferControl {
    SSharedBufferControl(uint slot, const CShader* shader);

    uint mSlot;
    const CShader* mShader;
  };
  struct SSharedBufferInfo {
    SSharedBufferInfo(const NShaderCore::SConstantBuffer& buffer, uint slot,
                      const CShader* shader);

    inline bool IsFor(const NShaderCore::SConstantBuffer& buffer) const {
      return buffer.x0_ == mBuffer.x0_ && buffer.mSize == mBuffer.mSize &&
             buffer.mMaterialData == mBuffer.mMaterialData &&
             buffer.mMaterialFlags.GetBits() == mBuffer.mMaterialFlags.GetBits();
    }

    NShaderCore::SConstantBuffer mBuffer;
    rstl::listpool< SSharedBufferControl, 64 > mControls;
    mutable rstl::vector< rstl::ncrc_ptr< CGraphicsConstantBufferToken > > mTokens;
    rstl::single_ptr< CMutex > mMutex; // for the tokens
  };
  CHECK_SIZEOF(SSharedBufferInfo, 0x68);

  // One that nobody uses now, or a new one; null when there can't be one.
  void AllocConstantBuffer(const SSharedBufferInfo& info,
                           rstl::ncrc_ptr< CGraphicsConstantBufferToken >& out) const;
  inline uint MakeHandle(int index) const { return uint(index * 2) | (mStorage & 1); }

  EStorage mStorage;
  rstl::ncrc_ptr< IShaderSharedBufferCache > mGlobal;
  rstl::vector< SSharedBufferInfo > mBuffers;
  mutable CReaderWriterLock mLock;
};
CHECK_SIZEOF(CMaterialSharedBufferCache, 0x60);
