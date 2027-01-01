#include "Kyoto/Threads/CThreadLocalStorage.hpp"

#include "Kyoto/Threads/CMutex.hpp"

static int sReferences = 0;
static CMutex sMutex(CMutex::kR_Yes);

void CThreadLocalStorage::AddRef() {
  sMutex.Lock();
  if (sReferences == 0) {
    Initialize();
  }
  ++sReferences;
  sMutex.Unlock();
}

void CThreadLocalStorage::DecRef() {
  sMutex.Lock();
  if (--sReferences == 0) {
    Shutdown();
  }
  sMutex.Unlock();
}
