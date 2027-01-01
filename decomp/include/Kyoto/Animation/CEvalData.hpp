#pragma once

#include "rstl/single_ptr.hpp"
#include "types.h"

class CInputStream;

// A block of numbers that several contexts can share. The names of the members here are guesses.
class CEvalDataHandle {
public:
  CEvalDataHandle(float* data, int count); // takes the data
  CEvalDataHandle(CInputStream& in);
  ~CEvalDataHandle();

  inline void AddRef() { ++mReferences; }
  void Release();
  inline const float* GetData() const { return mData; }

private:
  float* mData;
  uint mSize; // in bytes
  int mReferences;
};
CHECK_SIZEOF(CEvalDataHandle, 0x10);

// The data that values are worked out from: numbers, and handles of larger blocks.
class CEvalDataContext {
public:
  CEvalDataContext();
  CEvalDataContext(CInputStream& in);
  ~CEvalDataContext();

  void AllocateStructure(uint words, uint handles);
  void CreateInstance(CEvalDataContext& to) const;

  rstl::single_ptr< uchar > mMemory; // of both, unless a builder made them
  uint* mWords;
  int mWordCount;
  int mHandleCount;
  CEvalDataHandle** mHandles;
};
CHECK_SIZEOF(CEvalDataContext, 0x20);
