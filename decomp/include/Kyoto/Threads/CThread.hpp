#pragma once

#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "Kyoto/Threads/CThreadId.hpp"
#include "rstl/string.hpp"
#include "types.h"

struct SThreadData {
  SThreadData();

  int (*mFunction)(void* arg);
  void* mArg;
  int mCore;
  uchar* mStack;
  CSynchronizationEvent mDone;
  nn::os::ThreadType* mThread;
  nn::os::ThreadType* mNewThread; // before it has started
  rstl::string mName;
};
CHECK_SIZEOF(SThreadData, 0x58);

class CThread {
public:
  enum EPriority { kP_Lowest, kP_Low, kP_BelowNormal, kP_Normal, kP_High, kP_Highest };
  enum ERunHint { kRH_Core2 = 1, kRH_Core0 = 2, kRH_Core1 = 4 };
  enum EIsBlockingRelease { kIBR_No, kIBR_Yes };

  CThread();

  bool Run(const rstl::string& name, int (*function)(void* arg), void* arg, ERunHint hint);
  bool Join();
  bool Join(uint ms);
  bool SetPriority(EPriority priority);
  // The one that runs in it; the name is a guess.
  inline bool IsThread(const CThreadId& id) const { return mData.mNewThread == id.GetThread(); }

  static CThreadId GetCurrentThreadId();
  static const char* GetCurrentThreadName();
  static void PauseCurrentThread();
  static void YieldCurrentThread();
  static void SleepCurrentThread(uint ms);
  static void BlockReleaseToBackground();
  static void UnblockReleaseToBackground();
  static bool AllowReleaseToBackgroundAndWait(EIsBlockingRelease blocking);

private:
  void Clean();

  SThreadData mData;
};
CHECK_SIZEOF(CThread, 0x58);
