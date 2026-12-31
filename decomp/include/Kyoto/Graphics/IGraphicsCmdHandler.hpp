#pragma once

#include "types.h"

class CGraphicsCommandQueue;
class CGraphicsLoadQueue;
class CSynchronizationEvent;

// What the graphics thread does.
class IGraphicsCmdHandler {
public:
  enum ERunStatus : int { kRS_NotStarted = -1, kRS_Running, kRS_Shutdown, kRS_Failed }; // the names are guesses

  virtual ~IGraphicsCmdHandler() {}
  // Until it is told to stop.
  virtual bool ExecuteHandler(CGraphicsCommandQueue& commands, CGraphicsLoadQueue& loads, CSynchronizationEvent& event,
                              ERunStatus& status) = 0;
};
