#pragma once

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "types.h"

extern "C" int vsnprintf(char* buf, size_t len, const char* format, __builtin_va_list args);

// What an allocator made of others has them call back: passes the call on with the one's index as the heap.
struct SHeapEnumeration {
  static bool Callback(int, const IAllocatorEnumerate::SAllocInfo& info, const void* context) {
    const SHeapEnumeration& self = *static_cast< const SHeapEnumeration* >(context);
    return self.mCallback(self.mHeap, info, self.mContext);
  }

  IAllocatorEnumerate::FEnumCallback mCallback;
  const void* mContext;
  int mHeap;
};

struct SHeapPrint {
  static void Callback(int, IAllocatorStatistics::EFlag flag, const void* context,
                       const char* format, ...) {
    char text[1024];
    __builtin_va_list args;
    __builtin_va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    __builtin_va_end(args);
    const SHeapPrint& self = *static_cast< const SHeapPrint* >(context);
    self.mPrint(self.mHeap, flag, self.mContext, "%s", text);
  }

  IAllocatorStatistics::FPrintCallback mPrint;
  const void* mContext;
  int mHeap;
};
