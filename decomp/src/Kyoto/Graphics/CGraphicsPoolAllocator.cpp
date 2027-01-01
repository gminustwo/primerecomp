#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"

#include "Kyoto/Alloc/CMappedGraphics.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

SGraphicsPoolAttrs::SGraphicsPoolAttrs() : mType(kGMT_None), mFlags(0) {}

SGraphicsPoolAttrs::SGraphicsPoolAttrs(EGraphicsMemType type, uint flags)
: mType(type), mFlags(flags) {}

bool SGraphicsPoolAttrs::operator==(const SGraphicsPoolAttrs& other) const {
  return mType == other.mType && mFlags == other.mFlags;
}

SGraphicsAllocCtx::SGraphicsAllocCtx(EGraphicsMemCategory category, const rstl::string& name)
: mCategory(category), mName(name) {}

// The game's symbols don't name what is in here: the names are guesses.
namespace {

struct SStats {
  inline SStats() : mLive(0), mAllocs(0), mFrees(0), mBytes(0) {
    for (ulong& bytes : mBytesOfType) {
      bytes = 0;
    }
    for (ulong& bytes : mBytesOfCategory) {
      bytes = 0;
    }
  }

  inline void Add(EGraphicsMemType type, EGraphicsMemCategory category, ulong size) {
    ++mLive;
    ++mAllocs;
    mBytes += size;
    mBytesOfType[type] += size;
    mBytesOfCategory[category] += size;
  }
  inline void Remove(EGraphicsMemType type, EGraphicsMemCategory category, ulong size) {
    --mLive;
    ++mFrees;
    mBytes -= size;
    mBytesOfType[type] -= size;
    mBytesOfCategory[category] -= size;
  }

  int mLive;
  int mAllocs;
  int mFrees;
  ulong mBytes;
  ulong mBytesOfType[2];
  ulong mBytesOfCategory[kGMC_Count];
};
CHECK_SIZEOF(SStats, 0x58);

struct SRange {
  inline SRange(ulong offset, ulong size) : mOffset(offset), mSize(size) {}

  ulong mOffset;
  ulong mSize;
};

class CPool {
public:
  virtual ~CPool() {}
  virtual rstl::optional_object< SRange > Alloc(ulong size, ulong align,
                                                const SGraphicsAllocCtx& context,
                                                const SGraphicsPoolAttrs& attrs) = 0;
  virtual void Free(ulong offset, const SGraphicsAllocCtx& context) = 0;

  NVNManaged::CMemPool mPool;
};
CHECK_SIZEOF(CPool, 0x130);

// All of it for one.
class CSinglePool : public CPool {
public:
  inline explicit CSinglePool(const rstl::ncrc_ptr< SStats >& stats)
  : mUsedSize(0), mUsed(false), mStats(stats) {}
  ~CSinglePool() override {}

  rstl::optional_object< SRange > Alloc(ulong size, ulong align, const SGraphicsAllocCtx& context,
                                        const SGraphicsPoolAttrs& attrs) override {
    mUsed = true;
    mUsedSize = size;
    if (mStats.get() != nullptr) {
      mStats->Add(mPool.GetAttrs().mType, context.mCategory, size);
    }
    return rstl::optional_object< SRange >(SRange(0, mUsedSize));
  }
  void Free(ulong offset, const SGraphicsAllocCtx& context) override {
    if (mStats.get() != nullptr) {
      mStats->Remove(mPool.GetAttrs().mType, context.mCategory, mUsedSize);
    }
    mUsed = false;
    mUsedSize = 0;
  }

  ulong mUsedSize;
  bool mUsed;
  rstl::ncrc_ptr< SStats > mStats;
};
CHECK_SIZEOF(CSinglePool, 0x150);

// Blocks of one size, a power of two.
class CBlockPool : public CPool {
public:
  inline CBlockPool(uint blockSize, uint count, const rstl::ncrc_ptr< SStats >& stats)
  : mUsed(count, false)
  , mBlockSize(blockSize)
  , mBlockShift(CMath::LogBase2(blockSize))
  , mStats(stats) {}
  ~CBlockPool() override {}

