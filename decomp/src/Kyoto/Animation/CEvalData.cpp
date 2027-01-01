#include "Kyoto/Animation/CEvalData.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CEvalMemBuilder.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/owned_memory.hpp"

static inline uchar* AllocBytes(size_t size) {
  return static_cast< uchar* >(
      CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"));
}

CEvalDataHandle::CEvalDataHandle(float* data, int count)
: mData(data), mSize(count * sizeof(float)), mReferences(1) {}

CEvalDataHandle::CEvalDataHandle(CInputStream& in) : mData(nullptr) {
  mSize = in.ReadUint32();
  mReferences = 1;
  mData = reinterpret_cast< float* >(AllocBytes(mSize));
  uint* const words = reinterpret_cast< uint* >(mData);
  const uint count = mSize / sizeof(uint);
  for (uint i = 0; i < count; ++i) {
    words[i] = in.ReadUint32();
  }
}

CEvalDataHandle::~CEvalDataHandle() {
  if (mData != nullptr) {
    delete mData;
    mData = nullptr;
    mSize = 0;
  }
}

void CEvalDataHandle::Release() {
  if (--mReferences == 0) {
    delete this;
  }
}

CEvalDataContext::CEvalDataContext()
: mWords(nullptr), mWordCount(0), mHandleCount(0), mHandles(nullptr) {}

CEvalDataContext::CEvalDataContext(CInputStream& in) : mWords(nullptr) {
  mWordCount = in.ReadUint32();
  mHandleCount = in.ReadUint32();
  mHandles = nullptr;
  AllocateStructure(mWordCount, mHandleCount);
  NEval::CEvalMemBuilder::SerializeInData(in, reinterpret_cast< uchar* >(mWords),
                                          mWordCount * sizeof(uint));
  for (int i = 0; i < mHandleCount; ++i) {
    mHandles[i] = NEW CEvalDataHandle(in);
  }
}

void CEvalDataContext::AllocateStructure(uint words, uint handles) {
  const rstl::memory_description room =
      rstl::calc_memory_size({rstl::memory_description::of< uint >(words),
                              rstl::memory_description::of< CEvalDataHandle* >(handles)});
  mMemory.reset(AllocBytes(room.mAlignment + room.mSize - 1));
  mWords = reinterpret_cast< uint* >((reinterpret_cast< size_t >(mMemory.get()) + 3) & ~size_t(3));
  if (mHandleCount != 0) {
    mHandles = reinterpret_cast< CEvalDataHandle** >(
        (reinterpret_cast< size_t >(mWords + words) + 7) & ~size_t(7));
  }
}

CEvalDataContext::~CEvalDataContext() {
  if (mHandles != nullptr) {
    for (int i = 0; i < mHandleCount; ++i) {
      mHandles[i]->Release();
      mHandles[i] = nullptr;
    }
  }
}

void CEvalDataContext::CreateInstance(CEvalDataContext& to) const {
  to.mWordCount = mWordCount;
  to.mHandleCount = mHandleCount;
  to.AllocateStructure(mWordCount, mHandleCount);
  CBasics::FastMemCopy(to.mWords, mWords, int(mWordCount * sizeof(uint)));
  if (mHandles != nullptr) {
    for (int i = 0; i < mHandleCount; ++i) {
      CEvalDataHandle* const handle = mHandles[i];
      handle->AddRef();
      to.mHandles[i] = handle;
    }
  }
}
