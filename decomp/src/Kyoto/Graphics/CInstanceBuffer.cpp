#include "Kyoto/Graphics/CInstanceBuffer.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"

CInstanceBuffer::CInstanceBuffer(const NRenderInstanced::SInstanceDataDesc& desc)
: mVertexBuffer(NRenderInstanced::build_instance_buffer(desc, mBuffers, 0))
, mFormat(mVertexBuffer->GetComponentMask()) {}

CInstanceBuffer::~CInstanceBuffer() {}

void CInstanceBuffer::AppendInstanceData(uint buffer, const uchar* data, uint size) {
  NRenderInstanced::SInstanceBufferDesc& desc = mBuffers[buffer];
  CBasics::FastMemCopy(desc.mData + desc.mWritten, data, size);
  desc.mWritten += size;
}

uchar* CInstanceBuffer::PrepareRegionForWrite(uint buffer, uint instanceCount) {
  NRenderInstanced::SInstanceBufferDesc& desc = mBuffers[buffer];
  const uint start = desc.mWritten;
  desc.mWritten = start + desc.mStride * instanceCount;
  return desc.mData + start;
}

uint CInstanceBuffer::GetCurrentInstanceOffset(uint buffer) {
  const NRenderInstanced::SInstanceBufferDesc& desc = mBuffers[buffer];
  return desc.mWritten / desc.mStride;
}

const NRenderInstanced::TVertexBuffer& CInstanceBuffer::GetInstanceBuffer() const { return mVertexBuffer; }

NRenderInstanced::TComponents CInstanceBuffer::GetFormat() const { return mFormat; }

void CInstanceBuffer::ResetForWrite() {
  for (NRenderInstanced::SInstanceBufferDesc& desc : mBuffers) {
    desc.mRequiredSize = 0;
    desc.mData = nullptr;
    desc.mWritten = 0;
  }
}

void CInstanceBuffer::AccumulateRequiredSpace(uint buffer, uint size) { mBuffers[buffer].mRequiredSize += size; }

void CInstanceBuffer::AllocateAndMapBuffer(CGraphicsDeviceContext& context) {
  for (NRenderInstanced::SInstanceBufferDesc& desc : mBuffers) {
    if (desc.mRequiredSize != 0) {
      CGraphicsUtil::ExpandVertexBufferIfRequired(*mVertexBuffer, desc.mBuffer, desc.mCapacity, desc.mRequiredSize);
      desc.mData = static_cast< uchar* >(mVertexBuffer->LockBuffer(
          context, desc.mBuffer, CGraphicsVertexBufferToken::ELockType(2), nullptr));
    }
  }
}

void CInstanceBuffer::UnmapBuffer(CGraphicsDeviceContext& context) {
  for (NRenderInstanced::SInstanceBufferDesc& desc : mBuffers) {
    if (desc.mData != nullptr) {
      mVertexBuffer->UnlockBuffer(context, desc.mBuffer, nullptr);
      desc.mData = nullptr;
    }
  }
}