  rstl::optional_object< SRange > Alloc(ulong size, ulong align, const SGraphicsAllocCtx& context,
                                        const SGraphicsPoolAttrs& attrs) override {
    const uint step = ((uint(align) + mBlockSize - 1) & -mBlockSize) >> mBlockShift;
    uint offset = 0;
    for (ulong i = 0; i < mUsed.size(); i = uint(i) + step, offset += step * mBlockSize) {
      if (mUsed[i]) {
        continue;
      }
      // The graphics card reads ahead of the code it runs.
      if ((attrs.mFlags & SGraphicsPoolAttrs::kF_ShaderCode) != 0 &&
          mPool.GetSize() - offset < size + 0x400) {
        break;
      }
      mUsed.set(i, true);
      if (mStats.get() != nullptr) {
        mStats->Add(mPool.GetAttrs().mType, context.mCategory, mBlockSize);
      }
      return rstl::optional_object< SRange >(SRange(offset, mBlockSize));
    }
    return rstl::optional_object< SRange >();
  }
  void Free(ulong offset, const SGraphicsAllocCtx& context) override {
    mUsed.set(uint(offset >> mBlockShift), false);
    if (mStats.get() != nullptr) {
      mStats->Remove(mPool.GetAttrs().mType, context.mCategory, mBlockSize);
    }
  }

  rstl::bit_vector< rstl::vector< uint, TGraphicsAllocator > > mUsed;
  uint mBlockSize;
  uint mBlockShift;
  rstl::ncrc_ptr< SStats > mStats;
};
CHECK_SIZEOF(CBlockPool, 0x160);

struct SInstance {
  inline explicit SInstance(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device)
  : mDevice(device)
  , mBlockPools(32)
  , mStats(rstl::make_ncrc_ptr< SStats >())
  , mMutex(CMutex::kR_Yes) {}

  rstl::ncrc_ptr< CGraphicsDevice_NVN > mDevice;
  // By the logarithm of the size of the blocks.
  rstl::reserved_vector< rstl::vector< rstl::ncrc_ptr< CBlockPool >, TGraphicsAllocator >, 32 >
      mBlockPools;
  rstl::vector< rstl::ncrc_ptr< CSinglePool >, TGraphicsAllocator > mSinglePools;
  rstl::ncrc_ptr< SStats > mStats;
  CMutex mMutex;
};
CHECK_SIZEOF(SInstance, 0x258);

} // namespace

static int sRefs;
static SInstance* sInstance;

namespace {

class CAllocBase : public IGraphicsPoolAlloc {
public:
  inline explicit CAllocBase(const SGraphicsAllocCtx& context) : mContext(context) {}
  ~CAllocBase() override {}

