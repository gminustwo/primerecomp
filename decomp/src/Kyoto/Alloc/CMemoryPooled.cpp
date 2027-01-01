#include "Kyoto/Alloc/CMemoryPooled.hpp"

#include "Kyoto/Alloc/CMemPoolSystem.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"

static const int kSpinsForPiece = 4;
static const int kSpinsForAvail = 6;
static const int kSpinsForBlock = 6;
static const int kSpinsToGive = 32;
static const int kNotPooled = 0xff; // the pool index of the system's own memory
static const IAllocator::ECategory kCategory = IAllocator::kCA_Expansion;

static inline CMemPoolSystem::CMemNode* PopNode(CMemPoolSystem::CMemNode*& head) {
  CMemPoolSystem::CMemNode* node = head;
  if (node != nullptr) {
    head = node->mNext;
    node->mNext = nullptr;
  }
  return node;
}

void CMemPoolSystem::CMemPoolSet::Init(int blockSize) { mBlockSize = blockSize; }

void CMemPoolSystem::CMemBlockSet::Init(int idx, uchar* start, int size) {
  mBlocks[idx].mStart = start;
  mBlocks[idx].mSize = size;
  mBlocks[idx].mUsed = 0;
  mLocks.mCounts[idx] = size;
}

uchar* CMemPoolSystem::CMemBlockSet::Alloc(int idx, int size) {
  SBlock& block = mBlocks[idx];
  uchar* result = nullptr;
  int left = 0; // a block without enough room counts as empty from now on
  const int used = block.mUsed + size;
  if (block.mSize >= used) {
    result = block.mStart + block.mUsed;
    left = block.mSize - used;
    block.mUsed = used;
  }
  mLocks.mCounts[idx] = left;
  return result;
}

uchar* CMemPoolSystem::CMemPoolSet::AllocForSet(CMemPoolSystem& system, int poolIdx,
                                                IAllocator::ECategory category) {
  const int idx = mLocks.TryLockByLargestSpinIfAvail(kSpinsForPiece);
  if (idx < 0) {
    return system.AllocMem(mBlockSize, poolIdx, category);
  }
  CMemNode* node = PopNode(mNodes[idx]);
  mLocks.mCounts[idx] = mLocks.mCounts[idx] - 1;
  mLocks.Unlock(idx);
  uchar* result = node->mData;
  system.ReleaseNode(node);
  return result;
}

void CMemPoolSystem::ReleaseNode(CMemNode* node) { mAvailNodes.ReleaseNode(*this, node); }

uchar* CMemPoolSystem::AllocMem(int size, int poolIdx, IAllocator::ECategory category) {
  for (int i = 0; i < CMemBlockSet::kNumBlocks; ++i) {
    const int idx = mMemBlocks.mLocks.TryLockByLargestSpinIfAvail(kSpinsForBlock);
    if (idx < 0) {
      break;
    }
    const uchar* start = mMemBlocks.mBlocks[idx].mStart;
    uchar* result = mMemBlocks.Alloc(idx, size);
    mMemBlocks.mLocks.Unlock(idx);
    if (result != nullptr && start != nullptr) { // a block without memory gives null plus an offset
      mMasterBlock.mPoolIdx[(result - mMasterBlock.mStart) >> CMasterBlock::kUnitShift] =
          static_cast< uchar >(poolIdx);
      return result;
    }
  }
  return static_cast< uchar* >(AllocFailed(size, category));
}

bool CMemPoolSystem::CMemPoolSet::FreeForPool(CMemPoolSystem& system, uchar* ptr) {
  CMemNode* node = system.AllocAvailNode();
  if (node == nullptr) {
    return false;
  }
  node->mData = ptr;
  const int idx = mLocks.LockSmallestNoFail(kSpinsToGive);
  if (idx >= 0) {
    node->mNext = mNodes[idx];
    mNodes[idx] = node;
    mLocks.mCounts[idx] = mLocks.mCounts[idx] + 1;
    mLocks.Unlock(idx);
  } else {
    system.FallbackFree(node);
  }
  return true;
}

