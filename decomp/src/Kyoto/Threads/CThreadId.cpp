#include "Kyoto/Threads/CThreadId.hpp"

CThreadId::CThreadId() : mThread(nullptr) {}

CThreadId::CThreadId(nn::os::ThreadType* thread) : mThread(thread) {}

bool CThreadId::AtomicallyAssignOnlyIfInvalid(CThreadId id) {
  if (mThread != nullptr) {
    return false;
  }
  nn::os::ThreadType* none = nullptr;
  return __atomic_compare_exchange_n(&mThread, &none, id.mThread, false, __ATOMIC_ACQ_REL,
                                     __ATOMIC_ACQUIRE);
}
