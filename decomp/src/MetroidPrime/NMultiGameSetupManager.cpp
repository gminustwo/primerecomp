#include "MetroidPrime/NMultiGameSetupManager.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameIOWin.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CHUDIOWin.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IInGameGuiManager.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserve_by_doubling.hpp"

namespace NMultiGameSetupManager {

namespace {

// What a game registers. The names are guesses.
struct SGameSetup {
  CFourCC mGame;
  FCreateAreaGameLogic mCreateAreaGameLogic;
  FCreateStateManagerGameLogic mCreateStateManagerGameLogic;
  FCreateInGameGuiManager mCreateInGameGuiManager;
  FCreateGameIOWin mCreateGameIOWin;
  FCreateHUDIOWin mCreateHUDIOWin;
  FVoid mRegisterFactories;
  FVoid mUnregisterFactories;
  FCreateGlobals mCreateGlobals;
  FVoid mDestroyGlobals;
  FAssignNewGameState mAssignNewGameState;
  FTrySetupPreloads mTrySetupPreloads;
  FStreamNewExtGameState mStreamNewExtGameState;
  FResetExtGameState mResetExtGameState;
  FCreateNewExtGameState mCreateNewExtGameState;
  FCreateNewPlayerInstanceState mCreateNewPlayerInstanceState;
  FVoid mSoftReset;
  FGetLoaderOptions mGetLoaderOptions;
};
CHECK_SIZEOF(SGameSetup, 0x1b0);

typedef rstl::growable_reserved_vector< SGameSetup, 8 > TGameSetups;

} // namespace

static const uint kInvalidGame = 0x4c564e49; // "INVL"

static bool sPreloadsSetUp = false;
static TGameSetups sGameSetups;
static CFourCC sRegisteredGame(kInvalidGame);
static CFourCC sLoadedGame(kInvalidGame);

static inline const SGameSetup* FindGameSetup(const CFourCC& game) {
  for (TGameSetups::const_iterator it = sGameSetups.begin(); it != sGameSetups.end(); ++it) {
    if (it->mGame == game) {
      return it.get_pointer();
    }
  }
  return nullptr;
}

void RegisterGameSetupFunctions(CFourCC game, FCreateAreaGameLogic createAreaGameLogic,
                                FCreateStateManagerGameLogic createStateManagerGameLogic,
                                FCreateInGameGuiManager createInGameGuiManager, FCreateGameIOWin createGameIOWin,
                                FCreateHUDIOWin createHUDIOWin, const FVoid& registerFactories,
                                const FVoid& unregisterFactories, const FCreateGlobals& createGlobals,
                                const FVoid& destroyGlobals, const FAssignNewGameState& assignNewGameState,
                                const FTrySetupPreloads& trySetupPreloads,
                                const FStreamNewExtGameState& streamNewExtGameState,
                                const FResetExtGameState& resetExtGameState,
                                const FCreateNewExtGameState& createNewExtGameState,
                                const FCreateNewPlayerInstanceState& createNewPlayerInstanceState,
                                const FVoid& softReset, const FGetLoaderOptions& getLoaderOptions) {
  rstl::reserve_by_doubling_for_push_back(sGameSetups);
  const SGameSetup setup = {game,
                            createAreaGameLogic,
                            createStateManagerGameLogic,
                            createInGameGuiManager,
                            createGameIOWin,
                            createHUDIOWin,
                            registerFactories,
                            unregisterFactories,
                            createGlobals,
                            destroyGlobals,
                            assignNewGameState,
                            trySetupPreloads,
                            streamNewExtGameState,
                            resetExtGameState,
                            createNewExtGameState,
                            createNewPlayerInstanceState,
                            softReset,
                            getLoaderOptions};
  sGameSetups.push_back(setup);
}

rstl::ncrc_ptr< IAreaGameLogic > CreateAreaGameLogic(CFourCC game, CGameArea& area) {
  const SGameSetup* const setup = FindGameSetup(game);
  if (setup != nullptr && setup->mCreateAreaGameLogic != nullptr) {
    return setup->mCreateAreaGameLogic(area);
  }
  return rstl::ncrc_ptr< IAreaGameLogic >();
}

rstl::ncrc_ptr< IStateManagerGameLogic > CreateStateManagerGameLogic(CFourCC game) {
  const SGameSetup* const setup = FindGameSetup(game);
  if (setup != nullptr && setup->mCreateStateManagerGameLogic != nullptr) {
    return setup->mCreateStateManagerGameLogic();
  }
  return rstl::ncrc_ptr< IStateManagerGameLogic >();
}

rstl::ncrc_ptr< IInGameGuiManager > CreateInGameGuiManager(CFourCC game) {
  const SGameSetup* const setup = FindGameSetup(game);
  if (setup != nullptr && setup->mCreateInGameGuiManager != nullptr) {
    return setup->mCreateInGameGuiManager();
  }
  return rstl::ncrc_ptr< IInGameGuiManager >();
}

rstl::ncrc_ptr< CGameIOWin > CreateGameIOWin(CFourCC game, const rstl::strong_ptr< CStateManager >& mgr,
                                             const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                             CIOWin::EMessageResult defaultResult,
                                             const rstl::ncrc_ptr< IInGameGuiManager >& guiManager) {
  const SGameSetup* const setup = FindGameSetup(game);
  if (setup != nullptr && setup->mCreateGameIOWin != nullptr) {
    return setup->mCreateGameIOWin(mgr, gameState, defaultResult, guiManager);
  }
  return rstl::ncrc_ptr< CGameIOWin >();
}

rstl::ncrc_ptr< CHUDIOWin > CreateHUDIOWin(CFourCC game, const rstl::strong_ptr< CStateManager >& mgr,
                                           const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                           CIOWin::EMessageResult defaultResult) {
  const SGameSetup* const setup = FindGameSetup(game);
  if (setup != nullptr && setup->mCreateHUDIOWin != nullptr) {
    return setup->mCreateHUDIOWin(mgr, gameState, defaultResult);
  }
  return rstl::ncrc_ptr< CHUDIOWin >();
}

void RegisterFactoriesAndLoaders(CFourCC game) {
  if (sRegisteredGame != kInvalidGame) {
    return;
  }
  if (const SGameSetup* const setup = FindGameSetup(game)) {
    setup->mRegisterFactories();
    sRegisteredGame = game;
  }
}

void UnregisterFactoriesAndLoaders() {
  if (sRegisteredGame == kInvalidGame) {
    return;
  }
  if (const SGameSetup* const setup = FindGameSetup(sRegisteredGame)) {
    setup->mUnregisterFactories();
    sRegisteredGame = kInvalidGame;
  }
}

void CreateGlobals(CGameState& state) {
  const CFourCC game = state.GetGameType();
  if (game == sLoadedGame) {
    return;
  }
  if (const SGameSetup* const setup = FindGameSetup(game)) {
    setup->mCreateGlobals(state, state.GetCurrentAreaAssetId());
    sLoadedGame = game;
  }
}

void DestroyGlobals() {
  if (sLoadedGame == kInvalidGame) {
    return;
  }
  if (const SGameSetup* const setup = FindGameSetup(sLoadedGame)) {
    setup->mDestroyGlobals();
    sLoadedGame = kInvalidGame;
    sPreloadsSetUp = false;
  }
}

void OnAssignNewGameState(CGameState& state) {
  if (const SGameSetup* const setup = FindGameSetup(state.GetGameType())) {
    setup->mAssignNewGameState(state);
  }
}

bool TrySetupPreloads(const CGameState& state) {
  if (sPreloadsSetUp) {
    return true;
  }
  if (const SGameSetup* const setup = FindGameSetup(state.GetGameType())) {
    sPreloadsSetUp = setup->mTrySetupPreloads(state);
    return sPreloadsSetUp;
  }
  return true;
}

void HandleSoftReset() {
  if (sLoadedGame == kInvalidGame) {
    return;
  }
  if (const SGameSetup* const setup = FindGameSetup(sLoadedGame)) {
    setup->mSoftReset();
  }
}

CFourCC GetLoadedGameId() { return sLoadedGame; }

CGameLoaderIOWin::TLoaderOptions GetLoaderOptions() {
  if (sLoadedGame != kInvalidGame) {
    if (const SGameSetup* const setup = FindGameSetup(sLoadedGame)) {
      return setup->mGetLoaderOptions();
    }
  }
  return CGameLoaderIOWin::TLoaderOptions();
}

rstl::auto_ptr< IExtendedGameState > StreamNewExtGameState(CFourCC game, CInputStream& in, uint version) {
  if (game != kInvalidGame) {
    if (const SGameSetup* const setup = FindGameSetup(game)) {
      return setup->mStreamNewExtGameState(in, version);
    }
  }
  return rstl::auto_ptr< IExtendedGameState >();
}

void ResetExtGameStateFromStream(CFourCC game, rstl::auto_ptr< IExtendedGameState >& state, CInputStream& in,
                                 uint version) {
  if (game != kInvalidGame) {
    if (const SGameSetup* const setup = FindGameSetup(game)) {
      setup->mResetExtGameState(state, in, version);
    }
  }
}

rstl::auto_ptr< IExtendedGameState > CreateNewExtGameState(CFourCC game) {
  if (game != kInvalidGame) {
    if (const SGameSetup* const setup = FindGameSetup(game)) {
      return setup->mCreateNewExtGameState();
    }
  }
  return rstl::auto_ptr< IExtendedGameState >();
}

rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState > CreateNewPlayerInstanceState(CFourCC game) {
  if (game != kInvalidGame) {
    if (const SGameSetup* const setup = FindGameSetup(game)) {
      return setup->mCreateNewPlayerInstanceState();
    }
  }
  return rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState >();
}

} // namespace NMultiGameSetupManager
