#include "MetroidPrime/NMPTSetup.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/NRenderer.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CAreaGameLogicDefault.hpp"
#include "MetroidPrime/CGameIOWin.hpp"
#include "MetroidPrime/CHUDIOWin.hpp"
#include "MetroidPrime/CPlayerInstanceStateMPT.hpp"
#include "MetroidPrime/CStateManagerGameLogicDefault.hpp"
#include "MetroidPrime/NMultiGameSetupManager.hpp"
#include "MetroidPrime/NScriptLoaderMPT.hpp"

namespace NMPTSetup {

// The game keeps no names of these.
static rstl::ncrc_ptr< IAreaGameLogic > CreateAreaGameLogic(CGameArea& area) {
  return rstl::make_ncrc_ptr< CAreaGameLogicDefault >(area);
}

static rstl::ncrc_ptr< IStateManagerGameLogic > CreateStateManagerGameLogic() {
  return rstl::make_ncrc_ptr< CStateManagerGameLogicDefault >();
}

static rstl::ncrc_ptr< IInGameGuiManager > CreateInGameGuiManager() { return rstl::ncrc_ptr< IInGameGuiManager >(); }

static rstl::ncrc_ptr< CGameIOWin > CreateGameIOWin(const rstl::strong_ptr< CStateManager >& mgr,
                                                    const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                                    CIOWin::EMessageResult defaultResult,
                                                    const rstl::ncrc_ptr< IInGameGuiManager >&) {
  return rstl::make_ncrc_ptr< CGameIOWin >(rstl::string_l("CGameIOWin"), mgr, gameState, defaultResult);
}

static rstl::ncrc_ptr< CHUDIOWin > CreateHUDIOWin(const rstl::strong_ptr< CStateManager >& mgr,
                                                  const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                                  CIOWin::EMessageResult defaultResult) {
  return rstl::make_ncrc_ptr< CHUDIOWin >(gameState, mgr, defaultResult);
}

static void RegisterFactoriesAndLoaders() { NScriptLoaderMPT::RegisterComponentLoaders(); }

static void UnregisterFactoriesAndLoaders() { NScriptLoaderMPT::UnregisterComponentLoaders(); }

static void CreateGlobals(CGameState&, const CObjectId&) {
  NRenderer::register_default_proxy_builders();
  CParticleSystemParms::spDefaultParticleNodeBuilder = CParticleSystemParms::GetEngineParticleRenderNodeBuilder();
}

static void DestroyGlobals() {}

static void OnAssignNewGameState(CGameState&) {}

static const bool TrySetupPreloads(const CGameState&) { return true; }

static rstl::auto_ptr< IExtendedGameState > StreamNewExtGameState(CInputStream&, const uint) {
  return rstl::auto_ptr< IExtendedGameState >();
}

static void ResetExtGameStateFromStream(rstl::auto_ptr< IExtendedGameState >&, CInputStream&, const uint) {}

static rstl::auto_ptr< IExtendedGameState > CreateNewExtGameState() {
  return rstl::auto_ptr< IExtendedGameState >();
}

static rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState > CreateNewPlayerInstanceState() {
  return rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState >(NEW CPlayerInstanceStateMPT());
}

static void SoftReset() {}

static const CGameLoaderIOWin::TLoaderOptions GetLoaderOptions() {
  return CGameLoaderIOWin::TLoaderOptions(1 << CGameLoaderIOWin::kLO_KernelOfGame);
}

void Initialize() {
  NMultiGameSetupManager::RegisterGameSetupFunctions(
      CFourCC('M', 'P', 'R', 'T'), &CreateAreaGameLogic, &CreateStateManagerGameLogic, &CreateInGameGuiManager,
      &CreateGameIOWin, &CreateHUDIOWin, NMultiGameSetupManager::FVoid(&RegisterFactoriesAndLoaders),
      NMultiGameSetupManager::FVoid(&UnregisterFactoriesAndLoaders),
      NMultiGameSetupManager::FCreateGlobals(&CreateGlobals), NMultiGameSetupManager::FVoid(&DestroyGlobals),
      NMultiGameSetupManager::FAssignNewGameState(&OnAssignNewGameState),
      NMultiGameSetupManager::FTrySetupPreloads(&TrySetupPreloads),
      NMultiGameSetupManager::FStreamNewExtGameState(&StreamNewExtGameState),
      NMultiGameSetupManager::FResetExtGameState(&ResetExtGameStateFromStream),
      NMultiGameSetupManager::FCreateNewExtGameState(&CreateNewExtGameState),
      NMultiGameSetupManager::FCreateNewPlayerInstanceState(&CreateNewPlayerInstanceState),
      NMultiGameSetupManager::FVoid(&SoftReset), NMultiGameSetupManager::FGetLoaderOptions(&GetLoaderOptions));
}

void Shutdown() {}

} // namespace NMPTSetup
