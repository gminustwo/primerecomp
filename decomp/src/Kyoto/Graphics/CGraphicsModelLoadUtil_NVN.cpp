#include "Kyoto/Graphics/CGraphicsModelLoadUtil.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsModelLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken_NVN.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/string.hpp"

typedef rstl::vector< rstl::ncrc_ptr< IGraphicsPoolAlloc > > TMemory;

static inline void allocate_buffers(rstl::vector< SGraphicsLoadBuffer >& buffers, TMemory& memory, uint alignment,
                                    uint readAlignment, EGraphicsMemCategory category) {
  for (int i = 0; i < buffers.size(); ++i) {
    const uint size = buffers[i].mSize;
    memory[i] = CGraphicsPoolAllocator::Alloc(
        size, alignment < readAlignment ? readAlignment : alignment,
        SGraphicsAllocCtx(category, rstl::string_l("CGraphicsModelLoadUtil::AllocateResources")),
        SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(size)));
    buffers[i].mData = static_cast< uchar* >(memory[i]->GetPointer());
  }
}

void CGraphicsModelLoadUtil::AllocateResources(SGraphicsModelLoadData& load) {
  load.mVertexMemory.resize(load.mVertexBuffers.size(), rstl::ncrc_ptr< IGraphicsPoolAlloc >());
  load.mIndexMemory.resize(load.mIndexBuffers.size(), rstl::ncrc_ptr< IGraphicsPoolAlloc >());
  const CMemory::CScopedAllocatorPusher allocator(load.mTag.GetAllocator(), load.mTag.GetTypeRef(), load.mTag.GetId(),
                                                  load.mTag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  const uint vertexAlignment = NVNUtil::get_buffer_alignment(NVNUtil::TAccess(1));
  const uint indexAlignment = NVNUtil::get_buffer_alignment(NVNUtil::TAccess(8));
  allocate_buffers(load.mVertexBuffers, load.mVertexMemory, vertexAlignment, load.mReadAlignment, kGMC_1);
  allocate_buffers(load.mIndexBuffers, load.mIndexMemory, indexAlignment, load.mReadAlignment, kGMC_0);
}

void CGraphicsModelLoadUtil::CleanupResources(SGraphicsModelLoadData& load) {
  load.mVertexBuffers.clear();
  load.mIndexBuffers.clear();
  load.mVertexMemory.clear();
  load.mIndexMemory.clear();
}

// The buffer that lies in this memory, or none.
[[gnu::noinline]] static rstl::ncrc_ptr< NVNManaged::CBuffer >
build_buffer(CGraphicsDevice_NVN& device, const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory) {
  memory->Flush(0, memory->GetSize());
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  const rstl::ncrc_ptr< NVNManaged::CBuffer > buffer = rstl::make_ncrc_ptr< NVNManaged::CBuffer >();
  if (!buffer->Init(device, builder, memory, memory->GetSize())) {
    return rstl::ncrc_ptr< NVNManaged::CBuffer >();
  }
  return buffer;
}

[[gnu::noinline]] static void load_vertex_buffers(CInputStream& in, SGraphicsModelLoadData& load,
                                                  CGraphicsModelLoadUtil::TVertexBuffers& buffers,
                                                  SBuildVertexBufferParams::ECPUAccess access) {
  CGraphicsDevice_NVN& device = static_cast< CGraphicsDevice_NVN& >(CGraphicsServerDevice::DefaultDevice());
  const CChunkDescriptor chunk(in);
  const uint count = in.ReadUint32();
  buffers.clear();
  buffers.reserve(count);
  uint next = 0;
  for (uint i = 0; i < count; ++i) {
    NVertexBufferNVN::SLoadContext context;
    context.mVertexCount = in.ReadUint32();
    context.mComponents = TVertexDataComponents(in);
    context.mCpuAccess = access;
    const uchar bufferCount = in.ReadUint8();
    for (int j = 0; j < bufferCount; ++j) {
      rstl::ncrc_ptr< NVNManaged::CBuffer > buffer = build_buffer(device, load.mVertexMemory[next]);
      if (!buffer) {
        return;
      }
      context.mBuffers.push_back(buffer);
      ++next;
    }
    rstl::ncrc_ptr< CGraphicsVertexBufferToken_NVN > token = rstl::make_ncrc_ptr< CGraphicsVertexBufferToken_NVN >();
    if (!token->BuildFromContext(device.InputMap(), context)) {
      return;
    }
    buffers.push_back(rstl::move(token));
  }
}

void CGraphicsModelLoadUtil::LoadNormalVertexBuffers(CInputStream& in, SGraphicsModelLoadData& load,
                                                     TVertexBuffers& buffers) {
  load_vertex_buffers(in, load, buffers, SBuildVertexBufferParams::kCA_0);
}

void CGraphicsModelLoadUtil::LoadSkinnedVertexBuffers(CInputStream& in, SGraphicsModelLoadData& load,
                                                      TVertexBuffers& buffers) {
  load_vertex_buffers(in, load, buffers, SBuildVertexBufferParams::kCA_1);
}

void CGraphicsModelLoadUtil::LoadNormalIndexBuffers(CInputStream& in, SGraphicsModelLoadData& load,
                                                    TIndexBuffers& buffers) {
  CGraphicsDevice_NVN& device = static_cast< CGraphicsDevice_NVN& >(CGraphicsServerDevice::DefaultDevice());
  const CChunkDescriptor chunk(in);
  const uint count = in.ReadUint32();
  buffers.clear();
  buffers.reserve(count);
  for (uint i = 0; i < count; ++i) {
    NIndexBufferNVN::SLoadContext context;
    context.mDataType = CGraphicsIndexBufferToken::EDataType(uchar(in.ReadUint32()));
    context.mBuffer = build_buffer(device, load.mIndexMemory[i]);
    if (!context.mBuffer) {
      return;
    }
    rstl::ncrc_ptr< CGraphicsIndexBufferToken_NVN > token = rstl::make_ncrc_ptr< CGraphicsIndexBufferToken_NVN >();
    if (!token->BuildFromContext(context)) {
      return;
    }
    buffers.push_back(rstl::move(token));
  }
}
