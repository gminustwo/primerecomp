#include "Kyoto/Graphics/CGraphicsLockableBuffer_NVN.hpp"

#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGraphicsLockableBuffer_NVN::CGraphicsLockableBuffer_NVN()
: mAccess(), mLockType(kLT_None), mFlags(0) {}

CGraphicsLockableBuffer_NVN::~CGraphicsLockableBuffer_NVN() { Destroy(); }

void CGraphicsLockableBuffer_NVN::Destroy() {
  DestroyCurrentBuffer();
  mCache.ClearCachedBuffers();
  mLockType = kLT_None;
}

bool CGraphicsLockableBuffer_NVN::AllocBuffer(CGraphicsDevice_NVN& device, uint size,
                                              NVNUtil::TAccess access,
                                              const SGraphicsAllocCtx& context,
                                              const SGraphicsPoolAttrs& attrs, const uchar* data,
                                              uint dataSize) {
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, uint(NVNUtil::get_buffer_alignment(access)), context, attrs);
  return CreateBufferFromMemory(device, memory, access, data, dataSize);
}

bool CGraphicsLockableBuffer_NVN::CreateBufferFromMemory(
    CGraphicsDevice_NVN& device, const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory,
    NVNUtil::TAccess access, const uchar* data, uint dataSize) {
  DestroyCurrentBuffer();
  if (memory.get() == nullptr || dataSize > memory->GetSize()) {
    return false;
  }
  if (data != nullptr && dataSize != 0 && !memory->CopyFrom(data, dataSize, 0, true)) {
    return false;
  }
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  mBuffer = rstl::allocate_ncrc_ptr< NVNManaged::CBuffer >(TGraphicsAllocator());
  if (!mBuffer->Init(device, builder, memory, memory->GetSize())) {
    return false;
  }
  mAccess = access;
  if (mFlags & kF_Cached) {
    mCache.AddCachedBuffer(mBuffer);
  }
  return true;
}

void* CGraphicsLockableBuffer_NVN::LockBufferForRead(const SGraphicsBufferLockRange& range) {
  const NVNManaged::CBuffer* const buffer = mBuffer.get();
  if (buffer == nullptr || !buffer->IsValid() || !(mFlags & kF_Readable)) {
    return nullptr;
  }
  uchar* const pointer = static_cast< uchar* >(buffer->GetPointer());
  if (pointer == nullptr) {
    return nullptr;
  }
  if (buffer->GetMemory()->GetAttrs().mFlags & SGraphicsPoolAttrs::kF_CpuCached) {
    buffer->GetMemory()->Invalidate(range.mOffset, range.mSize);
  }
  mLockType = kLT_Read;
  return pointer + range.mOffset;
}

void* CGraphicsLockableBuffer_NVN::LockBufferForReadNoFlush(const SGraphicsBufferLockRange& range) {
  const NVNManaged::CBuffer* const buffer = mBuffer.get();
  if (buffer == nullptr || !buffer->IsValid() || !(mFlags & kF_Readable)) {
    return nullptr;
  }
  uchar* const pointer = static_cast< uchar* >(buffer->GetPointer());
  if (pointer == nullptr) {
    return nullptr;
  }
  mLockType = kLT_Read;
  return pointer + range.mOffset;
}

void* CGraphicsLockableBuffer_NVN::LockBufferForWriteDiscard(
    CGraphicsDevice_NVN& device, const SGraphicsBufferLockRange& range) {
  if (mBuffer.get() == nullptr || !mBuffer->IsValid() || !(mFlags & kF_Writable)) {
    return nullptr;
  }
  if (!ReplaceBuffer(device, nullptr, uint(mBuffer->GetSize()))) {
    return nullptr;
  }
  uchar* const pointer = static_cast< uchar* >(mBuffer->GetPointer());
  if (pointer == nullptr) {
    return nullptr;
  }
  mLockType = kLT_WriteDiscard;
  return pointer + range.mOffset;
}

