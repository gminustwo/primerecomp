#pragma once

#include "types.h"

class IAllocator;

// Which allocator owns each megabyte of a range.
class CMemoryAllocatorTable {
public:
  CMemoryAllocatorTable();
  ~CMemoryAllocatorTable();

  static size_t CalcTableMemSize(size_t len);

  bool Initialize(const void* start, size_t len, void* table, size_t tableLen);
  void* Shutdown(); // returns the table for the caller to free
  bool Set(const void* ptr, size_t len, const IAllocator* allocator);
  IAllocator* Get(const void* ptr) const;
  bool IsInitialized() const;

private:
  enum { kPageShift = 20, kPageMask = (1 << kPageShift) - 1 };

  const uchar* mStart;
  size_t mLen;
  IAllocator** mTable;
  size_t mNumPages;
};
CHECK_SIZEOF(CMemoryAllocatorTable, 0x20);
