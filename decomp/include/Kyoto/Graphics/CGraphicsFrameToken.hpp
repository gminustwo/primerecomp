#pragma once

#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "types.h"

// Tells the game's thread that the graphics thread is done with something. The names of the values and fields are guesses.
class CGraphicsFrameToken {
public:
  enum EStatus { kS_Running, kS_Finished };

  CGraphicsFrameToken();
  ~CGraphicsFrameToken();

  void SetRunning();
  void SetFinished();
  void WaitUntilFinished();

private:
  int mStatus;
  CSynchronizationEvent mEvent;
};
CHECK_SIZEOF(CGraphicsFrameToken, 0x10);
