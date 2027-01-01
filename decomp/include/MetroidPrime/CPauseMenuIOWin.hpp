#pragma once

#include "MetroidPrime/CInterfaceIOWin.hpp"

// The pause menu's window: the game below it stands still while the menu is open. The name of the field is a guess.
class CPauseMenuIOWin : public CInterfaceIOWin {
public:
  CPauseMenuIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const rstl::strong_ptr< CStateManager >& mgr);
  ~CPauseMenuIOWin() override;

  bool RequiresDraw(const CGameDrawState& state) const override;
  bool DoesDrawCoverScreen(const CGameDrawState& state) const override;
  EMessageResult TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) override;
  EMessageResult GameFlowMessage(NGameFlow::EGameFlowMessages message, CArchitectureQueue& queue) override;
  EMessageResult GameFlowEvent(NGameFlow::EGameFlowEvents event, CArchitectureQueue& queue) override;

private:
  bool mLoading; // the menu's world runs along with the game until it is there
};
CHECK_SIZEOF(CPauseMenuIOWin, 0x58);
