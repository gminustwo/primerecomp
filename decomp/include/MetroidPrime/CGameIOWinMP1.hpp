#pragma once

#include "MetroidPrime/CGameIOWin.hpp"
#include "MetroidPrime/IInGameGuiManager.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CInGameGuiManagerMP1;

// The window of Prime 1's world: the GameCube game's CMFGame. The values' names are that one's or guesses.
class CGameIOWinMP1 final : public CGameIOWin {
public:
  enum EGameplayFlowState { kGFS_InGame, kGFS_Paused, kGFS_SamusDied, kGFS_CinematicSkip };

  CGameIOWinMP1(const rstl::strong_ptr< CStateManager >& mgr, const rstl::ncrc_ptr< CGameStateManager >& gameState,
                EMessageResult defaultResult, const rstl::ncrc_ptr< IInGameGuiManager >& guiManager);
  ~CGameIOWinMP1() override;

  bool RequiresDraw(const CGameDrawState& state) const override;
  EMessageResult FrameBegin(CArchitectureQueue& queue) override;
  EMessageResult UserInput(const CArchMsgParmUserInput& input, CArchitectureQueue& queue) override;
  EMessageResult TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) override;
  EMessageResult UpdateRenderState(float dt, CArchitectureQueue& queue) override;
  EMessageResult FrameEnd(CArchitectureQueue& queue) override;

private:
  void EnterMapScreen();
  void EnterInventoryScreen();
  void EnterLogBookScreen();
  void EnterSaveGameScreen();
  void EnterMessageScreen();
  void PlayerDied();
  void UnpauseGame();
  bool IsHudUpdate() const;
  inline CInGameGuiManagerMP1& GuiManager() const;

  rstl::ncrc_ptr< IInGameGuiManager > mGuiManager;
  EGameplayFlowState mFlowState;
  float mCineSkipTime;
  float mCineTime; // of the cutscene so far, up to 2
  TUniqueId mSkippedCineCam;
  bool mInitialized;
  bool mPlayerAlive;
};
CHECK_SIZEOF(CGameIOWinMP1, 0x70);
