#include "Kyoto/Graphics/NGraphicsClientUtils_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "nn/nv.hpp"

static nn::mem::StandardAllocator* spDevtoolsAllocator;

static void* nv_allocate(ulong size, ulong alignment, void*) {
  const CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  return CMemory::Alloc(size, IAllocator::EHint(2), IAllocator::EScope(1), alignment, "NA", nullptr);
}

static void nv_free(void* memory, void*) { CMemory::Free(memory); }

static void* nv_reallocate(void* memory, ulong size, void*) {
  const CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  return CMemory::Realloc(memory, size, IAllocator::EHint(2), IAllocator::EScope(1), 8, "NA", nullptr);
}

static void* devtools_allocate(ulong size, ulong alignment, void*) {
  if (spDevtoolsAllocator != nullptr) {
    return spDevtoolsAllocator->Allocate(size, alignment);
  }
  return CMemory::Alloc(size, IAllocator::EHint(0x12), IAllocator::EScope(1), alignment, nullptr, nullptr);
}

static void devtools_free(void* memory, void*) {
  if (spDevtoolsAllocator != nullptr) {
    spDevtoolsAllocator->Free(memory);
  } else {
    CMemory::Free(memory);
  }
}

static void* devtools_reallocate(void* memory, ulong size, void*) {
  if (spDevtoolsAllocator != nullptr) {
    return spDevtoolsAllocator->Reallocate(memory, size);
  }
  return CMemory::Realloc(memory, size, IAllocator::EHint(0x12), IAllocator::EScope(1), 8, nullptr, nullptr);
}

namespace NGraphicsClientUtils_NVN {

void nv_reserve_mem_block(SNvBlock* block) { block->mMemory = CMemory::AllocateHeapBlock(0xc00000, block->mSize); }

void nv_setup(SNvBlock* block, nn::mem::StandardAllocator* devtoolsAllocator) {
  nv::SetGraphicsAllocator(&nv_allocate, &nv_free, &nv_reallocate, nullptr);
  nv::InitializeGraphics(block->mMemory, block->mSize);
  spDevtoolsAllocator = devtoolsAllocator;
  nv::SetGraphicsDevtoolsAllocator(&devtools_allocate, &devtools_free, &devtools_reallocate, nullptr);
}

void nv_shutdown() { nv::FinalizeGraphics(); }

} // namespace NGraphicsClientUtils_NVN
