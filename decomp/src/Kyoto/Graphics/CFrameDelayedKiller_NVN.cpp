#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Graphics/CGraphicsDescriptorTable_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "nvn/nvn.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/vector.hpp"

// What the game's symbols don't name is named here by what it does.
namespace {

// What only one had.
struct SOwned {
  void Reserve(ulong count) {
    mBuffers.reserve(count);
    mTextures.reserve(count);
    mSamplers.reserve(count);
    mPrograms.reserve(count);
    mTextureDescriptors.reserve(count);
    mSamplerDescriptors.reserve(count);
    mWindows.reserve(2);
  }

  void operator=(SOwned&& other) {
    mBuffers = rstl::move(other.mBuffers);
    mTextures = rstl::move(other.mTextures);
    mSamplers = rstl::move(other.mSamplers);
    mPrograms = rstl::move(other.mPrograms);
    mWindows = rstl::move(other.mWindows);
    mTextureDescriptors = rstl::move(other.mTextureDescriptors);
    mSamplerDescriptors = rstl::move(other.mSamplerDescriptors);
  }

  rstl::vector< rstl::single_ptr< NVNManaged::CBuffer >, TGraphicsAllocator > mBuffers;
  rstl::vector< rstl::single_ptr< NVNManaged::CTexture >, TGraphicsAllocator > mTextures;
  rstl::vector< rstl::single_ptr< NVNManaged::CSampler >, TGraphicsAllocator > mSamplers;
  rstl::vector< rstl::single_ptr< NVNManaged::CProgram >, TGraphicsAllocator > mPrograms;
  rstl::vector< rstl::single_ptr< NVNManaged::CWindow >, TGraphicsAllocator > mWindows;
  rstl::vector< uint, TGraphicsAllocator > mTextureDescriptors;
  rstl::vector< uint, TGraphicsAllocator > mSamplerDescriptors;
};

struct SShared {
  void Reserve(ulong count) {
    mBuffers.reserve(count);
    mMemory.reserve(count);
  }

  rstl::vector< rstl::ncrc_ptr< NVNManaged::CBuffer >, TGraphicsAllocator > mBuffers;
  rstl::vector< rstl::ncrc_ptr< IGraphicsPoolAlloc >, TGraphicsAllocator > mMemory;
};

// What was given up while a frame was made, and when the graphics card is done with the frame.
struct SFrame {
  inline SFrame() : mSubmitted(false) {}

  SOwned mOwned;
  SShared mShared;
  NVNsync mSync;
  bool mSubmitted;
};
CHECK_SIZEOF(SFrame, 0xd8);

struct SState {
  int mFrame; // the one that is being made
  rstl::optional_object< CMutex > mMutex;
  SFrame mDone; // no longer used: destroyed little by little
  SFrame mFrames[2];
};
CHECK_SIZEOF(SState, 0x2b0);

} // namespace

static SState sState;

static void FlushFrame(SFrame& frame, bool all);

void CFrameDelayedKiller_NVN::Initialize(CGraphicsDevice_NVN& device, NVNqueue& queue) {
  sState.mMutex.emplace(CMutex::kR_Yes);
  for (SFrame& frame : sState.mFrames) {
    frame.mOwned.Reserve(0x400);
    frame.mShared.Reserve(0x400);
    device.InitializeSync(frame.mSync);
    frame.mSubmitted = false;
  }
  sState.mDone.mOwned.Reserve(0x400);
  sState.mDone.mShared.Reserve(0x400);
  StallAndFlushAllAllocations(queue);
}

void CFrameDelayedKiller_NVN::StallAndFlushAllAllocations(NVNqueue& queue) {
  pfnc_nvnQueueFinish(&queue);
  sState.mMutex->Lock();
  for (SFrame& frame : sState.mFrames) {
    FlushFrame(frame, true);
  }
  sState.mMutex->Unlock();
}