  bool CopyFrom(const void* data, ulong size, ulong offset, bool flush) override {
    if (void* to = GetPointer()) {
      CBasics::FastMemCopy(static_cast< uchar* >(to) + offset, data, size);
      if (flush) {
        Flush(offset, size);
      }
      return true;
    }
    return false;
  }
  bool ReadFrom(CInputStream& in, ulong offset, ulong size, bool flush) override {
    if (void* to = GetPointer()) {
      in.Get(static_cast< uchar* >(to) + offset, size, CInputStream::kRA_Advance);
      if (flush) {
        Flush(offset, size);
      }
      return true;
    }
    return false;
  }
  void Zero(ulong offset, ulong size, bool flush) override {
    if (void* to = GetPointer()) {
      CBasics::FastZeroMemory(static_cast< uchar* >(to) + offset, size);
      if (flush) {
        Flush(offset, size);
      }
    }
  }
  void Fill(ulong offset, ulong size, uchar value, bool flush) override {
    if (void* to = GetPointer()) {
      CBasics::FastMemSet(static_cast< uchar* >(to) + offset, value, size);
      if (flush) {
        Flush(offset, size);
      }
    }
  }
  void Flush(ulong offset, ulong size) override {
    if ((GetAttrs().mFlags & SGraphicsPoolAttrs::kF_CpuCached) != 0) {
      const ulong begin = GetOffset() + offset;
      pfnc_nvnMemoryPoolFlushMappedRange(&GetMemoryPool(), begin, size);
    }
  }
  void Invalidate(ulong offset, ulong size) override {
    const ulong begin = GetOffset() + offset;
    pfnc_nvnMemoryPoolInvalidateMappedRange(&GetMemoryPool(), begin, size);
  }
  const SGraphicsAllocCtx& GetContext() const override { return mContext; }
  void* GetPointer() override {
    return const_cast< void* >(static_cast< const IGraphicsPoolAlloc* >(this)->GetPointer());
  }

private:
  SGraphicsAllocCtx mContext;
};
CHECK_SIZEOF(CAllocBase, 0x28);

// From the allocator that is set for a while: it has a pool of its own.
class CScopedAlloc : public CAllocBase {
public:
  inline CScopedAlloc(const SGraphicsAllocCtx& context, ulong size, ulong align,
                      const SGraphicsPoolAttrs& attrs, const rstl::ncrc_ptr< SStats >& stats)
  : CAllocBase(context), mMemory(nullptr), mAttrs(attrs), mStats(stats) {
    const uint type =
        ((mAttrs.mFlags & SGraphicsPoolAttrs::kF_Physical) != 0 ? 0x20 : 0x10) |
        (mAttrs.mType == kGMT_1 ? 10 : 6);
    mMemory = static_cast< CMappedGraphics* >(
        CMemory::AllocMappedMemory(size, IAllocator::EHint(0x402), IMappedMemory::EType(type),
                                   IAllocator::EScope(1), align, "NA", "CGraphicsPoolAllocScoped"));
    mAttrs.mFlags = mMemory->GetPool().GetPool().GetAttrs().mFlags;
    if (mStats.get() != nullptr) {
      const ulong bytes = mMemory->GetSize();
      mStats->Add(mAttrs.mType, GetContext().mCategory, bytes);
    }
  }
  ~CScopedAlloc() override {
    if (mMemory != nullptr) {
      CMutex* mutex = sInstance != nullptr ? &sInstance->mMutex : nullptr;
      if (mutex != nullptr) {
        mutex->Lock();
      }
      if (mStats.get() != nullptr) {
        const ulong bytes = mMemory->GetSize();
        mStats->Remove(mAttrs.mType, GetContext().mCategory, bytes);
      }
      if (mutex != nullptr) {
        mutex->Unlock();
      }
      CMemory::FreeMappedMemory(mMemory);
    }
  }

  NVNmemoryPool& GetMemoryPool() override { return mMemory->Pool().Pool().Pool(); }
  const NVNmemoryPool& GetMemoryPool() const override {
    return mMemory->GetPool().GetPool().GetPool();
  }
  ulong GetOffset() const override { return mMemory->GetOffset(); }
  ulong GetSize() const override { return mMemory->GetSize(); }
  const SGraphicsPoolAttrs& GetAttrs() const override { return mAttrs; }
  using CAllocBase::GetPointer;
  const void* GetPointer() const override {
    return mMemory != nullptr ? mMemory->GetAddress() : nullptr;
  }

private:
  CMappedGraphics* mMemory;
  SGraphicsPoolAttrs mAttrs;
  rstl::ncrc_ptr< SStats > mStats;
};
CHECK_SIZEOF(CScopedAlloc, 0x48);

class CPoolAlloc : public CAllocBase {
public:
  inline CPoolAlloc(const SGraphicsAllocCtx& context, ulong offset, ulong size,
                    const rstl::ncrc_ptr< CPool >& pool)
  : CAllocBase(context), mOffset(offset), mSize(size), mPool(pool) {}
  ~CPoolAlloc() override {
    if (mPool.get() != nullptr) {
      CMutex* mutex = sInstance != nullptr ? &sInstance->mMutex : nullptr;
      if (mutex != nullptr) {
        mutex->Lock();
      }
      mPool->Free(mOffset, GetContext());
      if (mutex != nullptr) {
        mutex->Unlock();
      }
    }
  }

