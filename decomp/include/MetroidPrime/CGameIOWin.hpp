#pragma once

#include "MetroidPrime/CStateManagerIOWin.hpp"

class CSceneProxy;

// The window of a game's world.
class CGameIOWin : public CStateManagerIOWin {
public:
  CGameIOWin(const rstl::string& name, const rstl::strong_ptr< CStateManager >& mgr,
             const rstl::ncrc_ptr< CGameStateManager >& gameState, EMessageResult defaultResult);
  ~CGameIOWin() override;

  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;
  EMessageResult TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) override;
  EMessageResult PausedTimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) override;
  EMessageResult QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type, CArchitectureQueue& queue) override;
  bool ShouldClearScreen() const override;
  void HandleDebugRendering(const rstl::ncrc_ptr< CSceneProxy >& scene) const;
};
CHECK_SIZEOF(CGameIOWin, 0x48);
