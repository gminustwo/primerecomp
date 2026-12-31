#include "MetroidPrime/CGameMemoryManager.hpp"

#include "MetroidPrime/CGameAssetAllocator.hpp"
#include "rstl/new.hpp"

using NGameMemoryManager::EMemoryType;
using NGameMemoryManager::kMT_Max;

static CGameMemoryManager::FErrorCallback sErrorCallback = nullptr;
static void* sErrorContext = nullptr;

CGameMemoryManager::CGameMemoryManager() : mGlobalAllocators() {
  for (int i = 0; i < kMT_Max; ++i) {
    CGameAssetAllocator* allocator = nullptr;
    if (i == NGameMemoryManager::kMT_Preload) {
      allocator = NEW CGameAssetAllocator(NGameMemoryManager::kMT_Preload, CGameAssetAllocator::skAllBuckets,
                                          CGameAssetAllocator::skDefaultDebugFlags, nullptr);
      allocator->Initialize();
      allocator->Startup();
    }
    mGlobalAllocators[i] = allocator;
  }
}

CGameMemoryManager::~CGameMemoryManager() {}

CGameAssetAllocator* CGameMemoryManager::GlobalAssetAllocator(EMemoryType type) {
  return type < kMT_Max ? mGlobalAllocators[type] : nullptr;
}

const CGameAssetAllocator* CGameMemoryManager::GetGlobalAssetAllocator(EMemoryType type) const {
  return type < kMT_Max ? mGlobalAllocators[type] : nullptr;
}

bool CGameMemoryManager::HasGlobalAllocations(EMemoryType type) const {
  const CGameAssetAllocator* allocator = GetGlobalAssetAllocator(type);
  return allocator != nullptr && allocator->HasAllocations();
}

bool CGameMemoryManager::UpdateShutdown() {
  bool done = true;
  for (CGameAssetAllocator*& allocator : mGlobalAllocators) {
    if (allocator == nullptr) {
      continue;
    }
    allocator->Think(0.f);
    if (allocator->HasAllocations()) {
      done = false;
      continue;
    }
    allocator->Shutdown();
    delete allocator;
    allocator = nullptr;
  }
  return done;
}

bool CGameMemoryManager::AddErrorCallback(FErrorCallback callback, void* context) {
  if (sErrorCallback != nullptr) {
    return false;
  }
  sErrorCallback = callback;
  sErrorContext = context;
  return true;
}

bool CGameMemoryManager::RemoveErrorCallback(FErrorCallback callback, void* context) {
  if (sErrorCallback != callback || sErrorContext != context) {
    return false;
  }
  sErrorCallback = nullptr;
  sErrorContext = nullptr;
  return true;
}

void CGameMemoryManager::SignalError(int error) {
  if (sErrorCallback != nullptr) {
    sErrorCallback(error, sErrorContext);
  }
}
