#include "Kyoto/NMovie.hpp"

namespace NMovie {

CPool::CPool(ulong blockSize) : mBlockSize(blockSize < sizeof(SBlock) ? sizeof(SBlock) : blockSize), mFree(nullptr) {}

void* CPool::AllocBlock() {
  SBlock* const block = mFree;
  if (block != nullptr) {
    mFree = block->mNext;
  }
  return block;
}

void CPool::FreeBlock(void* block) {
  SBlock* const freed = static_cast< SBlock* >(block);
  freed->mNext = mFree;
  mFree = freed;
}

ulong CPool::AddFreeBlocks(void* memory, ulong size) {
  ulong count = 0;
  // From the last to the first.
  const ulong first = reinterpret_cast< ulong >(memory);
  for (ulong block = first + size - mBlockSize; block >= first; block -= mBlockSize) {
    FreeBlock(reinterpret_cast< void* >(block));
    ++count;
  }
  return count;
}

ulong CPool::CountFreeBlocks() const {
  ulong count = 0;
  for (const SBlock* block = mFree; block != nullptr; block = block->mNext) {
    ++count;
  }
  return count;
}

CBlockAllocator::CBlockAllocator(ulong blockSize, ulong alignment, ulong count, ulong growBy)
: CPool((blockSize + alignment - 1) & -alignment), mAlignment(alignment), mGrowBy(growBy), mBlockCount(0) {
  Increase(count);
}

void CBlockAllocator::Increase(ulong count) {
  if (count == 0) {
    return;
  }
  const ulong size = mBlockSize * count;
  uchar* const memory = static_cast< uchar* >(CMemory::Alloc(size + sizeof(SChunk), IAllocator::EHint(2),
                                                             IAllocator::EScope(1), mAlignment, "NA", "uint8"));
  if (memory == nullptr) {
    return;
  }
  mChunks.push_back(*::new (static_cast< void* >(memory + size)) SChunk(size));
  mBlockCount += AddFreeBlocks(memory, size);
}

CBlockAllocator::~CBlockAllocator() { Clear(); }

void CBlockAllocator::Clear() {
  for (SChunk* chunk = mChunks.first(); chunk != nullptr;) {
    SChunk* const next = mChunks.next(*chunk);
    mChunks.remove(*chunk);
    CMemory::Free(chunk->GetMemory());
    chunk = next;
  }
  mBlockCount = 0;
}

void* CBlockAllocator::Alloc() {
  void* block = AllocBlock();
  if (block == nullptr && mGrowBy != 0) {
    Increase(mGrowBy);
    block = AllocBlock();
  }
  return block;
}

bool CBlockAllocator::Free(void* block) {
  FreeBlock(block);
  return true;
}

} // namespace NMovie