void CFrameDelayedKiller_NVN::Shutdown(NVNqueue& queue) {
  StallAndFlushAllAllocations(queue);
  for (SFrame& frame : sState.mFrames) {
    frame.mOwned = SOwned();
    frame.mShared = SShared();
    pfnc_nvnSyncFinalize(&frame.mSync);
  }
  sState.mDone.mOwned = SOwned();
  sState.mDone.mShared = SShared();
  sState.mMutex.clear();
}

bool CFrameDelayedKiller_NVN::IsInitialized() { return false; } // whatever it is

template < typename T >
static inline void MoveItems(T& to, T& from) {
  rstl::reserve_by_doubling(to, ulong(to.size()) + from.size(), from.size());
  for (typename T::iterator it = from.begin(); it != from.end(); ++it) {
    to.push_back(rstl::move(*it));
  }
  from.clear();
}

template < typename T >
static inline void DestroyItems(T& items, long start, float seconds) {
  while (CStopwatch::ToSeconds(CStopwatch::Now() - start) < seconds && !items.empty()) {
    items.pop_back();
  }
}

static void FlushFrame(SFrame& frame, bool all) {
  CGraphicsDescriptorTable_NVN* descriptors = CGraphicsServerDevice::NVN_DescriptorTable();
  if (descriptors != nullptr) {
    descriptors->UnregisterTextureDescriptors(frame.mOwned.mTextureDescriptors.data(),
                                              frame.mOwned.mTextureDescriptors.size());
    frame.mOwned.mTextureDescriptors.clear();
    descriptors->UnregisterSamplerDescriptors(frame.mOwned.mSamplerDescriptors.data(),
                                              frame.mOwned.mSamplerDescriptors.size());
    frame.mOwned.mSamplerDescriptors.clear();
  }
  MoveItems(sState.mDone.mOwned.mWindows, frame.mOwned.mWindows);
  MoveItems(sState.mDone.mOwned.mBuffers, frame.mOwned.mBuffers);
  MoveItems(sState.mDone.mOwned.mTextures, frame.mOwned.mTextures);
  MoveItems(sState.mDone.mOwned.mSamplers, frame.mOwned.mSamplers);
  MoveItems(sState.mDone.mOwned.mPrograms, frame.mOwned.mPrograms);
  MoveItems(sState.mDone.mShared.mBuffers, frame.mShared.mBuffers);
  MoveItems(sState.mDone.mShared.mMemory, frame.mShared.mMemory);

  const long start = CStopwatch::Now();
  const float seconds = all ? 10000.f : 0.002f;
  DestroyItems(sState.mDone.mOwned.mWindows, start, seconds);
  DestroyItems(sState.mDone.mOwned.mBuffers, start, seconds);
  DestroyItems(sState.mDone.mOwned.mTextures, start, seconds);
  DestroyItems(sState.mDone.mOwned.mSamplers, start, seconds);
  DestroyItems(sState.mDone.mOwned.mPrograms, start, seconds);
  DestroyItems(sState.mDone.mShared.mBuffers, start, seconds);
  DestroyItems(sState.mDone.mShared.mMemory, start, seconds);
}

void CFrameDelayedKiller_NVN::InitializeFrame() {
  sState.mMutex->Lock();
  sState.mFrame = (sState.mFrame + 1) & 1;
  SFrame& frame = sState.mFrames[sState.mFrame];
  if (frame.mSubmitted) {
    NVNUtil::is_sync_complete(frame.mSync);
    NVNUtil::wait_until_sync_complete(frame.mSync);
  }
  FlushFrame(frame, false);
  sState.mMutex->Unlock();
}

void CFrameDelayedKiller_NVN::FinalizeFrame(NVNqueue& queue) {
  sState.mMutex->Lock();
  SFrame& frame = sState.mFrames[sState.mFrame];
  pfnc_nvnQueueFenceSync(&queue, &frame.mSync, 0, 1);
  frame.mSubmitted = true;
  sState.mMutex->Unlock();
}

