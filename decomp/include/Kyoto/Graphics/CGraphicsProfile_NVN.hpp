#pragma once

#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/NGraphicsPerf.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "nvn/nvn.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NGraphicsPerf {

// With the counters of the console's graphics library. The names of the fields are guesses.
class CGraphicsProfile_NVN final : public CGraphicsProfile {
public:
  CGraphicsProfile_NVN();
  ~CGraphicsProfile_NVN() override;
  void Begin(CGraphicsDeviceContext& context) override;
  void End(CGraphicsDeviceContext& context) override;
  bool IsComplete(CGraphicsDeviceContext& context) const override;
  void RebaseWithNewContext(CGraphicsDeviceContext& context) override;
  uint GetPassCount() const override;
  void SetMetricMask(TMetricMask mask) override;
  TMetricMask GetMetricMask() const override;
  bool GetMetricU64(EMetric metric, ulong& out) const override;
  bool GetMetricF32(EMetric metric, float& out) const override;

private:
  enum { kEndTime = 16, kCounterCount, kNoBlock = 0xff }; // the time of the end comes after the library's counters

  void FreeMemoryBlocks();
  void AllocMemoryBlocks(uint count);
  ulong GetGpuAddressForCounter(NVNcounterType counter) const;
  const NVNcounterData* GetCpuAddressForCounter(NVNcounterType counter) const;

  TMetricMask mMask;
  rstl::reserved_vector< uchar, kCounterCount > mBlocks; // the block of each counter
  rstl::single_ptr< NVNManaged::CBuffer > mBuffer;
  rstl::reserved_vector< ulong, kCounterCount > mAddresses; // the graphics card's, of each block
  TCommandBufferId mCommandsId; // 0 until End
};
CHECK_SIZEOF(CGraphicsProfile_NVN, 0xc8);

} // namespace NGraphicsPerf
