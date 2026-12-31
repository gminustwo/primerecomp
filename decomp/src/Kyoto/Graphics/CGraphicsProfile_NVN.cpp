#include "Kyoto/Graphics/CGraphicsProfile_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"

namespace NGraphicsPerf {

static inline bool is_zcull(EMetric metric) { return metric >= kM_ZCull0 && metric <= kM_ZCull3; }

static inline NVNcounterType to_counter(EMetric metric) {
  if (is_zcull(metric)) {
    return NVN_COUNTER_TYPE_ZCULL_STATS;
  }
  return metric >= kM_FirstCounter && metric <= kM_LastCounter ? NVNcounterType(metric) : NVN_COUNTER_TYPE_SAMPLES_PASSED;
}

static inline CGraphicsQueueCommandBuffer_NVN& commands_of(CGraphicsDeviceContext& context) {
  return *static_cast< CGraphicsDeviceContext_NVN& >(context).CommandBuffer();
}

CGraphicsProfile_NVN::CGraphicsProfile_NVN() {
  mMask = TMetricMask(0);
  mBlocks.resize(kCounterCount, uchar(kNoBlock));
  mCommandsId.mValue = 0;
}

CGraphicsProfile_NVN::~CGraphicsProfile_NVN() { FreeMemoryBlocks(); }

void CGraphicsProfile_NVN::FreeMemoryBlocks() {
  CFrameDelayedKiller_NVN::AddBuffer(rstl::move(mBuffer));
  mAddresses.clear();
}

void CGraphicsProfile_NVN::Begin(CGraphicsDeviceContext& context) {
  NVNcommandBuffer& commands = commands_of(context).Commands();
  for (int i = 0; i < kCounterCount; ++i) {
    const uchar block = mBlocks[ulong(i)];
    if (block == kNoBlock || i == kEndTime) {
      continue;
    }
    if (i == NVN_COUNTER_TYPE_TIMESTAMP) {
      pfnc_nvnCommandBufferReportCounter(&commands, NVN_COUNTER_TYPE_TIMESTAMP, mAddresses[block]);
    } else {
      pfnc_nvnCommandBufferResetCounter(&commands, i);
    }
  }
  mCommandsId.mValue = 0;
}

ulong CGraphicsProfile_NVN::GetGpuAddressForCounter(NVNcounterType counter) const {
  return mAddresses[mBlocks[uint(counter)]];
}

void CGraphicsProfile_NVN::End(CGraphicsDeviceContext& context) {
  CGraphicsQueueCommandBuffer_NVN& commands = commands_of(context);
  for (int i = 0; i < kCounterCount; ++i) {
    const uchar block = mBlocks[ulong(i)];
    if (block == kNoBlock || i == NVN_COUNTER_TYPE_TIMESTAMP) {
      continue;
    }
    pfnc_nvnCommandBufferReportCounter(&commands.Commands(), i == kEndTime ? NVN_COUNTER_TYPE_TIMESTAMP : i,
                                       mAddresses[block]);
  }
  mCommandsId = commands.GetCurrentId();
}

bool CGraphicsProfile_NVN::IsComplete(CGraphicsDeviceContext& context) const {
  return commands_of(context).IsCompleted(mCommandsId);
}

void CGraphicsProfile_NVN::RebaseWithNewContext(CGraphicsDeviceContext& context) {
  mCommandsId = commands_of(context).GetCurrentId();
}

uint CGraphicsProfile_NVN::GetPassCount() const { return 1; }

void CGraphicsProfile_NVN::SetMetricMask(TMetricMask mask) {
  static const TMetricMask skSupported((1ul << kM_Count) - 1);
  const TMetricMask supported(mask.GetBits() & skSupported.GetBits());
  if (supported.GetBits() == mMask.GetBits()) {
    return;
  }
  mMask = supported;
  for (int i = 0; i < mBlocks.size(); ++i) {
    mBlocks[ulong(i)] = uchar(kNoBlock);
  }
  uchar count = 0;
  for (int i = 0; i < kM_Count; ++i) {
    const EMetric metric = EMetric(i);
    if (!supported.Has(metric)) {
      continue;
    }
    if (is_zcull(metric)) {
      // One block has them all.
      if (mBlocks[NVN_COUNTER_TYPE_ZCULL_STATS] == kNoBlock) {
        mBlocks[NVN_COUNTER_TYPE_ZCULL_STATS] = count++;
      }
    } else if (metric == kM_GpuTime) {
      mBlocks[NVN_COUNTER_TYPE_TIMESTAMP] = count++;
      mBlocks[kEndTime] = count++;
    } else {
      mBlocks[uint(to_counter(metric))] = count++;
    }
  }
  if (mAddresses.size() < count) {
    AllocMemoryBlocks(count);
  }
}

void CGraphicsProfile_NVN::AllocMemoryBlocks(uint count) {
  FreeMemoryBlocks();
  const uint size = count * uint(sizeof(NVNcounterData));
  const rstl::ncrc_ptr< IGraphicsPoolAlloc > memory = CGraphicsPoolAllocator::Alloc(
      size, NVNUtil::get_buffer_alignment(NVNUtil::EAccess(9)), SGraphicsAllocCtx(kGMC_5, rstl::string_l("CGraphicsProfile_NVN")),
      SGraphicsPoolAttrs(kGMT_0, NVNUtil::get_mem_flags_for_sequential_cpu_access(size)));
  NVNbufferBuilder builder;
  pfnc_nvnBufferBuilderSetDefaults(&builder);
  mBuffer.reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CBuffer());
  mBuffer->Init(*CGraphicsServerDevice::NVN_Device(), builder, memory, size);
  ulong address = mBuffer->GetAddress();
  for (uint i = 0; i < count; ++i) {
    mAddresses.push_back(address);
    address += sizeof(NVNcounterData);
  }
}

TMetricMask CGraphicsProfile_NVN::GetMetricMask() const { return mMask; }

bool CGraphicsProfile_NVN::GetMetricU64(EMetric metric, ulong& out) const {
  if (!mMask.Has(metric)) {
    return false;
  }
  if (metric == kM_GpuTime) {
    const NVNcounterData* const begin = GetCpuAddressForCounter(NVN_COUNTER_TYPE_TIMESTAMP);
    const NVNcounterData* const end = GetCpuAddressForCounter(NVNcounterType(kEndTime));
    const CGraphicsDevice_NVN& device = *CGraphicsServerDevice::NVN_Device();
    const ulong beginTime = device.GetTimestampInNanoseconds(*begin);
    out = (device.GetTimestampInNanoseconds(*end) - beginTime) / 1000;
  } else if (is_zcull(metric)) {
    out = reinterpret_cast< const uint* >(GetCpuAddressForCounter(NVN_COUNTER_TYPE_ZCULL_STATS))[metric - kM_ZCull0];
  } else {
    out = GetCpuAddressForCounter(to_counter(metric))->mCounter;
  }
  return true;
}

const NVNcounterData* CGraphicsProfile_NVN::GetCpuAddressForCounter(NVNcounterType counter) const {
  const ulong offset = mAddresses[mBlocks[uint(counter)]] - mBuffer->GetAddress();
  return reinterpret_cast< const NVNcounterData* >(static_cast< const uchar* >(mBuffer->GetPointer()) + offset);
}

bool CGraphicsProfile_NVN::GetMetricF32(EMetric, float&) const { return false; }

} // namespace NGraphicsPerf
