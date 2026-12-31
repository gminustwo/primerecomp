#pragma once

#include "Kyoto/Graphics/IGraphicsCmdHandler.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The graphics thread itself. The names of the fields are guesses.
class CGraphicsThreadMain {
public:
  CGraphicsThreadMain(rstl::single_ptr< IGraphicsCmdHandler >&& handler,
                      const rstl::ncrc_ptr< CSynchronizationEvent >& event,
                      const rstl::ncrc_ptr< CGraphicsCommandQueue >& commands,
                      const rstl::ncrc_ptr< CGraphicsLoadQueue >& loads);
  ~CGraphicsThreadMain();

  static int Main(void* arg);
  void Execute();
  bool IsRunning() const;

private:
  rstl::single_ptr< IGraphicsCmdHandler > mHandler;
  rstl::ncrc_ptr< CSynchronizationEvent > mEvent;
  rstl::ncrc_ptr< CGraphicsCommandQueue > mCommands;
  rstl::ncrc_ptr< CGraphicsLoadQueue > mLoads;
  rstl::ncrc_ptr< IGraphicsCmdHandler::ERunStatus > mStatus;
};
CHECK_SIZEOF(CGraphicsThreadMain, 0x48);
