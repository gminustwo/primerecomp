#pragma once

#include "Kyoto/Graphics/CGraphicsFenceManager_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsQueueCommandBufferMemoryCache.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "nvn/nvn.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

// The names of the values are guesses.
enum EGraphicsCommandBufferType : int { kGCBT_Immediate, kGCBT_Deferred };

// Counts the recordings of one command buffer.
struct TCommandBufferId {
  ulong mValue;
};

// Records commands for the graphics card. Its memory comes in pages, which are free again when the
// fence of the recording that used them says so.
class CGraphicsQueueCommandBuffer_NVN {
public:
  static const int kMaxCalled = 128;

  struct SRecording {
    NVNcommandHandle mHandle;
    TFenceId mFence;
    rstl::reserved_vector< TFenceId, kMaxCalled > mCalled; // those of the recordings it calls
  };
  CHECK_SIZEOF(SRecording, 0x210);

  enum EPool { kP_Commands, kP_Control };

  CGraphicsQueueCommandBuffer_NVN(
      const CGraphicsDevice_NVN& device, const rstl::ncrc_ptr< NVNManaged::CQueue >& queue,
      const rstl::ncrc_ptr< CGraphicsQueueCommandBufferMemoryCache >& cache, uint minCommandSize,
      uint commandAlign, uint minControlSize, uint controlAlign, EGraphicsCommandBufferType type);
  ~CGraphicsQueueCommandBuffer_NVN();

  bool Init(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device);
  void BeginTargetFrame();
  void StartRecording();
  void StopRecording();
  void SubmitRecordingToBuffer(CGraphicsQueueCommandBuffer_NVN& to, const SRecording& recording);
  void SubmitRecordingToQueue(const SRecording& recording);

  inline NVNcommandBuffer& Commands() { return mCommands; }
  inline const SRecording& GetRecording() const { return mRecording; }
  inline NVNqueue& Queue() { return mQueue->Queue(); }
  inline bool IsRecording() const { return mIsRecording; }
  inline TCommandBufferId GetCurrentId() const { return mCurrentId; }
  inline TCommandBufferId GetCompletedId() const { return mCompletedId; }
  inline bool IsCompleted(TCommandBufferId id) const {
    return id.mValue != 0 && id.mValue <= mCompletedId.mValue;
  }

private:
  static void OutOfMemoryCallback(NVNcommandBuffer* commands, NVNcommandBufferMemoryEvent event,
                                  ulong minSize, void* data);

  void AllocFenceIdCache();
  void CheckPendingData();
  void StartPoolChunk(EPool pool, uint minSize);
  void FinishPoolChunk(EPool pool);

  typedef rstl::growable_reserved_vector< TCommandBufferId, 8, TGraphicsAllocator > TBufferIds;
  typedef rstl::growable_reserved_vector< TFenceId, 32, TGraphicsAllocator > TFenceIds;

  rstl::ncrc_ptr< NVNManaged::CQueue > mQueue;
  rstl::ncrc_ptr< CGraphicsDevice_NVN > mDevice;
  NVNcommandBuffer mCommands;
  rstl::ncrc_ptr< IGraphicsPoolAlloc > mCommandPage;
  ulong mCommandOffset;
  ulong mCommandPageSize;
  rstl::single_ptr< uchar > mControlPage;
  ulong mControlOffset;
  ulong mControlPageSize;
  // Full pages, and the recording that each was last used by.
  rstl::growable_reserved_vector< rstl::ncrc_ptr< IGraphicsPoolAlloc >, 8, TGraphicsAllocator >
      mUsedCommandPages;
  TBufferIds mCommandPageIds;
  rstl::growable_reserved_vector< rstl::single_ptr< uchar >, 8, TGraphicsAllocator >
      mUsedControlPages;
  TBufferIds mControlPageIds;
  TFenceIds mSubmittedFences;
  TFenceIds mSpareFences;
  rstl::ncrc_ptr< CGraphicsQueueCommandBufferMemoryCache > mCache;
  uint mMinCommandSize;
  uint mCommandAlign;
  uint mMinControlSize;
  uint mControlAlign;
  TCommandBufferId mCurrentId;
  TCommandBufferId mCompletedId;
  rstl::reserved_vector< TFenceId, kMaxCalled > mCalledFences;
  SRecording mRecording; // the last one
  bool mIsRecording : 1;
  bool mDeferred : 1;
};
CHECK_SIZEOF(CGraphicsQueueCommandBuffer_NVN, 0x878);
