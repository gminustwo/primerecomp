#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken_NVN.hpp"

#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"

// What NVN counts.
static const int kSamplesPassed = 1;

static inline bool AllocResult(CGraphicsDevice_NVN& device,
                               rstl::single_ptr< NVNManaged::CBuffer >& buffer) {
  const uint size = 0x10;
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, uint(NVNUtil::get_buffer_alignment(NVNUtil::kA_9)),
      SGraphicsAllocCtx(kGMC_5, rstl::string_l("CGraphicsOcclusionQueryToken_NVN")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(size)));
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  buffer.reset(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer());
  return buffer->Init(device, builder, memory, memory->GetSize());
}

CGraphicsOcclusionQueryToken_NVN::CGraphicsOcclusionQueryToken_NVN() : mCommandsId() {}

CGraphicsOcclusionQueryToken_NVN::~CGraphicsOcclusionQueryToken_NVN() { FreeMemoryBlock(); }

void CGraphicsOcclusionQueryToken_NVN::FreeMemoryBlock() {
  if (mResult.get() != nullptr) {
    CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mResult));
    mResult.reset();
  }
}

void CGraphicsOcclusionQueryToken_NVN::Begin(CGraphicsDeviceContext& context) {
  CGraphicsDeviceContext_NVN& contextNVN = static_cast< CGraphicsDeviceContext_NVN& >(context);
  const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands = contextNVN.CommandBuffer();
  if (mResult.get() == nullptr) {
    AllocResult(contextNVN.Device(), mResult);
  }
  pfnc_nvnCommandBufferResetCounter(&commands->Commands(), kSamplesPassed);
  mCommands = commands;
  mCommandsId = TCommandBufferId();
}

void CGraphicsOcclusionQueryToken_NVN::End(CGraphicsDeviceContext& context) {
  const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands =
      static_cast< CGraphicsDeviceContext_NVN& >(context).CommandBuffer();
  pfnc_nvnCommandBufferReportCounter(&commands->Commands(), kSamplesPassed,
                                     mResult->GetAddress());
  mCommandsId = commands->GetCurrentId();
}

bool CGraphicsOcclusionQueryToken_NVN::IsComplete(CGraphicsDeviceContext&) {
  return IsCompleteInternal();
}

bool CGraphicsOcclusionQueryToken_NVN::IsCompleteInternal() const {
  return mCommands->IsCompleted(mCommandsId);
}

ulong CGraphicsOcclusionQueryToken_NVN::GetPixelCount() {
  const IGraphicsPoolAlloc& memory = *mResult->GetMemory();
  return *static_cast< const ulong* >(memory.GetPointer());
}
