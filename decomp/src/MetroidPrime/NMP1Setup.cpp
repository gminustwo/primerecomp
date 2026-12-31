#include "MetroidPrime/NMP1Setup.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/Graphics/CModConSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CExtGameStateMP1.hpp"
#include "MetroidPrime/CGameIOWinMP1.hpp"
#include "MetroidPrime/CHUDIOWinMP1.hpp"
#include "MetroidPrime/CInGameGuiManagerMP1.hpp"
#include "MetroidPrime/CInGameTweakManagerMP1.hpp"
#include "MetroidPrime/CLavaSurfaceSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CModConSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CPlayerInstanceStateMPT.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/CWorldModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/Cameras/NCameraBuilderMP1.hpp"
#include "MetroidPrime/Enemies/CAiFuncMapMP1.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/NMultiGameSetupManager.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NScriptLoaderMP1.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweaksMP1.hpp"

extern const SFactoryDefinition FFiniteStateMachineFactoryMP1Def;
extern const SFactoryDefinition FLegacyScanVisorFactoryMP1Def;
extern const SFactoryDefinition FPathFindAreaFactoryMP1Def;
extern const SFactoryDefinition FRedundantHintSetFactoryMP1Def;
extern const SFactoryDefinition FMapUniverseFactoryDef;

rstl::single_ptr< NMP1Setup::CGameGlobalObjectsMP1 > gpGlobalsMP1;
CInGameTweakManagerMP1* gpTweakManager = nullptr;
CGameStateMP1* gpGameState = nullptr;
CUniverseInfoMP1* gpUniverseInfo = nullptr;

