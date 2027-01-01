#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"

#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGraphicsQueueCommandBuffer_NVN::CGraphicsQueueCommandBuffer_NVN(
    const CGraphicsDevice_NVN&, const rstl::ncrc_ptr< NVNManaged::CQueue >& queue,
    const rstl::ncrc_ptr< CGraphicsQueueCommandBufferMemoryCache >& cache, uint minCommandSize,
    uint commandAlign, uint minControlSize, uint controlAlign, EGraphicsCommandBufferType type)
: mQueue(queue)
, mCommands()
, mCommandOffset(0)
, mCommandPageSize(0)
, mControlOffset(0)
, mControlPageSize(0)
, mCache(cache)
, mMinCommandSize(minCommandSize)
, mCommandAlign(commandAlign)
, mMinControlSize(minControlSize)
, mControlAlign(controlAlign)
, mCurrentId()
, mCompletedId()
, mRecording()
, mIsRecording(false)
, mDeferred(false) {
  // At the end of a page: the first recording gets one.
  mCommandOffset = mCache->Commands().GetPageSize();
  mCommandPageSize = mCache->Commands().GetPageSize();
  mControlOffset = mCache->Control().GetPageSize();
  mControlPageSize = mCache->Control().GetPageSize();
  mDeferred = type == kGCBT_Deferred;
}

CGraphicsQueueCommandBuffer_NVN::~CGraphicsQueueCommandBuffer_NVN() {
  if (!mSpareFences.empty()) {
    mDevice->FreeFenceIds(mSpareFences.data(), uint(mSpareFences.size()));
    mSpareFences.clear();
  }
  if (!mSubmittedFences.empty()) {
    mDevice->FreeFenceIds(mSubmittedFences.data(), uint(mSubmittedFences.size()));
    mSubmittedFences.clear();
  }
  if (!mUsedCommandPages.empty()) {
    mCache->Commands().FreePages(mUsedCommandPages.data(), uint(mUsedCommandPages.size()));
    mUsedCommandPages.clear();
    mCommandPageIds.clear();
  }
  if (!mUsedControlPages.empty()) {
    mCache->Control().FreePages(mUsedControlPages.data(), uint(mUsedControlPages.size()));
    mUsedControlPages.clear();
    mControlPageIds.clear();
  }
  pfnc_nvnCommandBufferFinalize(&mCommands);
}

bool CGraphicsQueueCommandBuffer_NVN::Init(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device) {
  if (!device->InitializeCommandBuffer(mCommands)) {
    return false;
  }
  pfnc_nvnCommandBufferSetMemoryCallback(&mCommands, OutOfMemoryCallback);
  pfnc_nvnCommandBufferSetMemoryCallbackData(&mCommands, this);
  mDevice = device;
  return true;
}

void CGraphicsQueueCommandBuffer_NVN::OutOfMemoryCallback(NVNcommandBuffer*,
                                                          NVNcommandBufferMemoryEvent event,
                                                          ulong minSize, void* data) {
  CGraphicsQueueCommandBuffer_NVN* self = static_cast< CGraphicsQueueCommandBuffer_NVN* >(data);
  switch (int(event)) {
  case 0:
    self->StartPoolChunk(kP_Commands, uint(minSize));
    break;
  case 1:
    self->StartPoolChunk(kP_Control, uint(minSize));
    break;
  }
}

void CGraphicsQueueCommandBuffer_NVN::BeginTargetFrame() {
  AllocFenceIdCache();
  CheckPendingData();
}

void CGraphicsQueueCommandBuffer_NVN::AllocFenceIdCache() {
  const int old = mSpareFences.size();
  const uint missing = uint(mSpareFences.capacity() - old);
  if (missing != 0) {
    mSpareFences.resize_uninitialized(mSpareFences.capacity());
    mDevice->AllocFenceIds(mSpareFences.data() + uint(old), missing);
  }
}

namespace {

// How many of the pages were last used by a recording that is done.
template < typename Ids >
inline int CountCompleted(const Ids& ids, TCommandBufferId completed) {
  int i = 0;
  for (; i < ids.size(); ++i) {
    if (ids[i].mValue > completed.mValue) {
      break;
    }
  }
  return i;
}

} // namespace

void CGraphicsQueueCommandBuffer_NVN::CheckPendingData() {
  if (!mSubmittedFences.empty()) {
    const uint done = mDevice->GetMinIncompleteFenceIdx(mSubmittedFences.data(),
                                                        uint(mSubmittedFences.size()));
    if (int(done) > 0) {
      mDevice->FreeFenceIds(mSubmittedFences.data(), done);
      mSubmittedFences.erase(mSubmittedFences.begin(), mSubmittedFences.begin() + ulong(done));
      mCompletedId.mValue += done;
    }
  }
  if (!mCommandPageIds.empty()) {
    const int done = CountCompleted(mCommandPageIds, mCompletedId);
    if (done > 0) {
      mCache->Commands().FreePages(mUsedCommandPages.data(), uint(done));
      mUsedCommandPages.erase(mUsedCommandPages.begin(), mUsedCommandPages.begin() + done);
      mCommandPageIds.erase(mCommandPageIds.begin(), mCommandPageIds.begin() + done);
    }
  }
  if (!mControlPageIds.empty()) {
    const int done = CountCompleted(mControlPageIds, mCompletedId);
    if (done > 0) {
      mCache->Control().FreePages(mUsedControlPages.data(), uint(done));
      mUsedControlPages.erase(mUsedControlPages.begin(), mUsedControlPages.begin() + done);
      mControlPageIds.erase(mControlPageIds.begin(), mControlPageIds.begin() + done);
    }
  }
}