  NVNmemoryPool& GetMemoryPool() override { return mPool->mPool.Pool(); }
  const NVNmemoryPool& GetMemoryPool() const override { return mPool->mPool.GetPool(); }
  ulong GetOffset() const override { return mOffset; }
  ulong GetSize() const override { return mSize; }
  const SGraphicsPoolAttrs& GetAttrs() const override { return mPool->mPool.GetAttrs(); }
  using CAllocBase::GetPointer;
  const void* GetPointer() const override {
    if (mPool.get() != nullptr) {
      if (const void* memory = pfnc_nvnMemoryPoolMap(&mPool->mPool.GetPool())) {
        return static_cast< const uchar* >(memory) + mOffset;
      }
    }
    return nullptr;
  }

private:
  ulong mOffset;
  ulong mSize;
  rstl::ncrc_ptr< CPool > mPool;
};
CHECK_SIZEOF(CPoolAlloc, 0x48);

} // namespace

void CGraphicsPoolAllocator::Initialize(const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device) {
  sInstance = new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) SInstance(device);
}

void CGraphicsPoolAllocator::Shutdown() {
  delete sInstance;
  sInstance = nullptr;
}

bool CGraphicsPoolAllocator::IsInitialized() { return sInstance != nullptr; }

typedef rstl::ncrc_ptr< IGraphicsPoolAlloc > TAlloc;

// A block of a pool, a new one if none has room.
static inline TAlloc AllocBlock(SInstance& instance, ulong size, ulong align,
                                const SGraphicsAllocCtx& context,
                                const SGraphicsPoolAttrs& attrs) {
  const uint blockSize = CMath::CeilingPowerOfTwo(uint(size));
  const uint most = CMath::CeilingPowerOfTwo(uint(size) + uint(align) - 1);
  const uint first = CMath::LogBase2(blockSize);
  const uint end = CMath::LogBase2(most) + 1;
  for (uint i = first; i < end; ++i) {
    rstl::vector< rstl::ncrc_ptr< CBlockPool >, TGraphicsAllocator >& pools =
        instance.mBlockPools[i];
    for (int j = pools.size() - 1; j >= 0; --j) {
      CBlockPool& pool = *pools[j];
      if (pool.mPool.GetAttrs().mType == attrs.mType &&
          pool.mPool.GetAttrs().mFlags == attrs.mFlags) {
        const rstl::optional_object< SRange > range =
            static_cast< CPool& >(pool).Alloc(size, align, context, attrs);
        if (range.valid()) {
          const uint offset = uint(range->mOffset);
          return rstl::make_ncrc_ptr< CPoolAlloc >(context, offset, size, pools[j]);
        }
      }
    }
  }

  const uint count = blockSize > 0x4000 ? 2 : 10;
  const uint bytes = (count * blockSize + 0xfff) & ~0xfffu;
  const uint memoryBytes =
      (attrs.mFlags & SGraphicsPoolAttrs::kF_ShaderCode) != 0 ? bytes + 0x1000 : bytes;
  rstl::single_ptr< uchar > memory(static_cast< uchar* >(CMemory::Alloc(
      memoryBytes, IAllocator::EHint(3), IAllocator::EScope(1), 0x1000, "NA", "uint8")));
  const rstl::ncrc_ptr< CBlockPool > pool = rstl::make_ncrc_ptr< CBlockPool >(
      blockSize, blockSize != 0 ? bytes / blockSize : 0, instance.mStats);
  if (!pool->mPool.Init(*instance.mDevice, rstl::move(memory), 0, memoryBytes, attrs)) {
    return TAlloc();
  }
  rstl::vector< rstl::ncrc_ptr< CBlockPool >, TGraphicsAllocator >& pools =
      instance.mBlockPools[first];
  rstl::reserve_by_doubling(pools, pools.size() + 1ul, 1);
  pools.push_back(pool);
  const rstl::optional_object< SRange > range =
      static_cast< CPool& >(*pool).Alloc(uint(size), uint(align), context, attrs);
  if (!range.valid()) {
    return TAlloc();
  }
  return rstl::make_ncrc_ptr< CPoolAlloc >(context, range->mOffset, uint(size), pool);
}

