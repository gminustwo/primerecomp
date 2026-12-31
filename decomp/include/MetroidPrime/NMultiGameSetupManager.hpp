#pragma once

#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/CGameLoaderIOWin.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

class CGameArea;
class CGameIOWin;
class CGameState;
class CGameStateManager;
class CHUDIOWin;
class CInputStream;
class CObjectId;
class CStateManager;
class IAreaGameLogic;
class IExtendedGameState;
class IInGameGuiManager;
class IStateManagerGameLogic;

namespace NGameInstanceState {
class IPlayerInstanceState;
}

// Hands to the code of the game that is running. The names of the types are guesses.
namespace NMultiGameSetupManager {

typedef rstl::ncrc_ptr< IAreaGameLogic > (*FCreateAreaGameLogic)(CGameArea& area);
typedef rstl::ncrc_ptr< IStateManagerGameLogic > (*FCreateStateManagerGameLogic)();
typedef rstl::ncrc_ptr< IInGameGuiManager > (*FCreateInGameGuiManager)();
typedef rstl::ncrc_ptr< CGameIOWin > (*FCreateGameIOWin)(const rstl::strong_ptr< CStateManager >& mgr,
                                                         const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                                         CIOWin::EMessageResult defaultResult,
                                                         const rstl::ncrc_ptr< IInGameGuiManager >& guiManager);
typedef rstl::ncrc_ptr< CHUDIOWin > (*FCreateHUDIOWin)(const rstl::strong_ptr< CStateManager >& mgr,
                                                       const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                                       CIOWin::EMessageResult defaultResult);
typedef TFunctorR< void > FVoid;
typedef TFunctorR< void, CGameState&, const CObjectId& > FCreateGlobals;
typedef TFunctorR< void, CGameState& > FAssignNewGameState;
typedef TFunctorR< const bool, const CGameState& > FTrySetupPreloads;
typedef TFunctorR< rstl::auto_ptr< IExtendedGameState >, CInputStream&, const uint > FStreamNewExtGameState;
typedef TFunctorR< void, rstl::auto_ptr< IExtendedGameState >&, CInputStream&, const uint > FResetExtGameState;
typedef TFunctorR< rstl::auto_ptr< IExtendedGameState > > FCreateNewExtGameState;
typedef TFunctorR< rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState > > FCreateNewPlayerInstanceState;
typedef TFunctorR< const CGameLoaderIOWin::TLoaderOptions > FGetLoaderOptions;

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
                                const FVoid& softReset, const FGetLoaderOptions& getLoaderOptions);

rstl::ncrc_ptr< IAreaGameLogic > CreateAreaGameLogic(CFourCC game, CGameArea& area);
rstl::ncrc_ptr< IStateManagerGameLogic > CreateStateManagerGameLogic(CFourCC game);
rstl::ncrc_ptr< IInGameGuiManager > CreateInGameGuiManager(CFourCC game);
rstl::ncrc_ptr< CGameIOWin > CreateGameIOWin(CFourCC game, const rstl::strong_ptr< CStateManager >& mgr,
                                             const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                             CIOWin::EMessageResult defaultResult,
                                             const rstl::ncrc_ptr< IInGameGuiManager >& guiManager);
rstl::ncrc_ptr< CHUDIOWin > CreateHUDIOWin(CFourCC game, const rstl::strong_ptr< CStateManager >& mgr,
                                           const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                           CIOWin::EMessageResult defaultResult);
void RegisterFactoriesAndLoaders(CFourCC game);
void UnregisterFactoriesAndLoaders();
void CreateGlobals(CGameState& state);
void DestroyGlobals();
void OnAssignNewGameState(CGameState& state);
bool TrySetupPreloads(const CGameState& state);
void HandleSoftReset();
CFourCC GetLoadedGameId(); // "INVL" when there is none
CGameLoaderIOWin::TLoaderOptions GetLoaderOptions();
rstl::auto_ptr< IExtendedGameState > StreamNewExtGameState(CFourCC game, CInputStream& in, uint version);
void ResetExtGameStateFromStream(CFourCC game, rstl::auto_ptr< IExtendedGameState >& state, CInputStream& in,
                                 uint version);
rstl::auto_ptr< IExtendedGameState > CreateNewExtGameState(CFourCC game);
rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState > CreateNewPlayerInstanceState(CFourCC game);

} // namespace NMultiGameSetupManager
