#pragma once

#include "rstl/array.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

class CStateManager;

typedef rstl::array< rstl::strong_ptr< CStateManager >, 7 > TStateManagers; // the name is a guess

// Ends state managers, a little each frame. The names of the fields and of the values are guesses.
class CStateManagerUnloader {
public:
  enum EPhase { kP_Initialize, kP_AutoSave, kP_Shutdown, kP_Unload, kP_Done };

  CStateManagerUnloader(const TStateManagers& mgrs);
  ~CStateManagerUnloader();

  void TickShutdown(float dt);
  inline bool IsDone() const { return mPhase == kP_Done; }

private:
  TStateManagers mStateManagers;
  EPhase mPhase;
};
CHECK_SIZEOF(CStateManagerUnloader, 0x78);
