#pragma once

#include "types.h"

// A part of a file in memory, and the part of the last request that it has.
class CFSBuffer {
public:
  CFSBuffer();
  virtual ~CFSBuffer();
  virtual void* GetMemory() const = 0;
  virtual ulong GetMaxSize() const = 0;

  ulong GetSize() const;
  void Validate(const ulong& handle, ulong offset, ulong len);
  // Forgets what it has; returns the memory to fill.
  void* Invalidate();
  bool CalcIntersection(const ulong& handle, ulong offset, ulong len);
  bool GetIntersectionRange(ulong& start, ulong& size) const;
  void* GetIntersectionMemory() const;

private:
  ulong mHandle;
  // Offsets in the file.
  ulong mStart;
  ulong mIntersectionStart;
  ulong mIntersectionEnd;
  ulong mEnd;
};
CHECK_SIZEOF(CFSBuffer, 0x30);
