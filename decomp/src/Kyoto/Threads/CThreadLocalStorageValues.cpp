#include "Kyoto/Threads/CThreadLocalStorageValues.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Threads/CThreadLocalStorage.hpp"
#include "rstl/new.hpp"

namespace {
enum ESlot { kS_ScratchMemory0, kS_ScratchMemory1, kS_Renderer };
}

template < typename T >
static inline T* GetValue(ESlot slot) {
  return static_cast< T* >(CThreadLocalStorage::GetValue(slot));
}

template < typename T >
static inline void DeleteValue(ESlot slot) {
  if (T* value = GetValue< T >(slot)) {
    delete value;
    CThreadLocalStorage::SetValue(slot, nullptr);
  }
}

void CThreadLocalStorageValues::InitializeThreadValues() {
  CThreadLocalStorage::AddRef();
  CThreadLocalStorage::SetValue(kS_ScratchMemory0, NEW CScratchMemory());
  CThreadLocalStorage::SetValue(kS_ScratchMemory1, NEW CScratchMemory());
  CThreadLocalStorage::SetValue(kS_Renderer, NEW CRendererThreadLocalValues());
}

void CThreadLocalStorageValues::ShutdownThreadValues() {
  DeleteValue< CScratchMemory >(kS_ScratchMemory0);
  DeleteValue< CScratchMemory >(kS_ScratchMemory1);
  DeleteValue< CRendererThreadLocalValues >(kS_Renderer);
  CThreadLocalStorage::DecRef();
}

CScratchMemory* CThreadLocalStorageValues::ScratchMemory0() { return GetValue< CScratchMemory >(kS_ScratchMemory0); }

CScratchMemory* CThreadLocalStorageValues::ScratchMemory1() { return GetValue< CScratchMemory >(kS_ScratchMemory1); }

CRendererThreadLocalValues* CThreadLocalStorageValues::RendererValues() {
  return GetValue< CRendererThreadLocalValues >(kS_Renderer);
}
