#pragma once

#include "MetroidPrime/CInterfaceIOWin.hpp"

// The window of the menus before the game. The names of the field and of the enum are guesses.
class CFrontEndIOWin : public CInterfaceIOWin {
public:
  enum EState {
    kS_InGame,
    kS_Open,
    kS_Tutorial, // draws the world too
    kS_Paused,
    kS_Closed
  };

  CFrontEndIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const rstl::strong_ptr< CStateManager >& mgr);
  ~CFrontEndIOWin() override;

  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;
  EMessageResult FrameBegin(CArchitectureQueue& queue) override;
  EMessageResult TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) override;
  EMessageResult GameFlowEvent(NGameFlow::EGameFlowEvents event, CArchitectureQueue& queue) override;

private:
  EState mState;
};
CHECK_SIZEOF(CFrontEndIOWin, 0x58);
