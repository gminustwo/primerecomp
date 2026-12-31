#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/CStateManagerUnloader.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAudioSoundEffect;
class CGameIOWin;
class CGameStateManager;
class CLoadGame;
class CPauseMenuIOWin;
class CUniverseInfo;
class IInGameGuiManager;

// Loads a game: its state managers, and then their windows. The names of the fields and of the states are guesses.
class CGameLoaderIOWin : public CIOWin {
public:
  // The names of the values are guesses.
  enum ELoaderOptions {
    kLO_KernelOfGame = 1, // the game has a kernel area of its own
    kLO_Unknown2 = 2,     // with the area of the display
    kLO_PauseMenu = 3,
    kLO_NewGame = 4,
    kLO_Last = 6
  };
  typedef rstl::enum_bit_field< ELoaderOptions, uchar, kLO_Last > TLoaderOptions;

  CGameLoaderIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, TLoaderOptions options,
                   const CGameState::SInitialState& initialState);
  ~CGameLoaderIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;

  void TimerTick(float dt, CArchitectureQueue& queue);
  EMessageResult FrameEnd(CArchitectureQueue& queue, CIOWinUtils& utils);

private:
  enum EState {
    kS_PlayMusic,
    kS_ReleaseMemory,
    kS_Begin,
    kS_ReadSave,
    kS_SelectGameType,
    kS_WaitForPreloads,
    kS_LoadUniverse,
    kS_CreateGlobals,
    kS_SetupPreloads,
    kS_ResetInstanceState,
    kS_CreateStateManagers,
    kS_WaitForPaks,
    kS_InitializeStateManagers,
    kS_CreateWindows,
    kS_WaitForGuiManager,
    kS_WaitForStateManagers,
    kS_WaitForObjects,
    kS_Done,
  };

  // At the place of their NStateManager::EStateManagerType, but for the frontend's: that has no game.
  TStateManagers mStateManagers;
  rstl::ncrc_ptr< CGameStateManager > mGameState;
  rstl::ncrc_ptr< IInGameGuiManager > mGuiManager;
  TLoaderOptions mOptions;
  EState mState;
  rstl::single_ptr< CLoadGame > mLoadGame;
  CGameState::SInitialState mInitialState;
  rstl::ncrc_ptr< CGameIOWin > mGameIOWin;
  rstl::ncrc_ptr< CPauseMenuIOWin > mPauseMenuIOWin;
  rstl::optional_object< TCachedToken< CAudioSoundEffect > > mMusic;
  CAudioHandle mMusicHandle;
  rstl::optional_object< TToken< CUniverseInfo > > mUniverseInfo;
  rstl::optional_object< CArchitectureMessage > mQuitMessage; // sent again when it is loaded
};
CHECK_SIZEOF(CGameLoaderIOWin, 0x148);