CMemPoolSystem::CMemNode* CMemPoolSystem::AllocAvailNode() {
  const int idx = mAvailNodes.mLocks.TryLockByLargestSpinIfAvail(kSpinsForAvail);
  if (idx < 0) {
    return AllocNodeBlock();
  }
  CMemNode* node = PopNode(mAvailNodes.mNodes[idx]);
  mAvailNodes.mLocks.mCounts[idx] = mAvailNodes.mLocks.mCounts[idx] - 1;
  mAvailNodes.mLocks.Unlock(idx);
  return node;
}

bool CMemPoolSystem::FallbackFree(CMemNode*) { return true; }

void CMemPoolSystem::CMemNodeAvailSet::ReleaseNode(CMemPoolSystem& system, CMemNode* node) {
  const int idx = mLocks.LockSmallestNoFail(kSpinsToGive);
  if (idx >= 0) {
    node->mNext = mNodes[idx];
    mNodes[idx] = node;
    mLocks.mCounts[idx] = mLocks.mCounts[idx] + 1;
    mLocks.Unlock(idx);
  } else {
    system.FallbackReleaseNode(node);
  }
}

bool CMemPoolSystem::FallbackReleaseNode(CMemNode*) { return true; }

void CMemPoolSystem::CMemNodeAvailSet::AddNodeBlock(CMemPoolSystem& system,
                                                    CMemNodeBlock* block) {
  const int idx = mLocks.LockSmallestNoFail(kSpinsToGive);
  if (idx >= 0) {
    block->mNodes[CMemNodeBlock::kNumNodes - 1].mNext = mNodes[idx];
    mNodes[idx] = &block->mNodes[0];
    mLocks.mCounts[idx] = mLocks.mCounts[idx] + CMemNodeBlock::kNumNodes;
    mLocks.Unlock(idx);
  } else {
    system.FailedAddNodeBlockToAvail(block);
  }
}

bool CMemPoolSystem::FailedAddNodeBlockToAvail(CMemNodeBlock*) { return true; }

CMemPoolSystem::CMemNode*
CMemPoolSystem::CMemNodeAvailSet::AddNodeBlockForNode(CMemPoolSystem& system,
                                                      CMemNodeBlock* block) {
  CMemNode* node = &block->mNodes[0];
  CMemNode* rest = node->mNext;
  node->mNext = nullptr;
  const int idx = mLocks.LockSmallestNoFail(kSpinsToGive);
  if (idx >= 0) {
    block->mNodes[CMemNodeBlock::kNumNodes - 1].mNext = mNodes[idx];
    mNodes[idx] = rest;
    mLocks.mCounts[idx] = mLocks.mCounts[idx] + (CMemNodeBlock::kNumNodes - 1);
    mLocks.Unlock(idx);
  } else {
    system.FailedAddNodeBlockToAvail(block);
  }
  return node;
}

void CMemPoolSystem::CMemNodeBlockSet::PushBlock(CMemPoolSystem& system, CMemNodeBlock* block) {
  const int idx = mLocks.LockSmallestNoFail(kSpinsToGive);
  if (idx >= 0) {
    block->mNext = mBlocks[idx];
    mBlocks[idx] = block;
    mLocks.mCounts[idx] = mLocks.mCounts[idx] + 1;
    mLocks.Unlock(idx);
  } else {
    system.FailedAddNodeBlock(block);
  }
}

bool CMemPoolSystem::FailedAddNodeBlock(CMemNodeBlock*) { return true; }

void CMemPoolSystem::CMasterBlock::Init(CMemPoolSystem& system, int size) {
  mSize = size;
  // One byte more for each 32: the table goes behind the memory.
  uchar* ptr = static_cast< uchar* >(system.Malloc(size + (size >> kUnitShift)));
  const size_t start = (reinterpret_cast< size_t >(ptr) + kUnit - 1) & -size_t(kUnit);
  const size_t end = (reinterpret_cast< size_t >(ptr) + mSize) & -size_t(kUnit);
  mStart = reinterpret_cast< uchar* >(start);
  mSize = static_cast< int >(end - start);
  mAdjust = static_cast< int >(mStart - ptr);
  mPoolIdx = mStart + mSize;
  CBasics::FastZeroMemory(mPoolIdx, mSize >> kUnitShift);
}

void* CMemPoolSystem::Malloc(int size) {
  return CMemory::Alloc(size, GetHint(), IAllocator::kSC_Default, 8, "NA", "uint8");
}