template < typename T >
static inline void AddDescriptors(T& to, const uint* ids, uint count) {
  rstl::reserve_by_doubling(to, ulong(to.size()) + count, count);
  for (uint i = 0; i < count; ++i) {
    if (ids[i] != uint(-1)) {
      to.push_back(ids[i]);
    }
  }
}

template < typename T, typename U >
static inline void AddItem(T& to, U&& item) {
  rstl::reserve_by_doubling(to, to.size() + 1ul, 1);
  to.push_back(rstl::forward< U >(item));
}

void CFrameDelayedKiller_NVN::AddTextureDescriptors(const uint* ids, uint count) {
  if (count != 0) {
    sState.mMutex->Lock();
    AddDescriptors(sState.mFrames[sState.mFrame].mOwned.mTextureDescriptors, ids, count);
    sState.mMutex->Unlock();
  }
}

void CFrameDelayedKiller_NVN::AddSamplerDescriptors(const uint* ids, uint count) {
  if (count != 0) {
    sState.mMutex->Lock();
    AddDescriptors(sState.mFrames[sState.mFrame].mOwned.mSamplerDescriptors, ids, count);
    sState.mMutex->Unlock();
  }
}

void CFrameDelayedKiller_NVN::AddBuffer(rstl::single_ptr< NVNManaged::CBuffer >&& buffer) {
  if (buffer.get() != nullptr) {
    sState.mMutex->Lock();
    AddItem(sState.mFrames[sState.mFrame].mOwned.mBuffers, rstl::move(buffer));
    sState.mMutex->Unlock();
    buffer.reset();
  }
}

void CFrameDelayedKiller_NVN::AddTexture(rstl::single_ptr< NVNManaged::CTexture >&& texture) {
  if (texture.get() != nullptr) {
    sState.mMutex->Lock();
    AddItem(sState.mFrames[sState.mFrame].mOwned.mTextures, rstl::move(texture));
    sState.mMutex->Unlock();
    texture.reset();
  }
}

void CFrameDelayedKiller_NVN::AddSampler(rstl::single_ptr< NVNManaged::CSampler >&& sampler) {
  if (sampler.get() != nullptr) {
    sState.mMutex->Lock();
    AddItem(sState.mFrames[sState.mFrame].mOwned.mSamplers, rstl::move(sampler));
    sState.mMutex->Unlock();
    sampler.reset();
  }
}

void CFrameDelayedKiller_NVN::AddProgram(rstl::single_ptr< NVNManaged::CProgram >&& program) {
  if (program.get() != nullptr) {
    sState.mMutex->Lock();
    AddItem(sState.mFrames[sState.mFrame].mOwned.mPrograms, rstl::move(program));
    sState.mMutex->Unlock();
    program.reset();
  }
}

void CFrameDelayedKiller_NVN::AddWindow(rstl::single_ptr< NVNManaged::CWindow >&& window) {
  if (window.get() != nullptr) {
    sState.mMutex->Lock();
    AddItem(sState.mFrames[sState.mFrame].mOwned.mWindows, rstl::move(window));
    sState.mMutex->Unlock();
    window.reset();
  }
}

void CFrameDelayedKiller_NVN::AddBuffer(const rstl::ncrc_ptr< NVNManaged::CBuffer >& buffer) {
  if (buffer.get() != nullptr) {
    sState.mMutex->Lock();
    AddItem(sState.mFrames[sState.mFrame].mShared.mBuffers, buffer);
    sState.mMutex->Unlock();
  }
}

void CFrameDelayedKiller_NVN::AddPoolAlloc(const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory) {
  if (memory.get() != nullptr) {
    sState.mMutex->Lock();
    AddItem(sState.mFrames[sState.mFrame].mShared.mMemory, memory);
    sState.mMutex->Unlock();
  }
}
