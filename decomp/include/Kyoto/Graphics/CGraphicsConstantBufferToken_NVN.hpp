#pragma once

#include "Kyoto/Graphics/CGraphicsConstantBufferToken.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Where variables of shaders are. The field names are guesses.
class CGraphicsConstantBuffer_NVN {
public:
  explicit CGraphicsConstantBuffer_NVN(uint size);
  ~CGraphicsConstantBuffer_NVN();

  inline uint GetSize() const { return mSize; }
  inline ulong GetAddress() const { return mAddress; }
  inline void SetAddress(ulong address) { mAddress = address; }

private:
  uint mSize;
  ulong mAddress; // 0 before it is written
};
CHECK_SIZEOF(CGraphicsConstantBuffer_NVN, 0x10);

class CGraphicsConstantBufferToken_NVN : public CGraphicsConstantBufferToken {
public:
  CGraphicsConstantBufferToken_NVN();
  explicit CGraphicsConstantBufferToken_NVN(
      const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN >& buffer);
  ~CGraphicsConstantBufferToken_NVN() override;

  void SetSharedBuffer(const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN >& buffer);
  const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN >& GetSharedBuffer() const;

private:
  rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN > mBuffer;
};
CHECK_SIZEOF(CGraphicsConstantBufferToken_NVN, 0x18);
