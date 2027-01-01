#pragma once

#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsStreamOutStatsQueryToken.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsStreamOutStatsQueryToken_NVN final : public CGraphicsStreamOutStatsQueryToken {
public:
  CGraphicsStreamOutStatsQueryToken_NVN();
  ~CGraphicsStreamOutStatsQueryToken_NVN() override;
  void Begin(CGraphicsDeviceContext& context) override;
  void End(CGraphicsDeviceContext& context) override;
  bool IsComplete(CGraphicsDeviceContext& context) override;
  const SStreamOutStats& GetResults() const override;

private:
  void FreeMemoryBlocks();
  bool IsCompleteInternal() const;

  rstl::single_ptr< NVNManaged::CBuffer > mWritten; // the primitives' count, then the time
  rstl::single_ptr< NVNManaged::CBuffer > mNeeded;
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > mCommands;
  TCommandBufferId mCommandsId; // 0 until End
  SStreamOutStats mStats;
};
CHECK_SIZEOF(CGraphicsStreamOutStatsQueryToken_NVN, 0x38);
