#pragma once

#include "MetroidPrime/NGameMemoryManager.hpp"
#include "rstl/array.hpp"
#include "types.h"

class CGameAssetAllocator;

// The allocators that belong to no area.
class CGameMemoryManager {
public:
  typedef void (*FErrorCallback)(int error, void* context);

  CGameMemoryManager();
  ~CGameMemoryManager();

  CGameAssetAllocator* GlobalAssetAllocator(NGameMemoryManager::EMemoryType type);
  const CGameAssetAllocator* GetGlobalAssetAllocator(NGameMemoryManager::EMemoryType type) const;
  bool HasGlobalAllocations(NGameMemoryManager::EMemoryType type) const;
  // Whether all of them are gone. One that still has allocations stays.
  bool UpdateShutdown();

  static bool AddErrorCallback(FErrorCallback callback, void* context);
  static bool RemoveErrorCallback(FErrorCallback callback, void* context);
  static void SignalError(int error);

private:
  rstl::array< CGameAssetAllocator*, NGameMemoryManager::kMT_Max > mGlobalAllocators;
};
CHECK_SIZEOF(CGameMemoryManager, 0x50);
