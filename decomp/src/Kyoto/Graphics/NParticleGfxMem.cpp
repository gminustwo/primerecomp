#include "Kyoto/Graphics/NParticleGfxMem.hpp"

#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"

namespace NParticleGfxMem {

static const uint skChunkSize = 0x200000;

SData sData;
NGraphicsServerCmdProc::SStatusChangedCallback sDeviceChangedCallback(&graphics_device_status_changed_callback);

SData::~SData() {}

static inline void release(SBufferChunk& chunk) {
  chunk.mLock.clear();
  __atomic_store_n(&chunk.mBusy, 0, __ATOMIC_RELEASE);
}

static inline void reopen(SBufferChunk& chunk) {
  chunk.mUsed = 0;
  chunk.mState = SBufferChunk::kS_Open;
}

void begin_frame() {}

void end_frame(CGraphicsDeviceContext& context) {
  for (SBufferChunk& chunk : sData.mChunks) {
    release(chunk);
    if (chunk.mState == SBufferChunk::kS_Waiting) {
      if (chunk.mEvent->IsComplete(context)) {
        reopen(chunk);
      }
    } else if (chunk.mState == SBufferChunk::kS_Full) {
      if (chunk.mEvent.get() != nullptr) {
        chunk.mEvent->Submit(context);
        chunk.mState = SBufferChunk::kS_Waiting;
      } else {
        reopen(chunk);
      }
    }
  }
}

void before_shutdown() { sData.mChunks.clear(); }

CScopedAlloc::CScopedAlloc(CGraphicsDeviceContext& context, CAlloc* alloc, uint size, uint alignment)
: mContext(context), mAlloc(alloc) {
  *mAlloc = open_alloc(context, size, alignment);
}

CAlloc open_alloc(CGraphicsDeviceContext& context, uint size, uint alignment) {
  if (size != 0 && size <= skChunkSize) {
    for (int i = 0; i < sData.mChunks.size(); ++i) {
      SBufferChunk& chunk = sData.mChunks[i];
      if (__atomic_exchange_n(&chunk.mBusy, 1, __ATOMIC_ACQ_REL) != 0) {
        continue;
      }
      if (chunk.mState != SBufferChunk::kS_Waiting) {
        const uint offset = (chunk.mUsed + (alignment - 1)) & -alignment;
        if (offset + size <= skChunkSize) {
          if (chunk.mBuffer.get() == nullptr) {
            initialize_buffer_chunk(chunk, skChunkSize);
          }
          SGraphicsBufferLockRange range;
          range.mOffset = (chunk.mUsed + (alignment - 1)) & -alignment;
          range.mSize = size;
          chunk.mUsed = range.mOffset + size;
          chunk.mLock.emplace(kBLT_WriteNoOverlap, range);
          if (!chunk.mBuffer->LockBuffer(context, *chunk.mLock)) {
            break;
          }
          CAlloc alloc;
          alloc.mChunk = i;
          alloc.mData = static_cast< uchar* >(chunk.mLock->mData);
          alloc.mOffset = range.mOffset;
          return alloc;
        }
        chunk.mState = SBufferChunk::kS_Full;
      }
      __atomic_store_n(&chunk.mBusy, 0, __ATOMIC_RELEASE);
    }
  }
  return CAlloc();
}

CScopedAlloc::~CScopedAlloc() {
  if (mAlloc->mData != nullptr) {
    close_alloc(mContext, *mAlloc);
    mAlloc->mData = nullptr;
  }
}

void close_alloc(CGraphicsDeviceContext& context, CAlloc& alloc) {
  if (alloc.mChunk != -1) {
    SBufferChunk& chunk = sData.mChunks[alloc.mChunk];
    chunk.mBuffer->UnlockBuffer(context, *chunk.mLock);
    release(chunk);
  }
}

bool graphics_device_status_changed_callback(NGraphicsServerCmdProc::EDeviceStatus status) {
  switch (status) {
  case NGraphicsServerCmdProc::kDS_EndFrame:
    if (__atomic_fetch_add(&sData.mUsers, 1, __ATOMIC_ACQ_REL) > 0) {
      end_frame(CGraphicsServerDevice::DefaultContext());
    }
    __atomic_sub_fetch(&sData.mUsers, 1, __ATOMIC_ACQ_REL);
    break;
  case NGraphicsServerCmdProc::kDS_Shutdown:
    before_shutdown();
    break;
  default:
    break;
  }
  return true;
}

void add_ref() {
  if (__atomic_fetch_add(&sData.mUsers, 1, __ATOMIC_ACQ_REL) == 0) {
    NGraphicsServerCmdProc::add_status_changed_callback(&sDeviceChangedCallback);
    sData.mChunks.resize(32);
  }
}

void dec_ref() {
  if (__atomic_sub_fetch(&sData.mUsers, 1, __ATOMIC_ACQ_REL) == 0) {
    NGraphicsServerCmdProc::remove_status_changed_callback(&sDeviceChangedCallback);
    sData.mChunks.clear();
  }
}

void initialize_buffer_chunk(SBufferChunk& chunk, uint size) {
  if (chunk.mBuffer.get() == nullptr) {
    SBuildBufferParams params(kBT_1, CBufferCPUAccess(2), CBufferViews(1), rstl::auto_ptr< uchar >(), size);
    chunk.mBuffer = CGraphicsUtil::BuildBufferFromParams(params);
    chunk.mUsed = 0;
  }
  if (chunk.mEvent.get() == nullptr) {
    chunk.mEvent = CGraphicsTokenFactory::BuildEventToken();
  }
}

const CGraphicsBufferToken* buffer_for_alloc(const CAlloc& alloc) {
  return alloc.mChunk != -1 ? sData.mChunks[alloc.mChunk].mBuffer.get() : nullptr;
}

} // namespace NParticleGfxMem