void CMemPoolSystem::CMasterBlock::Shutdown() {
  if (mStart != nullptr) {
    CMemory::Free(mStart - mAdjust);
    mStart = nullptr;
  }
}

void CMemPoolSystem::CMasterBlock::TrackAllocation(const uchar* ptr,
                                                   IAllocator::ECategory category) {
  const long offset = ptr - mStart;
  if (offset >= 0 && offset < mSize && mCategories != nullptr) {
    mCategories[static_cast< int >(offset) >> kUnitShift] = static_cast< uchar >(category + 1);
  }
}

void CMemPoolSystem::CMasterBlock::TrackFree(const uchar* ptr) {
  const long offset = ptr - mStart;
  if (offset >= 0 && offset < mSize && mCategories != nullptr) {
    mCategories[static_cast< int >(offset) >> kUnitShift] = 0xff;
  }
}

void CMemPoolSystem::TrackAllocation(const uchar* ptr, IAllocator::ECategory category) {
  mMasterBlock.TrackAllocation(ptr, category);
}

CMemPoolSystem::CMemNode* CMemPoolSystem::AllocNodeBlock() {
  CMemNodeBlock* block = CMemNodeBlock::New(*this);
  if (block == nullptr) {
    return nullptr;
  }
  CMemNode* node = mAvailNodes.AddNodeBlockForNode(*this, block);
  mNodeBlocks.PushBlock(*this, block);
  return node;
}

CMemPoolSystem::CMemNodeBlock* CMemPoolSystem::CMemNodeBlock::New(CMemPoolSystem& system) {
  void* ptr = system.AllocMem(sizeof(CMemNodeBlock), kNotPooled, kCategory);
  if (ptr == nullptr) {
    return nullptr;
  }
  CBasics::FastZeroMemory(ptr, sizeof(CMemNodeBlock));
  CMemNodeBlock* block = static_cast< CMemNodeBlock* >(ptr);
  block->x0_ = nullptr;
  block->mNext = nullptr;
  for (int i = kNumNodes - 1; i >= 0; --i) {
    block->mNodes[i].mData = nullptr;
    block->mNodes[i].mNext = &block->mNodes[i + 1];
  }
  block->mNodes[kNumNodes - 1].mNext = nullptr;
  return block;
}

void CMemPoolSystem::InitNodeBlocks(int count) {
  for (int i = 0; i < count; ++i) {
    CMemNodeBlock* const block = CMemNodeBlock::New(*this);
    mAvailNodes.AddNodeBlock(*this, block);
    mNodeBlocks.PushBlock(*this, block);
  }
}

CMemPoolSystem::CMemPoolSystem(const char* name, bool internal)
: mInternal(internal), mName(name) {}

CMemPoolSystem::~CMemPoolSystem() {}

void CMemPoolSystem::Init(int size, const STuneInfo& tune) {
  mMasterBlock.Init(*this, size);

  static const int kPoolSizes[kNumPools] = {
      0x20,   0x40,   0x60,   0x80,   0xc0,    0x100,   0x180,   0x200,   0x300,
      0x400,  0x600,  0x800,  0xc00,  0x1000,  0x1800,  0x2000,  0x3000,  0x4000,
      0x6000, 0x8000, 0xc000, 0x10000, 0x18000, 0x20000, 0x30000, 0x40000,
  };
  for (int i = 0; i < kNumPools; ++i) {
    mPools[i].Init(kPoolSizes[i]);
  }

  int left = mMasterBlock.mSize;
  const int each = (left / CMemBlockSet::kNumBlocks + CMasterBlock::kUnit - 1) &
                   -int(CMasterBlock::kUnit);
  uchar* start = mMasterBlock.mStart;
  for (int i = 0; i < CMemBlockSet::kNumBlocks; ++i) {
    const int blockSize = each > left ? left : each;
    mMemBlocks.Init(i, start, blockSize);
    left -= blockSize;
    start += blockSize;
  }

  InitNodeBlocks(tune.mNumNodeBlocks);
}

void CMemPoolSystem::Shutdown() { mMasterBlock.Shutdown(); }

