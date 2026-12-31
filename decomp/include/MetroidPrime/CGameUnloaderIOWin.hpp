#pragma once

#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/CStateManagerUnloader.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// Ends a game's state managers and says when that is done. The names of the fields and of the values are guesses.
class CGameUnloaderIOWin : public CIOWin {
public:
  CGameUnloaderIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const TStateManagers& mgrs);
  ~CGameUnloaderIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;

private:
  enum EPhase { kP_Start, kP_Unload, kP_Done };

  EPhase mPhase;
  rstl::ncrc_ptr< CGameStateManager > mGameState;
  CStateManagerUnloader mUnloader;
};
CHECK_SIZEOF(CGameUnloaderIOWin, 0xb0);
