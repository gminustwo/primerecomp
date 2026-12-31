#include "Kyoto/Graphics/CGraphicsEventToken_NVN.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"

CGraphicsEventToken_NVN::CGraphicsEventToken_NVN() : mCommandsId() {}

CGraphicsEventToken_NVN::~CGraphicsEventToken_NVN() {}

void CGraphicsEventToken_NVN::Submit(CGraphicsDeviceContext& context) {
  const rstl::ncrc_ptr< CGraphicsQueueCommandBuffer_NVN >& commands =
      static_cast< CGraphicsDeviceContext_NVN& >(context).CommandBuffer();
  mCommands = commands;
  mCommandsId = commands->GetCurrentId();
}

bool CGraphicsEventToken_NVN::IsComplete(CGraphicsDeviceContext&) {
  return mCommands->IsCompleted(mCommandsId);
}
