#include "Kyoto/Audio/CMappedAudio.hpp"

#include "Kyoto/Audio/CAudioMemoryPool.hpp"

CMappedAudio::CMappedAudio(CAudioMemoryPool& pool, void* memory, size_t len)
: mPool(pool)
, mOffset(static_cast< uchar* >(memory) - static_cast< const uchar* >(pool.GetMemoryBegin()))
, mSize(len) {}

CMappedAudio::~CMappedAudio() {}

bool CMappedAudio::HasAttachBeenRequested() const { return mPool.HasAttachBeenRequested(); }

bool CMappedAudio::IsRequestingAttach() const { return mPool.IsRequestingAttach(); }

bool CMappedAudio::IsAttached() const { return mPool.IsAttached(); }

bool CMappedAudio::IsRequestingDetach() const { return mPool.IsRequestingDetach(); }

bool CMappedAudio::IsDetached() const { return mPool.IsDetached(); }

bool CMappedAudio::Contains(const void* ptr) const {
  const uchar* begin = static_cast< const uchar* >(mPool.GetMemoryBegin()) + mOffset;
  return ptr >= begin && ptr < begin + mSize;
}

size_t CMappedAudio::GetSize() const { return mSize; }

const void* CMappedAudio::GetAddress() const {
  return static_cast< const uchar* >(mPool.GetMemoryBegin()) + mOffset;
}

void* CMappedAudio::Write(size_t offset, const void* data, size_t len) {
  if (len + offset > mSize) {
    return nullptr;
  }
  return mPool.Write(mOffset + offset, data, len);
}

void* CMappedAudio::Address() {
  return const_cast< uchar* >(static_cast< const uchar* >(mPool.GetMemoryBegin())) + mOffset;
}

bool CMappedAudio::IsType(EType type) const { return type == kMT_Audio; }
