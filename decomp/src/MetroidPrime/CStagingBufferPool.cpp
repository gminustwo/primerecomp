#include "MetroidPrime/CStagingBufferPool.hpp"

#include "Kyoto/Graphics/CGraphicsTextureBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"

CStagingBufferPool::~CStagingBufferPool() {}

bool CStagingBufferPool::IsInit() const { return !mPending.empty() || !mFree.empty(); }

void CStagingBufferPool::InitForExpectedTexture(const CGraphicsTextureToken& texture) {
  const int kBuffers = 3;
  mFree.reserve(kBuffers);
  mPending.reserve(kBuffers);
  for (int i = 0; i < kBuffers; ++i) {
    TBuffer buffer = CGraphicsTokenFactory::BuildTextureBufferToken();
    buffer->InitForTexture(texture);
    mFree.push_back(rstl::move(buffer));
  }
}

CStagingBufferPool::TBuffer CStagingBufferPool::Acquire() {
  if (mFree.empty()) {
    const TBuffer buffer = CGraphicsTokenFactory::BuildTextureBufferToken();
    mPending.reserve(mPending.size() + 1);
    mPending.push_back(buffer);
    return buffer;
  }
  const TBuffer buffer = mFree[mFree.size() - 1];
  mFree.pop_back();
  mPending.reserve(mPending.size() + 1);
  mPending.push_back(buffer);
  return buffer;
}

CStagingBufferPool::TBuffer CStagingBufferPool::RetrieveCompleted() {
  if (mPending.empty()) {
    return TBuffer();
  }
  const TBuffer buffer = mPending[0];
  if (buffer->HasPendingTransfer()) {
    return TBuffer();
  }
  mPending.erase(mPending.begin(), mPending.begin() + 1);
  mFree.reserve(mFree.size() + 1);
  mFree.push_back(buffer);
  return buffer;
}

CStagingBufferPool::TBuffer CStagingBufferPool::RetrieveLastCompleted() {
  TBuffer last;
  for (TBuffer buffer = RetrieveCompleted(); buffer.get() != nullptr; buffer = RetrieveCompleted()) {
    last = buffer;
  }
  return last;
}
