#pragma once

#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

class CGraphicsDeviceContext;

// The vertex buffers for the copies of one kind of model. First everybody says how much room is needed, then the
// buffers are mapped and written.
class CInstanceBuffer {
public:
  explicit CInstanceBuffer(const NRenderInstanced::SInstanceDataDesc& desc);
  ~CInstanceBuffer();

  void AppendInstanceData(uint buffer, const uchar* data, uint size);
  uchar* PrepareRegionForWrite(uint buffer, uint instanceCount);
  uint GetCurrentInstanceOffset(uint buffer);
  const NRenderInstanced::TVertexBuffer& GetInstanceBuffer() const;
  NRenderInstanced::TComponents GetFormat() const;
  void ResetForWrite();
  void AccumulateRequiredSpace(uint buffer, uint size);
  void AllocateAndMapBuffer(CGraphicsDeviceContext& context);
  void UnmapBuffer(CGraphicsDeviceContext& context);

  inline uint GetStride(uint buffer) const { return mBuffers[buffer].mStride; }
  inline int GetBufferCount() const { return mBuffers.size(); } // the name is a guess

private:
  rstl::vector< NRenderInstanced::SInstanceBufferDesc, NRenderInstanced::TAllocator > mBuffers;
  NRenderInstanced::TVertexBuffer mVertexBuffer;
  NRenderInstanced::TComponents mFormat;

public:
  rstl::intrusive_list_hook< CInstanceBuffer, 0, false > mFreeListHook;
};
CHECK_SIZEOF(CInstanceBuffer, 0x38);
CHECK_OFFSETOF(CInstanceBuffer, mFreeListHook, 0x28);
