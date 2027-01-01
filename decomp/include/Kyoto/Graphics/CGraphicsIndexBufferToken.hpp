#pragma once

#include "Kyoto/Graphics/CGraphicsBufferToken.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGraphicsDeviceContext;

struct SBuildIndexBufferParams {
  SBuildIndexBufferParams();
  SBuildIndexBufferParams(uchar dataType, rstl::auto_ptr< uchar >& data, uint size,
                          EBufferType type);

  uchar mDataType;
  rstl::auto_ptr< uchar > mData;
  uint mSize;
  EBufferType mType;
};
CHECK_SIZEOF(SBuildIndexBufferParams, 0x20);

// Memory of the graphics card for the vertex numbers of a mesh's corners.
class CGraphicsIndexBufferToken {
public:
  enum EDataType : uint { kDT_Uint8, kDT_Uint16, kDT_Uint32, kDT_Invalid = 0xffffffff };
  // The values' names are guesses.
  enum ELockType : int { kLT_Read, kLT_WriteDiscard, kLT_WriteNoOverlap };

  CGraphicsIndexBufferToken();
  virtual ~CGraphicsIndexBufferToken();
  virtual void* LockBuffer(CGraphicsDeviceContext& context, ELockType type,
                           const SGraphicsBufferLockRange* range) = 0;
  virtual void UnlockBuffer(CGraphicsDeviceContext& context,
                            const SGraphicsBufferLockRange* range) = 0;

  inline uint GetSize() const { return mSize; }
  // The data type is also the power of two of an index's size.
  inline uint GetIndexCount() const { return mSize >> mDataType; }

protected:
  EDataType mDataType;
  uint mSize;
  EBufferType mType;
};
CHECK_SIZEOF(CGraphicsIndexBufferToken, 0x18);

// Locks a buffer for as long as it lives.
class CScopedGraphicsIndexBufferLocker {
public:
  CScopedGraphicsIndexBufferLocker(CGraphicsDeviceContext& context,
                                   CGraphicsIndexBufferToken& buffer,
                                   CGraphicsIndexBufferToken::ELockType type,
                                   const SGraphicsBufferLockRange* range);
  ~CScopedGraphicsIndexBufferLocker();

  inline void* GetData() const { return mData; }

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsIndexBufferToken& mBuffer;
  void* mData;
  rstl::optional_object< SGraphicsBufferLockRange > mRange;
};
CHECK_SIZEOF(CScopedGraphicsIndexBufferLocker, 0x28);