// A pool of its own, one that is free if it fits.
static inline TAlloc AllocSingle(SInstance& instance, ulong size, ulong align,
                                 const SGraphicsAllocCtx& context,
                                 const SGraphicsPoolAttrs& attrs) {
  const uint special =
      attrs.mFlags & (SGraphicsPoolAttrs::kF_Physical | SGraphicsPoolAttrs::kF_Virtual);
  ulong bytes = (size + 0xfff) & ~0xffful;
  if ((attrs.mFlags & SGraphicsPoolAttrs::kF_ShaderCode) != 0 && bytes - size < 0x400) {
    bytes += 0x1000;
  }
  rstl::ncrc_ptr< CSinglePool > pool;
  if (special == 0) {
    int best = -1;
    ulong bestRest = ulong(-1);
    for (int i = 0; i < instance.mSinglePools.size(); ++i) {
      const CSinglePool& other = *instance.mSinglePools[i];
      const NVNManaged::CMemPool& memory = other.mPool;
      if (other.mUsed || memory.GetAttrs().mType != attrs.mType || memory.GetSize() < bytes ||
          memory.GetAttrs().mFlags != attrs.mFlags || ulong(memory.GetMemory()) % align != 0) {
        continue;
      }
      const ulong rest = memory.GetSize() - bytes;
      if (rest < bestRest) {
        best = i;
        bestRest = rest;
        if (rest == 0) {
          break;
        }
      }
    }
    if (best != -1) {
      pool = instance.mSinglePools[best];
    }
  }
  if (pool.get() == nullptr) {
    if ((attrs.mFlags & (SGraphicsPoolAttrs::kF_Physical | SGraphicsPoolAttrs::kF_Virtual)) != 0) {
      bytes = (bytes + 0xffff) & ~0xfffful;
    }
    rstl::single_ptr< uchar > memory;
    if ((attrs.mFlags & SGraphicsPoolAttrs::kF_Virtual) == 0) {
      memory.reset(static_cast< uchar* >(
          CMemory::Alloc(bytes, IAllocator::EHint(2), IAllocator::EScope(1),
                         align > 0x1000 ? align : 0x1000, "NA", "uint8")));
    }
    rstl::ncrc_ptr< CSinglePool > made = rstl::make_ncrc_ptr< CSinglePool >(instance.mStats);
    if (!made->mPool.Init(*instance.mDevice, rstl::move(memory), 0, bytes, attrs)) {
      return TAlloc();
    }
    if (special == 0) {
      rstl::reserve_by_doubling(instance.mSinglePools, instance.mSinglePools.size() + 1ul, 1);
      instance.mSinglePools.push_back(made);
    }
    pool = rstl::move(made);
  }
  const rstl::optional_object< SRange > range =
      static_cast< CPool& >(*pool).Alloc(size, align, context, attrs);
  if (!range.valid()) {
    return TAlloc();
  }
  return rstl::make_ncrc_ptr< CPoolAlloc >(context, range->mOffset, size, pool);
}

rstl::ncrc_ptr< IGraphicsPoolAlloc >
CGraphicsPoolAllocator::Alloc(ulong size, ulong align, const SGraphicsAllocCtx& context,
                              const SGraphicsPoolAttrs& attrs) {
  SInstance* instance = sInstance;
  if (instance == nullptr) {
    return TAlloc();
  }
  instance->mMutex.Lock();
  TAlloc result;
  if (CMemory::GetScopedAllocator() != nullptr &&
      (attrs.mFlags & SGraphicsPoolAttrs::kF_ShaderCode) == 0) {
    result = rstl::make_ncrc_ptr< CScopedAlloc >(context, size, align, attrs, instance->mStats);
  } else if ((attrs.mFlags &
              (SGraphicsPoolAttrs::kF_Physical | SGraphicsPoolAttrs::kF_Virtual)) == 0 &&
             size <= 0xffffffff && align <= 0x1000) {
    result = AllocBlock(*instance, size, align, context, attrs);
  } else {
    result = AllocSingle(*instance, size, align, context, attrs);
  }
  instance->mMutex.Unlock();
  return result;
}

CGraphicsPoolAllocatorRef::CGraphicsPoolAllocatorRef(
    const rstl::ncrc_ptr< CGraphicsDevice_NVN >& device) {
  if (sRefs == 0) {
    CGraphicsPoolAllocator::Initialize(device);
  }
  ++sRefs;
}

CGraphicsPoolAllocatorRef::~CGraphicsPoolAllocatorRef() {
  if (--sRefs == 0) {
    CGraphicsPoolAllocator::Shutdown();
  }
}