namespace NMP1Setup {

// The game keeps no names of these.
static ISceneGameData* BuildSceneGameData(CScene&) { return NEW CSceneGameDataMP1(); }

static rstl::ncrc_ptr< IAreaGameLogic > CreateAreaGameLogic(CGameArea& area) {
  return rstl::make_ncrc_ptr< CAreaGameLogicMP1 >(area);
}

static rstl::ncrc_ptr< IStateManagerGameLogic > CreateStateManagerGameLogic() {
  return rstl::make_ncrc_ptr< CStateManagerGameLogicMP1 >();
}

static rstl::ncrc_ptr< IInGameGuiManager > CreateInGameGuiManager() {
  return rstl::make_ncrc_ptr< CInGameGuiManagerMP1 >();
}

static rstl::ncrc_ptr< CGameIOWin > CreateGameIOWin(const rstl::strong_ptr< CStateManager >& mgr,
                                                    const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                                    CIOWin::EMessageResult defaultResult,
                                                    const rstl::ncrc_ptr< IInGameGuiManager >& guiManager) {
  return rstl::make_ncrc_ptr< CGameIOWinMP1 >(mgr, gameState, defaultResult, guiManager);
}

static rstl::ncrc_ptr< CHUDIOWin > CreateHUDIOWin(const rstl::strong_ptr< CStateManager >& mgr,
                                                  const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                                  CIOWin::EMessageResult defaultResult) {
  return rstl::make_ncrc_ptr< CHUDIOWinMP1 >(gameState, mgr, defaultResult);
}

static void RegisterFactoriesAndLoaders() {
  CResourceLoaderManager& loaders = gpResourceFactoryImpl->LoaderManager();
  loaders.AddFactory(FFiniteStateMachineFactoryMP1Def);
  loaders.AddFactory(FLegacyScanVisorFactoryMP1Def);
  loaders.AddFactory(FPathFindAreaFactoryMP1Def);
  loaders.AddFactory(FRedundantHintSetFactoryMP1Def);
  loaders.AddFactory(FMapUniverseFactoryDef);
  NScriptLoaderMP1::RegisterComponentLoaders();
  NScriptLoaderMP1::RegisterComplexPropertyLoaders();
  NCameraBuilderMP1::RegisterLoaders();
}

static void UnregisterFactoriesAndLoaders() {
  CResourceLoaderManager& loaders = gpResourceFactoryImpl->LoaderManager();
  loaders.RemoveFactory(FFiniteStateMachineFactoryMP1Def);
  loaders.RemoveFactory(FLegacyScanVisorFactoryMP1Def);
  loaders.RemoveFactory(FPathFindAreaFactoryMP1Def);
  loaders.RemoveFactory(FRedundantHintSetFactoryMP1Def);
  loaders.RemoveFactory(FMapUniverseFactoryDef);
  NCameraBuilderMP1::UnregisterLoaders();
  NScriptLoaderMP1::UnregisterComplexPropertyLoaders();
  NScriptLoaderMP1::UnregisterComponentLoaders();
}

static void CreateGlobals(CGameState& state, const CObjectId& area) {
  gpGlobalsMP1.reset(new CGameGlobalObjectsMP1(state, area));
  CModConSceneNodeProxy::sModConSceneNodeProxyBuilder = &CModConSceneNodeProxyMP1::Build;
  CWorldModelSceneNodeProxy::sWorldModelSceneNodeProxyBuilder = &CWorldModelSceneNodeProxyMP1::Build;
  CLavaSurfaceSceneNodeProxy::spBuilder = &CLavaSurfaceSceneNodeProxyMP1::Build;
  CParticleSystemParms::spDefaultParticleNodeBuilder = NParticleUtilsMP1::particle_render_node_builder();
  NEntityUtils::RegisterEntityToCharacterTranslator(&NEntityUtilsMP1::TranslateEntityToCharacter);
}

static void DestroyGlobals() {
  gpGlobalsMP1.reset(nullptr);
  NEntityUtils::UnregisterEntityToCharacterTranslator();
}

static void OnAssignNewGameState(CGameState& state) {
  if (gpGlobalsMP1.get() != nullptr) {
    gpGlobalsMP1->OnAssignNewGameState(state);
  }
}

static const bool TrySetupPreloads(const CGameState& state) { return gpGlobalsMP1->TrySetupPreloads(state); }

static rstl::auto_ptr< IExtendedGameState > StreamNewExtGameState(CInputStream& in, const uint version) {
  CInputBitStream bits(in);
  return rstl::auto_ptr< IExtendedGameState >(NEW CExtGameStateMP1(bits, version));
}

static void ResetExtGameStateFromStream(rstl::auto_ptr< IExtendedGameState >& state, CInputStream& in,
                                        const uint version) {
  if (state.get() != nullptr) {
    state->ResetFromStream(in, version);
  } else {
    state = StreamNewExtGameState(in, version);
  }
}

static rstl::auto_ptr< IExtendedGameState > CreateNewExtGameState() {
  return rstl::auto_ptr< IExtendedGameState >(NEW CExtGameStateMP1());
}

static rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState > CreateNewPlayerInstanceState() {
  return rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState >(NEW CPlayerInstanceStateMPT());
}

static void SoftReset() {}

static const CGameLoaderIOWin::TLoaderOptions GetLoaderOptions() {
  return CGameLoaderIOWin::TLoaderOptions(1 << CGameLoaderIOWin::kLO_Unknown2);
}

CGameGlobalObjectsMP1::CGameGlobalObjectsMP1(CGameState& state, const CObjectId&)
: mTweakManager(NEW CInGameTweakManagerMP1())
, mTweaks(NEW CTweaksMP1())
, mUniverseInfo(NEW CUniverseInfoMP1())
, mAiFuncMap(NEW CAiFuncMapMP1()) {
  gpTweakManager = mTweakManager.get();
  OnAssignNewGameState(state);
  gpUniverseInfo = mUniverseInfo.get();
  NSceneProxy::set_scene_game_data_builder_fn(&BuildSceneGameData);
}

void CGameGlobalObjectsMP1::OnAssignNewGameState(CGameState& state) {
  gpGameState = static_cast< const CExtGameStateMP1* >(state.GetExtendedState())->GameState();
  gpGameState->SetDifficulty(CGameStateMP1::EDifficulty(state.GetDifficulty()));
  gpGameState->SetGameCompleted(false);
}

CGameGlobalObjectsMP1::~CGameGlobalObjectsMP1() {
  NSceneProxy::set_scene_game_data_builder_fn(nullptr);
  gpTweakManager = nullptr;
  gpGameState = nullptr;
  gpUniverseInfo = nullptr;
}

void CGameGlobalObjectsMP1::SoftReset() {}

bool CGameGlobalObjectsMP1::TrySetupPreloads(const CGameState& state) {
  const bool complete = gpUniverseInfo->CheckLoadComplete();
  if (complete) {
    gpUniverseInfo->Initialize(state);
    mTweaks->RegisterTweaks();
    mTweaks->RegisterResourceTweaks();
  }
  return complete;
}

void Initialize() {
  NMultiGameSetupManager::RegisterGameSetupFunctions(
      CFourCC('M', 'P', 'R', '1'), &CreateAreaGameLogic, &CreateStateManagerGameLogic, &CreateInGameGuiManager,
      &CreateGameIOWin, &CreateHUDIOWin, NMultiGameSetupManager::FVoid(&RegisterFactoriesAndLoaders),
      NMultiGameSetupManager::FVoid(&UnregisterFactoriesAndLoaders),
      NMultiGameSetupManager::FCreateGlobals(&CreateGlobals), NMultiGameSetupManager::FVoid(&DestroyGlobals),
      NMultiGameSetupManager::FAssignNewGameState(&NMP1Setup::OnAssignNewGameState),
      NMultiGameSetupManager::FTrySetupPreloads(&NMP1Setup::TrySetupPreloads),
      NMultiGameSetupManager::FStreamNewExtGameState(&StreamNewExtGameState),
      NMultiGameSetupManager::FResetExtGameState(&ResetExtGameStateFromStream),
      NMultiGameSetupManager::FCreateNewExtGameState(&CreateNewExtGameState),
      NMultiGameSetupManager::FCreateNewPlayerInstanceState(&CreateNewPlayerInstanceState),
      NMultiGameSetupManager::FVoid(&NMP1Setup::SoftReset),
      NMultiGameSetupManager::FGetLoaderOptions(&GetLoaderOptions));
}

void Shutdown() {}

} // namespace NMP1Setup
