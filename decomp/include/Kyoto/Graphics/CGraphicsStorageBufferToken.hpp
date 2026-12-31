#pragma once

#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CGraphicsDeviceContext;

// The last one is the game's, the names of the others aren't known.
enum EStorageBufferFlag { kSBF_4 = 4, kSBF_5, kSBF_6 };
typedef rstl::enum_bit_field< EStorageBufferFlag, uint, kSBF_6 > CStorageBufferFlags;

struct SBuildStorageBufferParams {
  SBuildStorageBufferParams(uint itemSize, uint count,
                            rstl::enum_bit_field< EStorageBufferFlag, uint, kSBF_6 > flags);
  SBuildStorageBufferParams(uint itemSize, uint count,
                            rstl::enum_bit_field< EStorageBufferFlag, uint, kSBF_6 > flags,
                            rstl::auto_ptr< uchar >& data, uint dataSize);

  uint mItemSize; // which of these two is which is a guess
  uint mCount;
  CStorageBufferFlags mFlags;
  rstl::auto_ptr< uchar > mData; // what it starts with, if anything
  uint mDataSize;
  int x24_; // something a buffer with flag 5 needs
};
CHECK_SIZEOF(SBuildStorageBufferParams, 0x28);

// Memory of the graphics card that shaders read or write as an array.
class CGraphicsStorageBufferToken {
public:
  // The values' names are guesses.
  enum ELockType : int { kLT_Read, kLT_WriteDiscard, kLT_WriteNoOverlap };

  CGraphicsStorageBufferToken();
  virtual ~CGraphicsStorageBufferToken();
  virtual void* LockBuffer(CGraphicsDeviceContext& context, ELockType type) = 0;
  virtual void UnlockBuffer(CGraphicsDeviceContext& context) = 0;

  // False when the parameters make no sense.
  bool SetData(const SBuildStorageBufferParams& params);

  inline uint GetDataSize() const { return mItemSize * mCount; }

protected:
  uint mItemSize;
  uint mCount;
  CStorageBufferFlags mFlags;
};
CHECK_SIZEOF(CGraphicsStorageBufferToken, 0x18);

// Locks a buffer for as long as it lives.
class CScopedGraphicsStorageBufferLocker {
public:
  CScopedGraphicsStorageBufferLocker(CGraphicsDeviceContext& context,
                                     CGraphicsStorageBufferToken& buffer,
                                     CGraphicsStorageBufferToken::ELockType type);
  ~CScopedGraphicsStorageBufferLocker();

  inline void* GetData() const { return mData; }

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsStorageBufferToken& mBuffer;
  void* mData;
};
CHECK_SIZEOF(CScopedGraphicsStorageBufferLocker, 0x18);
