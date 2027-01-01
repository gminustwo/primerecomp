#include "Kyoto/Alloc/CMemoryAllocatorTable.hpp"

#include "Kyoto/Basics/CBasics.hpp"

CMemoryAllocatorTable::CMemoryAllocatorTable()
: mStart(nullptr), mLen(0), mTable(nullptr), mNumPages(0) {}

CMemoryAllocatorTable::~CMemoryAllocatorTable() {}

size_t CMemoryAllocatorTable::CalcTableMemSize(size_t len) {
  return ((len + kPageMask) >> kPageShift) * sizeof(IAllocator*);
}

bool CMemoryAllocatorTable::Initialize(const void* start, size_t len, void* table,
                                       size_t tableLen) {
  if (mTable != nullptr) {
    return false;
  }
  if (start == nullptr || len == 0 || table == nullptr || tableLen == 0) {
    return false;
  }
  if (((reinterpret_cast< size_t >(start) | len) & kPageMask) != 0) {
    return false;
  }
  if (tableLen < CalcTableMemSize(len)) {
    return false;
  }
  mStart = static_cast< const uchar* >(start);
  mLen = len;
  mTable = static_cast< IAllocator** >(table);
  mNumPages = (len + kPageMask) >> kPageShift;
  CBasics::FastZeroMemory(table, tableLen);
  return true;
}

void* CMemoryAllocatorTable::Shutdown() {
  void* table = mTable;
  mStart = nullptr;
  mLen = 0;
  mTable = nullptr;
  mNumPages = 0;
  return table;
}

bool CMemoryAllocatorTable::Set(const void* ptr, size_t len, const IAllocator* allocator) {
  const uchar* start = static_cast< const uchar* >(ptr);
  if (mTable == nullptr || start == nullptr || len == 0) {
    return false;
  }
  if (((reinterpret_cast< size_t >(start) | len) & kPageMask) != 0) {
    return false;
  }
  if (start < mStart || start + len > mStart + mLen) {
    return false;
  }
  CBasics::FastMemFill(mTable + (static_cast< size_t >(start - mStart) >> kPageShift),
                       (len >> kPageShift) * sizeof(IAllocator*), &allocator, sizeof(allocator));
  return true;
}

IAllocator* CMemoryAllocatorTable::Get(const void* ptr) const {
  return mTable[static_cast< size_t >(static_cast< const uchar* >(ptr) - mStart) >> kPageShift];
}

bool CMemoryAllocatorTable::IsInitialized() const { return mTable != nullptr; }
