#pragma once

#include "MetroidPrime/CStateManagerIOWin.hpp"

// Passes on what the game asks for as a whole, and ends it. The name of the field is a guess.
class CGameFlowIOWin : public CStateManagerIOWin {
public:
  CGameFlowIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const rstl::strong_ptr< CStateManager >& mgr);
  ~CGameFlowIOWin() override;

  EMessageResult QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type, CArchitectureQueue& queue) override;
  EMessageResult PrepareForShutdown(CArchitectureQueue& queue) override;
  EMessageResult FrameEnd(CArchitectureQueue& queue) override;
  bool ShouldProcessFrame() const override;
  bool ShouldProcessSimulationTick() const override;

  void ProcessGameFlowMessageAndEvents(CArchitectureQueue& queue);
  void CheckForQuit(CArchitectureQueue& queue);

private:
  bool mQuitting; // fading out
};
CHECK_SIZEOF(CGameFlowIOWin, 0x48);