bool CGraphicsLockableBuffer_NVN::ReplaceBuffer(CGraphicsDevice_NVN& device, const uchar* data,
                                                uint size) {
  // Stays valid: the killer keeps the old buffer for now.
  const NVNManaged::CBuffer* const old = mBuffer.get();
  if (old->GetMemory().get() != nullptr && old->GetMemory()->GetSize() != size) {
    mCache.ClearCachedBuffers();
  }
  if (mFlags & kF_Cached) {
    const rstl::ncrc_ptr< NVNManaged::CBuffer > cached = mCache.GetCachedBuffer();
    if (cached.get() != nullptr) {
      if (data != nullptr && size != 0 && cached->GetMemory().get() != nullptr &&
          !cached->GetMemory()->CopyFrom(data, size, 0, true)) {
        return false;
      }
      CFrameDelayedKiller_NVN::AddBuffer(mBuffer);
      mBuffer = cached;
      return true;
    }
  }
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, uint(NVNUtil::get_buffer_alignment(mAccess)), old->GetMemory()->GetContext(),
      old->GetMemory()->GetAttrs());
  return CreateBufferFromMemory(device, memory, mAccess, data, size);
}

void* CGraphicsLockableBuffer_NVN::LockBufferForWriteNoOverlap(
    const SGraphicsBufferLockRange& range) {
  const NVNManaged::CBuffer* const buffer = mBuffer.get();
  if (buffer == nullptr || !buffer->IsValid() || !(mFlags & kF_Writable)) {
    return nullptr;
  }
  uchar* const pointer = static_cast< uchar* >(buffer->GetPointer());
  if (pointer == nullptr) {
    return nullptr;
  }
  mLockType = kLT_WriteNoOverlap;
  return pointer + range.mOffset;
}

void CGraphicsLockableBuffer_NVN::UnlockBuffer(const SGraphicsBufferLockRange& range) {
  if (mLockType == kLT_WriteDiscard || mLockType == kLT_WriteNoOverlap) {
    const NVNManaged::CBuffer* const buffer = mBuffer.get();
    if (buffer->GetMemory()->GetAttrs().mFlags & SGraphicsPoolAttrs::kF_CpuCached) {
      buffer->GetMemory()->Flush(range.mOffset, range.mSize);
    }
  }
  mLockType = kLT_None;
}

void CGraphicsLockableBuffer_NVN::DestroyCurrentBuffer() {
  if (mBuffer.get() != nullptr) {
    CFrameDelayedKiller_NVN::AddBuffer(mBuffer);
    mBuffer = rstl::ncrc_ptr< NVNManaged::CBuffer >();
  }
}

bool CGraphicsLockableBuffer_NVN::IsValidLockRange(const SGraphicsBufferLockRange& range) const {
  const ulong size = mBuffer.get() != nullptr ? mBuffer->GetSize() : 0;
  return range.mOffset + range.mSize <= size;
}

bool CGraphicsLockableBuffer_NVN::AssignBuffer(
    const rstl::ncrc_ptr< NVNManaged::CBuffer >& buffer, NVNUtil::TAccess access) {
  if (buffer.get() == nullptr) {
    return false;
  }
  if (mBuffer.get() != nullptr) {
    if (mBuffer->GetMemory().get() != nullptr &&
        buffer->GetMemory()->GetSize() != mBuffer->GetMemory()->GetSize()) {
      mCache.ClearCachedBuffers();
    }
    DestroyCurrentBuffer();
  }
  mAccess = access;
  mBuffer = buffer;
  if (mFlags & kF_Cached) {
    mCache.AddCachedBuffer(mBuffer);
  }
  return true;
}

CGraphicsBufferCache_NVN::CGraphicsBufferCache_NVN() {}

CGraphicsBufferCache_NVN::~CGraphicsBufferCache_NVN() { ClearCachedBuffers(); }

void CGraphicsBufferCache_NVN::ClearCachedBuffers() {
  for (int i = 0; i < mBuffers.size(); ++i) {
    CFrameDelayedKiller_NVN::AddBuffer(mBuffers[i]);
  }
  mBuffers = rstl::growable_reserved_vector< rstl::ncrc_ptr< NVNManaged::CBuffer >, 3,
                                             TGraphicsAllocator >();
}

rstl::ncrc_ptr< NVNManaged::CBuffer > CGraphicsBufferCache_NVN::GetCachedBuffer() const {
  for (int i = 0; i < mBuffers.size(); ++i) {
    if (mBuffers[i].unique()) {
      return mBuffers[i];
    }
  }
  return rstl::ncrc_ptr< NVNManaged::CBuffer >();
}

void CGraphicsBufferCache_NVN::AddCachedBuffer(
    const rstl::ncrc_ptr< NVNManaged::CBuffer >& buffer) {
  rstl::reserve_by_doubling(mBuffers, ulong(long(mBuffers.size()) + 1), 1);
  mBuffers.push_back(buffer);
}
