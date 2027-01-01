#pragma once

#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "Kyoto/Graphics/IGraphicsCmdHandler.hpp"
#include "rstl/deque.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Does what the commands say, on the graphics thread. The names of the fields are guesses.
class CGraphicsServerCmdProc : public IGraphicsCmdHandler {
public:
  enum ETickResult { kTR_Busy, kTR_Idle, kTR_Stop }; // the names are guesses

  CGraphicsServerCmdProc();
  ~CGraphicsServerCmdProc() override;
  bool ExecuteHandler(CGraphicsCommandQueue& commands, CGraphicsLoadQueue& loads, CSynchronizationEvent& event,
                      ERunStatus& status) override;
  // Whether it knows the command.
  virtual bool ProcessCommand(const CGraphicsCommand& command);
  virtual bool ShutdownBeforeDevice();
  // Whether there is more of it.
  virtual bool ProcessDistributedCleanup();

  ETickResult ProcessTick(CGraphicsCommandQueue& commands);
  bool InitializeInternal();
  bool ShutdownInternal();
  // For so many seconds, or until it is empty.
  void ProcessLoadQueue(CGraphicsLoadQueue& loads, rstl::optional_object< float > seconds);
  // Only what gives something back is still done.
  void ClearLoadQueue(CGraphicsLoadQueue& loads);
  void ProcessMaterialArchiveQueue();

private:
  rstl::ncrc_ptr< CGraphicsFrameToken > mFrame;
  rstl::ncrc_ptr< CGraphicsFrameToken > mFlush;
  CGraphicsLoadQueue* mLoads;
  ERunStatus* mStatus;
  rstl::deque< CGraphicsProcessMaterialArchiveCommand::SInfo > mArchives;
  bool mReleasedToBackground;
};
CHECK_SIZEOF(CGraphicsServerCmdProc, 0x60);
