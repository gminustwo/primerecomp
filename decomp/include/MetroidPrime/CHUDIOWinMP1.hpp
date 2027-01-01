#pragma once

#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CHUDIOWin.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRenderJobProxy;

// The window of MP1's display. The names of the fields are guesses.
class CHUDIOWinMP1 : public CHUDIOWin {
public:
  // How the game ended. The names are guesses, but for the GameCube game's three.
  enum EGameResult {
    kGR_None = -1,
    kGR_WinBad = 1,
    kGR_WinGood = 2,
    kGR_WinBest = 3,
    kGR_PlayerDied = 4,
    kGR_DemoCompleted = 5,
    kGR_Quit = 6,
    kGR_LoseGame = 7
  };

  CHUDIOWinMP1(const rstl::ncrc_ptr< CGameStateManager >& gameState, const rstl::strong_ptr< CStateManager >& mgr,
               EMessageResult defaultResult);
  ~CHUDIOWinMP1() override;

  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;
  EMessageResult TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) override;

  void SetupCopyUISceneLightingMsg(const rstl::single_ptr< CRenderJobProxy >& job) const;
  bool ShouldDraw() const;

  // The game inlines these; the names are guesses.
  inline void SetGameResult(EGameResult result) { mGameResult = result; }
  inline void SetCompletion(int itemPercentage, double playTime, bool newHardModeItems, bool newItems) {
    mItemPercentage = itemPercentage;
    mPlayTime = playTime;
    mNewHardModeItems = newHardModeItems;
    mNewItems = newItems;
  }
  inline EGameResult GetGameResult() const { return mGameResult; }
  inline int GetItemPercentage() const { return mItemPercentage; }
  inline double GetPlayTime() const { return mPlayTime; }
  inline bool HasNewHardModeItems() const { return mNewHardModeItems; }
  inline bool HasNewItems() const { return mNewItems; }
  inline void SetPauseScreen(int screen) { mPauseScreen = screen; }

private:
  EGameResult mGameResult;
  int mItemPercentage;
  double mPlayTime; // in seconds
  bool mNewHardModeItems; // there is something new in the gallery, for the hard mode and for the game
  bool mNewItems;
  rstl::vector< CToken > mTextures; // of the display, kept while it's there
  int mPauseScreen; // the wanted one, CStateManagerGameLogicMP1's
  mutable bool mDrawn;

  friend struct SHUDIOWinMP1Layout;
};
CHECK_SIZEOF(CHUDIOWinMP1, 0xb8);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SHUDIOWinMP1Layout {
  CHECK_OFFSETOF(CHUDIOWinMP1, mGameResult, 0x84);
  CHECK_OFFSETOF(CHUDIOWinMP1, mPlayTime, 0x90);
  CHECK_OFFSETOF(CHUDIOWinMP1, mNewItems, 0x99);
  CHECK_OFFSETOF(CHUDIOWinMP1, mPauseScreen, 0xb0);
};
#pragma clang diagnostic pop
