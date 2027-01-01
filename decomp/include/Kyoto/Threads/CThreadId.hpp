#pragma once

#include "types.h"

namespace nn {
namespace os {
struct ThreadType;
}
} // namespace nn

class CThreadId {
public:
  CThreadId();
  CThreadId(nn::os::ThreadType* thread);

  bool AtomicallyAssignOnlyIfInvalid(CThreadId id);

  inline bool IsValid() const { return mThread != nullptr; } // the name is a guess
  inline nn::os::ThreadType* GetThread() const { return mThread; } // the name is a guess
  inline bool operator==(const CThreadId& other) const { return mThread == other.mThread; }

private:
  nn::os::ThreadType* mThread;
};
CHECK_SIZEOF(CThreadId, 0x8);
