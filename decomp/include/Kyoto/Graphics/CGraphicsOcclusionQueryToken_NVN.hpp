#pragma once

#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken.hpp"
#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsOcclusionQueryToken_NVN : public CGraphicsOcclusionQueryToken {
public:
  CGraphicsOcclusionQueryToken_NVN();
  ~CGraphicsOcclusionQueryToken_NVN() override;
  void Begin(CGraphicsDeviceContext& context) override;
  void End(CGraphicsDeviceContext& context) override;
  bool IsComplete(CGraphicsDeviceContext& context) override;
  ulong GetPixelCount() override;

private:
  void FreeMemoryBlock();
  bool IsCompleteInternal() const;

  rstl::single_ptr< NVNManaged::CBuffer > mResult; // the count, then the time
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > mCommands;
  TCommandBufferId mCommandsId; // 0 until End
};
CHECK_SIZEOF(CGraphicsOcclusionQueryToken_NVN, 0x28);
