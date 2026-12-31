#include "Kyoto/Graphics/CGraphicsConstantBufferToken_NVN.hpp"

CGraphicsConstantBuffer_NVN::CGraphicsConstantBuffer_NVN(uint size) : mSize(size), mAddress(0) {}

CGraphicsConstantBuffer_NVN::~CGraphicsConstantBuffer_NVN() {}

CGraphicsConstantBufferToken_NVN::CGraphicsConstantBufferToken_NVN() {}

CGraphicsConstantBufferToken_NVN::CGraphicsConstantBufferToken_NVN(
    const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN >& buffer)
: mBuffer(buffer) {}

CGraphicsConstantBufferToken_NVN::~CGraphicsConstantBufferToken_NVN() {}

void CGraphicsConstantBufferToken_NVN::SetSharedBuffer(
    const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN >& buffer) {
  mBuffer = buffer;
}

const rstl::ncrc_ptr< CGraphicsConstantBuffer_NVN >&
CGraphicsConstantBufferToken_NVN::GetSharedBuffer() const {
  return mBuffer;
}
