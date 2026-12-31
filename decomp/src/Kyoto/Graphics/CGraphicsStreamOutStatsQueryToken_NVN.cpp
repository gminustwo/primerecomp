#include "Kyoto/Graphics/CGraphicsStreamOutStatsQueryToken_NVN.hpp"

#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"

// What NVN counts.
static const int kPrimitivesWritten = 0xe;
static const int kPrimitivesNeeded = 0xd;

static bool AllocResult(CGraphicsDeviceContext_NVN& context,
                        rstl::single_ptr< NVNManaged::CBuffer >& buffer) {
  const uint size = 0x10;
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, uint(NVNUtil::get_buffer_alignment(NVNUtil::kA_9)),
      SGraphicsAllocCtx(kGMC_5, rstl::string_l("CGraphicsStreamOutStatsQueryToken_NVN")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(size)));
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  buffer.reset(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer());
  return buffer->Init(context.Device(), builder, memory, memory->GetSize());
}

static inline ulong ReadResult(const NVNManaged::CBuffer& buffer) {
  const IGraphicsPoolAlloc& memory = *buffer.GetMemory();
  return *static_cast< const ulong* >(memory.GetPointer());
}

CGraphicsStreamOutStatsQueryToken_NVN::CGraphicsStreamOutStatsQueryToken_NVN() : mCommandsId() {}

CGraphicsStreamOutStatsQueryToken_NVN::~CGraphicsStreamOutStatsQueryToken_NVN() {
  FreeMemoryBlocks();
}

void CGraphicsStreamOutStatsQueryToken_NVN::FreeMemoryBlocks() {
  if (mWritten.get() != nullptr) {
    CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mWritten));
    mWritten.reset();
  }
  if (mNeeded.get() != nullptr) {
    CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mNeeded));
    mNeeded.reset();
  }
}

void CGraphicsStreamOutStatsQueryToken_NVN::Begin(CGraphicsDeviceContext& context) {
  CGraphicsDeviceContext_NVN& contextNVN = static_cast< CGraphicsDeviceContext_NVN& >(context);
  const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands = contextNVN.CommandBuffer();
  if ((mWritten.get() != nullptr && mNeeded.get() != nullptr) ||
      (AllocResult(contextNVN, mWritten) && AllocResult(contextNVN, mNeeded))) {
    pfnc_nvnCommandBufferResetCounter(&commands->Commands(), kPrimitivesWritten);
    pfnc_nvnCommandBufferResetCounter(&commands->Commands(), kPrimitivesNeeded);
    mCommands = commands;
    mCommandsId = TCommandBufferId();
  }
}

void CGraphicsStreamOutStatsQueryToken_NVN::End(CGraphicsDeviceContext& context) {
  const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands =
      static_cast< CGraphicsDeviceContext_NVN& >(context).CommandBuffer();
  pfnc_nvnCommandBufferReportCounter(&commands->Commands(), kPrimitivesWritten,
                                     mWritten->GetAddress());
  pfnc_nvnCommandBufferReportCounter(&commands->Commands(), kPrimitivesNeeded,
                                     mNeeded->GetAddress());
  mCommandsId = commands->GetCurrentId();
}

bool CGraphicsStreamOutStatsQueryToken_NVN::IsComplete(CGraphicsDeviceContext&) {
  if (!IsCompleteInternal()) {
    return false;
  }
  const ulong written = ReadResult(*mWritten);
  const ulong needed = ReadResult(*mNeeded);
  mStats.mPrimitivesWritten = uint(written);
  mStats.mOverflowed = written < needed;
  return true;
}

bool CGraphicsStreamOutStatsQueryToken_NVN::IsCompleteInternal() const {
  return mCommands->IsCompleted(mCommandsId);
}

const SStreamOutStats& CGraphicsStreamOutStatsQueryToken_NVN::GetResults() const {
  return mStats;
}