int CMemPoolSystem::GetPoolIdxByPtr(const void* ptr) {
  const long offset = static_cast< const uchar* >(ptr) - mMasterBlock.mStart;
  if (offset < 0 || offset > mMasterBlock.mSize) {
    return -1;
  }
  return mMasterBlock.mPoolIdx[static_cast< int >(offset) >> CMasterBlock::kUnitShift];
}

void* CMemPoolSystem::AllocFailed(int size, IAllocator::ECategory) { return Malloc(size); }

bool CMemPoolSystem::FreeFailed(void* ptr) {
  CMemory::Free(ptr);
  return false;
}

uchar* CMemPoolSystem::Alloc(int size, IAllocator::ECategory category, int* outSize) {
  const int poolIdx = GetPoolIdxBySize(size);
  uchar* result;
  if (poolIdx < kNumPools) {
    result = mPools[poolIdx].AllocForSet(*this, poolIdx, category);
  } else {
    result = static_cast< uchar* >(AllocFailed(size, category));
  }
  if (outSize != nullptr) {
    *outSize = size;
  }
  return result;
}

bool CMemPoolSystem::Free(void* ptr) {
  const int poolIdx = GetPoolIdxByPtr(ptr);
  if (poolIdx < 0) {
    return FreeFailed(ptr);
  }
  return mPools[poolIdx].FreeForPool(*this, static_cast< uchar* >(ptr));
}

void CMemPoolSystem::StatsGetPoolInfo(CMemoryPooled::CPoolInfo& info) {
  info.mNumPools = kNumPools;
  info.mNumNodeBlocks = 0;
  for (int i = 0; i < CMemNodeBlockSet::kNumLists; ++i) {
    info.mNumNodeBlocks += mNodeBlocks.mLocks.mCounts[i];
  }
  info.mSize = mMasterBlock.mSize;
  info.mUsedSize = 0;
  for (int i = 0; i < CMemBlockSet::kNumBlocks; ++i) {
    info.mUsedSize += mMemBlocks.mBlocks[i].mUsed;
  }
}

void CMemPoolSystem::StatsGetPoolSizes(int* sizes, int count) {
  for (int i = 0; i < count && i < kNumPools; ++i) {
    sizes[i] = mPools[i].mBlockSize;
  }
}

void CMemPoolSystem::StatsGetPoolUsage(int*, int*, int) {}

void* CMemoryPooled::AllocPooled(size_t len, bool zero, IAllocator::ECategory category,
                                 int* outLen) {
  void* result = sDefault.Alloc(static_cast< int >(len), category, outLen);
  if (zero) {
    CBasics::FastZeroMemory(result, outLen != nullptr ? *outLen : static_cast< int >(len));
  }
  return result;
}

void CMemoryPooled::FreePooled(void* ptr) {
  if (ptr != nullptr) {
    sDefault.Free(ptr);
  }
}

bool CMemoryPooled::PrivateInit(EUsageModel model, bool) {
  CMemPoolSystem::STuneInfo tune;
  tune.mNumNodeBlocks = model == kUM_Game ? 156 : 12;
  sDefault.Init(model == kUM_Game ? 40 * 1024 * 1024 : 32 * 1024 * 1024, tune);
  return true;
}

bool CMemoryPooled::PrivateShutdown() {
  sDefault.Shutdown();
  return true;
}

int CMemoryPooled::GetNumPools() { return 1; }

bool CMemoryPooled::GetPoolInfo(int pool, CPoolInfo& info) {
  if (pool > 0) {
    return false;
  }
  sDefault.StatsGetPoolInfo(info);
  return true;
}

bool CMemoryPooled::GetPoolSizes(int pool, int* sizes, int count) {
  if (pool > 0) {
    return false;
  }
  sDefault.StatsGetPoolSizes(sizes, count);
  return true;
}

bool CMemoryPooled::GetPoolUsage(int, int*, int*, int) { return false; }

int CMemoryPooled::GetPoolSizeOfPtr(const void* ptr) {
  const int poolIdx = sDefault.GetPoolIdxByPtr(ptr);
  return poolIdx < 0 ? -1 : sDefault.mPools[poolIdx].mBlockSize;
}

bool CMemoryPooled::CheckPtr(const void* ptr) {
  return sDefault.GetPoolIdxByPtr(ptr) >= 0;
}

bool CMemoryPooled::HasDebugMemory() { return false; }
