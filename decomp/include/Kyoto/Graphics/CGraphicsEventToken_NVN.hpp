#pragma once

#include "Kyoto/Graphics/CGraphicsEventToken.hpp"
#include "Kyoto/Graphics/CGraphicsQueueCommandBuffer_NVN.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsEventToken_NVN final : public CGraphicsEventToken {
public:
  CGraphicsEventToken_NVN();
  ~CGraphicsEventToken_NVN() override;
  void Submit(CGraphicsDeviceContext& context) override;
  bool IsComplete(CGraphicsDeviceContext& context) override;

private:
  rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN > mCommands;
  TCommandBufferId mCommandsId; // 0 before the first Submit
};
CHECK_SIZEOF(CGraphicsEventToken_NVN, 0x20);
