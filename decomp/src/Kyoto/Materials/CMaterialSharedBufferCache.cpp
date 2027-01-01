#include "Kyoto/Materials/CMaterialSharedBufferCache.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CShader.hpp"
#include "Kyoto/Graphics/CShaderMaterial.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Threads/CScopedReaderLock.hpp"

// Room for one more, at least twice what there was.
template < typename T >
static inline void make_room(rstl::vector< T >& items) {
  const ulong needed = ulong(long(items.size())) + 1;
  if (needed > ulong(long(items.capacity()))) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}

CMaterialSharedBufferCache::CMaterialSharedBufferCache(
    EStorage storage, const rstl::ncrc_ptr< IShaderSharedBufferCache >& global)
: mStorage(storage), mGlobal(global) {}

CMaterialSharedBufferCache::~CMaterialSharedBufferCache() {}

uint CMaterialSharedBufferCache::AddControlShader(CShader& shader,
                                                  const NShaderCore::SConstantBuffer& buffer,
                                                  uint slot) {
  const int storage = (buffer.mFlags & NShaderCore::kCBF_SharedByAll) != 0 ? kS_Global : kS_Material;
  if (storage > mStorage && mGlobal) {
    return mGlobal->AddControlShader(shader, buffer, slot);
  }
  CScopedWriterLock lock(mLock);
  for (int i = 0; i < mBuffers.size(); ++i) {
    if (mBuffers[i].IsFor(buffer)) {
      mBuffers[i].mControls.push_back(SSharedBufferControl(slot, &shader));
      return MakeHandle(i);
    }
  }
  make_room(mBuffers);
  mBuffers.push_back(SSharedBufferInfo(buffer, slot, &shader));
  return MakeHandle(mBuffers.size() - 1);
}

void CMaterialSharedBufferCache::RemoveControlShader(CShader& shader) {
  if (mGlobal) {
    mGlobal->RemoveControlShader(shader);
  }
  CScopedWriterLock lock(mLock);
  for (int i = 0; i < mBuffers.size(); ++i) {
    rstl::listpool< SSharedBufferControl, 64 >& controls = mBuffers[i].mControls;
    for (rstl::listpool< SSharedBufferControl, 64 >::iterator it = controls.begin();
         it != controls.end();) {
      if (it->mShader == &shader) {
        it = controls.erase(it);
      } else {
        ++it;
      }
    }
  }
}

bool CMaterialSharedBufferCache::BindCacheData(CGraphicsDeviceContext& context,
                                               const CMaterialInstance& instance,
                                               TMaterialDataMask mask) const {
  bool bound = mGlobal ? mGlobal->BindCacheData(context, instance, mask) : true;
  const TMaterialFlags flags = instance.GetFlags();
  mask.Keep(instance.GetDataMask());
  CScopedReaderLock lock(mLock);
  for (uint i = 0; i < uint(mBuffers.size()); ++i) {
    const SSharedBufferInfo& info = mBuffers[i];
    if (info.mControls.empty() || !(mask == info.mBuffer.mMaterialData) ||
        flags.GetBits() != info.mBuffer.mMaterialFlags.GetBits()) {
      continue;
    }
    const SSharedBufferControl& control = info.mControls.back();
    const CShaderMaterial material(instance);
    rstl::ncrc_ptr< CGraphicsConstantBufferToken > token;
    AllocConstantBuffer(info, token);
    if (!token || !control.mShader->SetupForCache(context, material, *token, control.mSlot)) {
      bound = false;
      break;
    }
    context.CachedSharedBuffer(this, i, token);
  }
  return bound;
}

void CMaterialSharedBufferCache::AllocConstantBuffer(
    const SSharedBufferInfo& info, rstl::ncrc_ptr< CGraphicsConstantBufferToken >& out) const {
  CMutex& mutex = *info.mMutex;
  mutex.Lock();
  for (const rstl::ncrc_ptr< CGraphicsConstantBufferToken >& token : info.mTokens) {
    if (token.unique()) {
      out = token;
      mutex.Unlock();
      return;
    }
  }
  if (CGraphicsServerDevice::CreateConstantBuffer(out, info.mBuffer.mSize)) {
    make_room(info.mTokens);
    info.mTokens.push_back(out);
  } else {
    out = rstl::ncrc_ptr< CGraphicsConstantBufferToken >();
  }
  mutex.Unlock();
}

bool CMaterialSharedBufferCache::UnbindCacheData(CGraphicsDeviceContext& context,
                                                 const CMaterialInstance& instance,
                                                 TMaterialDataMask mask) const {
  const bool unbound = mGlobal ? mGlobal->UnbindCacheData(context, instance, mask) : true;
  CScopedReaderLock lock(mLock);
  for (uint i = 0; i < uint(mBuffers.size()); ++i) {
    context.UncacheSharedBuffer(this, i);
  }
  return unbound;
}

rstl::ncrc_ptr< CGraphicsConstantBufferToken >
CMaterialSharedBufferCache::GetCachedBuffer(CGraphicsDeviceContext& context, uint handle) const {
  if (int(handle & 1) > mStorage && mGlobal) {
    return mGlobal->GetCachedBuffer(context, handle);
  }
  CScopedReaderLock lock(mLock);
  return context.GetCachedSharedBuffer(this, handle >> 1);
}

CMaterialSharedBufferCache::SSharedBufferControl::SSharedBufferControl(uint slot,
                                                                       const CShader* shader)
: mSlot(slot), mShader(shader) {}

CMaterialSharedBufferCache::SSharedBufferInfo::SSharedBufferInfo(
    const NShaderCore::SConstantBuffer& buffer, uint slot, const CShader* shader)
: mBuffer(buffer), mMutex(NEW CMutex(CMutex::kR_Yes)) {
  mControls.push_back(SSharedBufferControl(slot, shader));
}
