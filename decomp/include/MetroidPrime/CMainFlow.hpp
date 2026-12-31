#pragma once

#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGameStateManager;
class COsContext;

// Chooses what is loaded next: the title screen, or a game. The names of the fields are guesses.
class CMainFlow : public CIOWin {
public:
  CMainFlow(const rstl::ncrc_ptr< CGameStateManager >& gameState, COsContext& context);
  ~CMainFlow() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;
  void Update(float dt, CArchitectureQueue& queue);
  void BeginGame(CArchitectureQueue& queue);
  CGameState::SInitialState SetupFrontEndMode();

private:
  rstl::ncrc_ptr< CGameStateManager > mGameState;
  COsContext& mContext;
  rstl::optional_object< CArchMsgParmQuitGameplay > mQuitGameplay; // why the last game ended
};
CHECK_SIZEOF(CMainFlow, 0x68);
