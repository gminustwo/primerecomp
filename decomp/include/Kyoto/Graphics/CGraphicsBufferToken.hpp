#pragma once

#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CGraphicsDeviceContext;

// The last ones are the game's, the names of the others aren't known.
enum EBufferType : uchar { kBT_0, kBT_1, kBT_2, kBT_Invalid = 0xff };
enum EBufferCPUAccess { kBCA_8 = 8 };
enum EBufferView { kBV_8 = 8 };
typedef rstl::enum_bit_field< EBufferCPUAccess, uchar, kBCA_8 > CBufferCPUAccess;
typedef rstl::enum_bit_field< EBufferView, uchar, kBV_8 > CBufferViews;

enum EBufferLockType : uchar {
  kBLT_Read,
  kBLT_ReadNoFlush,
  kBLT_WriteDiscard,
  kBLT_WriteNoOverlap
};

struct SBuildBufferParams {
  SBuildBufferParams(EBufferType type,
                     rstl::enum_bit_field< EBufferCPUAccess, uchar, kBCA_8 > cpuAccess,
                     rstl::enum_bit_field< EBufferView, uchar, kBV_8 > views,
                     const rstl::auto_ptr< uchar >& data, uint size);

  EBufferType mType;
  CBufferCPUAccess mCPUAccess;
  CBufferViews mViews;
  rstl::auto_ptr< uchar > mData; // what it starts with, if anything
  uint mSize;
};
CHECK_SIZEOF(SBuildBufferParams, 0x20);

// Part of a buffer, in bytes.
struct SGraphicsBufferLockRange {
  uint mOffset;
  uint mSize;
};
CHECK_SIZEOF(SGraphicsBufferLockRange, 0x8);

// What some lock needs while it lasts. The name is a guess.
class IGraphicsBufferLockData {
public:
  virtual ~IGraphicsBufferLockData() {}
};

struct SGraphicsBufferLockDesc {
  SGraphicsBufferLockDesc(EBufferLockType type, const SGraphicsBufferLockRange& range);
  inline ~SGraphicsBufferLockDesc() {
    if (IGraphicsBufferLockData* lockData = x18_) {
      x18_ = nullptr;
      delete lockData;
    }
  }

  EBufferLockType mType;
  SGraphicsBufferLockRange mRange;
  void* mData; // null when it failed
  IGraphicsBufferLockData* x18_;
};
CHECK_SIZEOF(SGraphicsBufferLockDesc, 0x20);

// Memory of the graphics card for anything.
class CGraphicsBufferToken {
public:
  CGraphicsBufferToken();
  virtual ~CGraphicsBufferToken();
  virtual bool LockBuffer(CGraphicsDeviceContext& context, SGraphicsBufferLockDesc& desc) = 0;
  virtual void UnlockBuffer(CGraphicsDeviceContext& context, SGraphicsBufferLockDesc& desc) = 0;
  virtual void ResizeBuffer(uint size) = 0;

  void SetBase(uint size, rstl::enum_bit_field< EBufferCPUAccess, uchar, kBCA_8 > cpuAccess,
               rstl::enum_bit_field< EBufferView, uchar, kBV_8 > views);

protected:
  uint mSize;
  CBufferCPUAccess mCPUAccess;
  CBufferViews mViews;
};
CHECK_SIZEOF(CGraphicsBufferToken, 0x10);

// Locks a buffer for as long as it lives.
class CScopedGraphicsBufferLocker {
public:
  CScopedGraphicsBufferLocker(CGraphicsDeviceContext& context, CGraphicsBufferToken& buffer,
                              EBufferLockType type, const SGraphicsBufferLockRange& range);
  ~CScopedGraphicsBufferLocker();

  inline void* GetData() const { return mDesc.mData; }

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsBufferToken& mBuffer;
  SGraphicsBufferLockDesc mDesc;
};
CHECK_SIZEOF(CScopedGraphicsBufferLocker, 0x30);