void CGraphicsQueueCommandBuffer_NVN::StartRecording() {
  if (!mDeferred) {
    BeginTargetFrame();
  }
  mIsRecording = true;
  StartPoolChunk(kP_Commands, 0);
  StartPoolChunk(kP_Control, 0);
  pfnc_nvnCommandBufferBeginRecording(&mCommands);
  ++mCurrentId.mValue;
}

void CGraphicsQueueCommandBuffer_NVN::StartPoolChunk(EPool pool, uint minSize) {
  switch (pool) {
  case kP_Commands: {
    const uint size = minSize > mMinCommandSize ? minSize : mMinCommandSize;
    if (mCommandOffset + (mCommandAlign + size - 1) > mCommandPageSize) {
      if (mCommandPage.get() != nullptr) {
        rstl::reserve_by_doubling(mUsedCommandPages, ulong(long(mUsedCommandPages.size()) + 1), 1);
        rstl::reserve_by_doubling(mCommandPageIds, ulong(long(mCommandPageIds.size()) + 1), 1);
        mUsedCommandPages.emplace_back(rstl::move(mCommandPage));
        mCommandPageIds.push_back(mCurrentId);
      }
      mCommandPage = mCache->Commands().AllocPage();
      mCommandOffset = 0;
    }
    const uint offset = (uint(mCommandOffset) + mCommandAlign - 1) & -mCommandAlign;
    const uint pageOffset = uint(mCommandPage->GetOffset());
    pfnc_nvnCommandBufferAddCommandMemory(&mCommands, &mCommandPage->GetMemoryPool(),
                                          pageOffset + offset, size);
    mCommandOffset = offset + size;
    break;
  }
  case kP_Control: {
    const uint size = minSize > mMinControlSize ? minSize : mMinControlSize;
    if (mControlOffset + (mControlAlign + size - 1) > mControlPageSize) {
      if (mControlPage.get() != nullptr) {
        rstl::reserve_by_doubling(mUsedControlPages, ulong(long(mUsedControlPages.size()) + 1), 1);
        rstl::reserve_by_doubling(mControlPageIds, ulong(long(mControlPageIds.size()) + 1), 1);
        mUsedControlPages.emplace_back(rstl::move(mControlPage));
        mControlPageIds.push_back(mCurrentId);
      }
      mControlPage = mCache->Control().AllocPage();
      mControlOffset = 0;
    }
    const uint offset = (uint(mControlOffset) + mControlAlign - 1) & -mControlAlign;
    pfnc_nvnCommandBufferAddControlMemory(&mCommands, mControlPage.get() + offset, size);
    mControlOffset = offset + size;
    break;
  }
  }
}

void CGraphicsQueueCommandBuffer_NVN::FinishPoolChunk(EPool) {}

void CGraphicsQueueCommandBuffer_NVN::StopRecording() {
  const NVNcommandHandle handle = pfnc_nvnCommandBufferEndRecording(&mCommands);
  if (mSpareFences.empty()) {
    AllocFenceIdCache();
  }
  const TFenceId fence = mSpareFences.back();
  mSpareFences.pop_back();
  mRecording.mHandle = handle;
  mRecording.mFence = fence;
  mRecording.mCalled = mCalledFences;
  mCalledFences.clear();
  mIsRecording = false;
}

void CGraphicsQueueCommandBuffer_NVN::SubmitRecordingToBuffer(CGraphicsQueueCommandBuffer_NVN& to,
                                                              const SRecording& recording) {
  pfnc_nvnCommandBufferCallCommands(&to.mCommands, 1, &recording.mHandle);
  to.mCalledFences.push_back(recording.mFence);
  to.mCalledFences.insert(to.mCalledFences.end(), recording.mCalled.begin(),
                          recording.mCalled.end());
  rstl::reserve_by_doubling(mSubmittedFences, ulong(long(mSubmittedFences.size()) + 1), 1);
  mSubmittedFences.push_back(recording.mFence);
}

void CGraphicsQueueCommandBuffer_NVN::SubmitRecordingToQueue(const SRecording& recording) {
  pfnc_nvnQueueSubmitCommands(&mQueue->Queue(), 1, &recording.mHandle);
  const int called = recording.mCalled.size();
  const uint count = uint(called + 1);
  TFenceId* const fences =
      static_cast< TFenceId* >(__builtin_alloca(ulong(count) * sizeof(TFenceId)));
  fences[0] = recording.mFence;
  if (called != 0) {
    __builtin_memcpy(fences + 1, recording.mCalled.data(), ulong(long(called)) * sizeof(TFenceId));
  }
  mDevice->SubmitFences(mQueue->Queue(), fences, count);
  rstl::reserve_by_doubling(mSubmittedFences, ulong(long(mSubmittedFences.size()) + 1), 1);
  mSubmittedFences.push_back(recording.mFence);
  CheckPendingData();
}
