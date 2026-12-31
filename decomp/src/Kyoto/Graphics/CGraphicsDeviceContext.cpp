#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"

#include "Kyoto/Graphics/CGraphicsConstantBufferToken.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGraphicsDeviceContext::CGraphicsDeviceContext()
: mType(kT_Invalid), mViewport(0, 0, 0, 0), mSampleShading(kSSh_Default) {}

CGraphicsDeviceContext::~CGraphicsDeviceContext() {}

void CGraphicsDeviceContext::CachedSharedBuffer(
    const void* cache, uint index, const rstl::ncrc_ptr< CGraphicsConstantBufferToken >& buffer) {
  for (int i = 0; i < mSharedBufferKeys.size(); ++i) {
    if (mSharedBufferKeys[i].mCache == cache && mSharedBufferKeys[i].mIndex == index) {
      mSharedBuffers[i] = buffer;
    }
  }
  SSharedBufferKey key;
  key.mCache = cache;
  key.mIndex = index;
  rstl::reserve_by_doubling(mSharedBufferKeys, mSharedBufferKeys.size() + 1ul, 1);
  mSharedBufferKeys.push_back(key);
  rstl::reserve_by_doubling(mSharedBuffers, mSharedBuffers.size() + 1ul, 1);
  mSharedBuffers.push_back(buffer);
}

void CGraphicsDeviceContext::UncacheSharedBuffer(const void* cache, uint index) {
  for (int i = 0; i < mSharedBufferKeys.size(); ++i) {
    if (mSharedBufferKeys[i].mCache != cache || mSharedBufferKeys[i].mIndex != index) {
      continue;
    }
    // The last one takes its place.
    if (mSharedBufferKeys.size() != i) {
      mSharedBufferKeys[i] = rstl::move(mSharedBufferKeys.back());
      mSharedBufferKeys.pop_back();
    }
    if (mSharedBuffers.size() != i) {
      mSharedBuffers[i] = rstl::move(mSharedBuffers.back());
      mSharedBuffers.pop_back();
    }
    return;
  }
}

rstl::ncrc_ptr< CGraphicsConstantBufferToken >
CGraphicsDeviceContext::GetCachedSharedBuffer(const void* cache, uint index) {
  for (int i = 0; i < mSharedBufferKeys.size(); ++i) {
    if (mSharedBufferKeys[i].mCache == cache && mSharedBufferKeys[i].mIndex == index) {
      return mSharedBuffers[i];
    }
  }
  return rstl::ncrc_ptr< CGraphicsConstantBufferToken >();
}

void CGraphicsDeviceContext::InitializeBase(EType type) { mType = type; }

ESampleShading CGraphicsDeviceContext::GetSampleShading() const { return mSampleShading; }

void CGraphicsDeviceContext::SyncGlobalConstantBufferCaches(const CGraphicsDeviceContext& other) {
  mTransformCache = other.mTransformCache;
  mTransformCache.MarkChanged();
  mSystemValues = other.mSystemValues;
  mSystemValues.MarkChanged();
  mLightProbes = other.mLightProbes;
  mLightProbes.mChanged = true;
}

void CGraphicsDeviceContext::ValidateForEndDeferredRendering() {}
