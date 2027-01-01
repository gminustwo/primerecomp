#include "Kyoto/Threads/CThread.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/COsContext.hpp"

static const size_t kStackLen = 0x100000;
static const uint kForever = uint(-1);

SThreadData::SThreadData()
: mFunction(nullptr)
, mArg(nullptr)
, mCore(-1)
, mStack(nullptr)
, mDone(CSynchronizationEvent::kS_Signaled, CSynchronizationEvent::kM_Manual)
, mThread(nullptr)
, mNewThread(nullptr) {}

CThreadId CThread::GetCurrentThreadId() { return CThreadId(nn::os::GetCurrentThread()); }

const char* CThread::GetCurrentThreadName() {
  const nn::os::ThreadType* thread = nn::os::GetCurrentThread();
  return nn::os::GetThreadNamePointer(thread) != nullptr ? nn::os::GetThreadNamePointer(thread)
                                                         : "UNKNOWN";
}

void CThread::PauseCurrentThread() { nn::os::YieldThread(); }

void CThread::YieldCurrentThread() { nn::os::YieldThread(); }

void CThread::SleepCurrentThread(uint ms) {
  nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(ms));
}

void CThread::BlockReleaseToBackground() { COsContext::BlockReleaseToBackground(); }

void CThread::UnblockReleaseToBackground() { COsContext::UnblockReleaseToBackground(); }

bool CThread::AllowReleaseToBackgroundAndWait(EIsBlockingRelease) { return false; }

static void RunThread(void* arg) {
  SThreadData* data = static_cast< SThreadData* >(arg);
  data->mFunction(data->mArg);
  data->mDone.Signal();
}

bool CThread::Run(const rstl::string& name, int (*function)(void* arg), void* arg, ERunHint hint) {
  int core;
  switch (hint & 7) {
  case kRH_Core2:
    core = 2;
    break;
  case kRH_Core1:
    core = 1;
    break;
  case kRH_Core0:
    core = 0;
    break;
  default:
    return false;
  }
  mData.mFunction = function;
  mData.mArg = arg;
  mData.mName = name;
  mData.mCore = core;
  mData.mStack = nullptr;
  nn::os::ThreadType* thread = NEW nn::os::ThreadType;
  uchar* stack = static_cast< uchar* >(CMemory::Alloc(
      kStackLen, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 0x1000, "NA", "uint8"));
  mData.mNewThread = thread;
  mData.mDone.Clear();
  const int priority = nn::os::GetThreadCurrentPriority(nn::os::GetCurrentThread());
  if (nn::os::CreateThread(thread, RunThread, &mData, stack, kStackLen, priority, core).IsFailure()) {
    mData.mNewThread = nullptr;
    delete stack;
    delete thread;
    return false;
  }
  mData.mStack = stack;
  mData.mThread = thread;
  nn::os::SetThreadName(thread, mData.mName.c_str());
  nn::os::StartThread(mData.mThread);
  return true;
}

inline void CThread::Clean() {
  if (mData.mStack != nullptr) {
    nn::os::WaitThread(mData.mThread);
    nn::os::DestroyThread(mData.mThread);
    delete mData.mStack;
    delete mData.mThread;
  }
  mData.mThread = nullptr;
  mData.mNewThread = nullptr;
  mData.mStack = nullptr;
  mData.mCore = -1;
}

bool CThread::Join() {
  mData.mDone.Wait();
  Clean();
  return true;
}

bool CThread::Join(uint ms) {
  if (ms == kForever) {
    mData.mDone.Wait();
  } else if (!mData.mDone.Wait(ms)) {
    return false;
  }
  Clean();
  return true;
}

bool CThread::SetPriority(EPriority priority) {
  static const int skPriorities[] = {31, 30, 23, 16, 8, 1}; // the smaller, the sooner
  nn::os::ChangeThreadPriority(mData.mThread, uint(priority) < 6 ? skPriorities[priority] : 16);
  return true;
}

CThread::CThread() {}
