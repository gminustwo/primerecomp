#include "MetroidPrime/CGameLoaderIOWin.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Graphics/CColorAccessibilityManager.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CFrontEndIOWin.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameFlowIOWin.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGameIOWin.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGamePreloadIOWin.hpp"
#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CGameUnloaderIOWin.hpp"
#include "MetroidPrime/CHUDIOWin.hpp"
#include "MetroidPrime/CLoadGame.hpp"
#include "MetroidPrime/CLoadingScreenIOWin.hpp"
#include "MetroidPrime/CLoadingScreenRenderJob.hpp"
#include "MetroidPrime/CMovieIOWin.hpp"
#include "MetroidPrime/CPauseMenuIOWin.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicDefault.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/CWorldTransitionIOWin.hpp"
#include "MetroidPrime/IInGameGuiManager.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "MetroidPrime/NMultiGameSetupManager.hpp"

static inline void create_iowin(CArchitectureQueue& queue, int msgPriority, int drawPriority,
                                const rstl::ncrc_ptr< CIOWin >& win) {
  queue.Push(NArchMsg::CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority(msgPriority),
                                             IOWinPriorities::EIOWinDrawPriority(drawPriority), win));
}

// The game's four letters behind a name.
static inline rstl::string game_suffix(const CFourCC& game) {
  return rstl::string(reinterpret_cast< const char* >(&game), sizeof(game));
}

static inline rstl::string join(const rstl::string& a, const rstl::string& b) {
  rstl::string both(a);
  both += b;
  return both;
}

static inline rstl::optional_object< TToken< CUniverseInfo > > get_universe_token(const CObjectTag& tag) {
  if (tag.GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CUniverseInfo > >();
  }
  return TToken< CUniverseInfo >(gpResourceStore->GetObj(tag));
}

// The one of the game that is running, else the one without letters.
static inline CObjectId find_area(const char* name, const CFourCC& game) {
  CObjectId area = gpAreaPakManager->GetResourceIdByNameAndGameType(name, game);
  if (area == CObjectId::Invalid()) {
    const rstl::string ofGame = name + game_suffix(game);
    area = gpAreaPakManager->GetResourceIdByName(ofGame.data());
  }
  return area;
}

CGameLoaderIOWin::CGameLoaderIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, TLoaderOptions options,
                                   const CGameState::SInitialState& initialState)
: CIOWin(rstl::string_l("GameLoaderIOWin"))
, mGameState(gameState)
, mOptions(options)
, mState(kS_PlayMusic)
, mInitialState(initialState) {
  CAudioManager::SetGameState(NAudioManager::kGS_Always, NAudioManager::kEL_No);
  if (const CObjectTag* const tag = gpResourceFactoryImpl->GetResourceIdByName("Music_Demo2_Splash")) {
    mMusic =
        TOptionalToken< CAudioSoundEffect >::GetCachedObjLocked(*gpResourceStore, tag->GetId(), CObjectId::Invalid());
  }
}

CGameLoaderIOWin::~CGameLoaderIOWin() {
  // It can't stop in the middle.
  if (mState != kS_Done) {
    do {
      CArchitectureQueue queue;
      const float dt = CGameArchitectureSupport::GetSimulationTimeStep();
      TimerTick(dt, queue);
      CThread::SleepCurrentThread(uint(dt * 1000.f * 0.5f));
    } while (mState != kS_Done);
    for (const rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr) {
        while (!mgr->ShutdownState()) {
        }
      }
    }
  }
}

CIOWin::EMessageResult CGameLoaderIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                   CIOWinUtils& utils) {
  switch (message.GetType()) {
  case kAM_FrameEnd:
    return FrameEnd(queue, utils);
  case kAM_QuitGameplay:
    mQuitMessage = message;
    return kMR_Exit;
  case kAM_TimerTick:
    TimerTick(NArchMsg::GetParm_TimerTick(message).mDeltaTime, queue);
    return kMR_Exit;
  default:
    return kMR_Normal;
  }
}

void CGameLoaderIOWin::TimerTick(float dt, CArchitectureQueue& queue) {
  switch (mState) {
  case kS_PlayMusic:
    if (mMusic.valid()) {
      if (!mMusic->TryToCache()) {
        return;
      }
      mMusicHandle = mMusic->GetLast()->Play2dSound();
    }
    mState = kS_Begin;
    break;

  case kS_ReleaseMemory:
    CAudioManager::ForceStopAllSoundsForShutdown();
    if (!CGameGlobalObjects::GameAreaMemoryManager().ClearCachedDataAndReleaseAllocators()) {
      return;
    }
    mState = kS_Begin;
    break;

  case kS_Begin:
    queue.Push(NArchMsg::CreateMsg_GameLoadBegin());
    if (mInitialState.mSaveId != -1) {
      mLoadGame.reset(NEW CLoadGame());
      mState = kS_ReadSave;
    } else {
      mState = kS_SelectGameType;
    }
    break;

  case kS_ReadSave:
    if (mLoadGame.get() == nullptr) {
      return;
    }
    mLoadGame->Update(dt, mGameState->GameState());
    if (!mLoadGame->IsFinished()) {
      return;
    }
    mState = kS_SelectGameType;
    break;

  case kS_SelectGameType: {
    const CGameState* const saved =
        mLoadGame.get() != nullptr ? mLoadGame->GetGameState(mInitialState.mSaveId) : nullptr;
    const CFourCC game =
        saved != nullptr ? saved->GetGameType() : gpAreaPakManager->GetGameTypeByRoom(mInitialState.mAreaAssetId);
    if (game != NMultiGameSetupManager::GetLoadedGameId()) {
      NMultiGameSetupManager::DestroyGlobals();
      NMultiGameSetupManager::UnregisterFactoriesAndLoaders();
      mOptions.Set(kLO_NewGame, true);
    }
    NMultiGameSetupManager::RegisterFactoriesAndLoaders(game);
    queue.Push(NArchMsg::CreateMsg_GameTypeSelected(game));
    if (const CLoadingScreenIOWin* const screen = CLoadingScreenIOWin::Instance()) {
      screen->SendRenderJobMsg(CLoadingScreenRenderJob::MakeSafeToLoadAreaImageMsg(
          saved != nullptr ? saved->GetCurrentAreaAssetId() : mInitialState.mAreaAssetId));
    }
    mState = kS_WaitForPreloads;
    break;
  }

  case kS_WaitForPreloads:
    if (!CGamePreloadIOWin::ArePreloadsLoaded()) {
      return;
    }
    if (mLoadGame.get() != nullptr) {
      mLoadGame->CopyToGameState(mGameState, mInitialState);
      mLoadGame.reset();
    } else {
      CGameState& state = mGameState->GameState();
      if (mOptions.Has(kLO_NewGame)) {
        rstl::auto_ptr< CGameState > reset = CGameState::ResetGameState(state, mInitialState, CGameState::kFPD_No);
        mGameState->AssignNewGameState(reset);
      } else {
        CGameState::ContinueWithNewInitialState(state, mInitialState);
      }
    }
    mState = kS_LoadUniverse;
    break;

  case kS_LoadUniverse:
    if (!mUniverseInfo.valid()) {
      CGameState& state = mGameState->GameState();
      if (const CObjectTag* const tag = gpResourceFactoryImpl->GetResourceIdByName("UniverseInfo")) {
        mUniverseInfo = get_universe_token(*tag);
        if (mUniverseInfo.valid()) {
          mUniverseInfo->Lock();
          rstl::single_ptr< CUniverseInfo > built = CUniverseInfo::BuildFromToken(*mUniverseInfo);
          const rstl::ncrc_ptr< CUniverseInfo > info(built.release());
          state.UniverseState().SetUniverseInfo(info);
        }
      }
    }
    mState = kS_CreateGlobals;
  case kS_CreateGlobals:
    NMultiGameSetupManager::CreateGlobals(mGameState->GameState());
    mState = kS_SetupPreloads;
  case kS_SetupPreloads:
    if (!NMultiGameSetupManager::TrySetupPreloads(mGameState->GameState())) {
      return;
    }
    mOptions = TLoaderOptions(uchar(mOptions.GetBits() | NMultiGameSetupManager::GetLoaderOptions().GetBits()));
    queue.Push(NArchMsg::CreateMsg_GameSpecialEvent(NArchMsg::EGameSpecialEvent(2)));
    mState = kS_ResetInstanceState;
  case kS_ResetInstanceState:
    mGameState->GameState().ResetGameInstanceState();
    mState = kS_CreateStateManagers;
  case kS_CreateStateManagers: {
    const CFourCC game = mGameState->GameState().GetGameType();
    if (mGameState->GameState().IsInFrontEndArea(CGameState::kRTIAI_No)) {
      mStateManagers[3].take(rstl::make_strong< CStateManager, CStateManager >(
          NStateManager::kSMT_Unknown3, mGameState->GameState().GetCurrentAreaAssetId(), mGameState));
    } else {
      const rstl::ncrc_ptr< IStateManagerGameLogic > logic = NMultiGameSetupManager::CreateStateManagerGameLogic(game);
      mStateManagers[1].take(rstl::make_strong< CStateManager, CStateManager >(
          NStateManager::kSMT_Game, mGameState->GameState().GetCurrentAreaAssetId(), mGameState, logic));
      if (!CWorldTransitionIOWin::IsInitialized()) {
        {
          const CObjectId area = logic->GetWorldTransitionAreaId(1);
          const bool exists = gpAreaPakManager->HasValidWorldPakResourceId(area);
          if (area != CObjectId::Invalid() && exists) {
            const rstl::ncrc_ptr< IStateManagerGameLogic > none = rstl::make_ncrc_ptr< CStateManagerGameLogicDefault >();
            mStateManagers[6].take(rstl::make_strong< CStateManager, CStateManager >(NStateManager::kSMT_Unknown6, area,
                                                                                     mGameState, none));
          }
        }
        {
          const CObjectId area = logic->GetWorldTransitionAreaId(0);
          const bool exists = gpAreaPakManager->HasValidWorldPakResourceId(area);
          if (area != CObjectId::Invalid() && exists) {
            const rstl::ncrc_ptr< IStateManagerGameLogic > none = rstl::make_ncrc_ptr< CStateManagerGameLogicDefault >();
            mStateManagers[5].take(rstl::make_strong< CStateManager, CStateManager >(NStateManager::kSMT_Unknown5, area,
                                                                                     mGameState, none));
          }
        }
      }
      if (mOptions.Has(kLO_Unknown2)) {
        const CObjectId area = find_area("UI_HUD", game);
        if (area != CObjectId::Invalid()) {
          mStateManagers[0].take(
              rstl::make_strong< CStateManager, CStateManager >(NStateManager::kSMT_Unknown0, area, mGameState));
        }
      }
      if (mOptions.Has(kLO_PauseMenu)) {
        const CObjectId area = find_area("UI_PauseMenu", game);
        if (area != CObjectId::Invalid()) {
          mStateManagers[2].take(
              rstl::make_strong< CStateManager, CStateManager >(NStateManager::kSMT_Unknown2, area, mGameState));
        }
      }
    }

    CObjectId kernel = CObjectId::Invalid();
    if (mOptions.Has(kLO_KernelOfGame)) {
      const rstl::string ofGame = join(CGameGlobalObjects::KernelPakNoExt(), game_suffix(game));
      kernel = gpAreaPakManager->GetResourceIdByName(ofGame.data());
      if (kernel == CObjectId::Invalid()) {
        kernel = gpAreaPakManager->GetResourceIdByName(CGameGlobalObjects::KernelPakNoExt().data());
      }
    }
    mStateManagers[4].take(
        rstl::make_strong< CStateManager, CStateManager >(NStateManager::kSMT_Unknown4, kernel, mGameState));
    for (const rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr) {
        mgr->SetWeakThis(rstl::weak_ptr< CStateManager >(mgr));
      }
    }
    mState = kS_WaitForPaks;
  }
  case kS_WaitForPaks:
    if (!gpResourceFactoryImpl->CheckAllCollectionsLoaded()) {
      return;
    }
    mState = kS_InitializeStateManagers;
    break;

  case kS_InitializeStateManagers:
    for (const rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr) {
        mgr->InitializeState();
      }
    }
    mState = kS_CreateWindows;
    break;

  case kS_CreateWindows:
    if (!mGameState->GameState().IsInFrontEndArea(CGameState::kRTIAI_No)) {
      if (mStateManagers[6].get() != nullptr) {
        create_iowin(queue, 0xe, 2,
                     rstl::make_ncrc_ptr< CWorldTransitionIOWin >(mGameState, mStateManagers[6],
                                                                  CWorldTransitionIOWin::kWTI_Second));
      }
      if (mStateManagers[5].get() != nullptr) {
        create_iowin(queue, 0xe, 2,
                     rstl::make_ncrc_ptr< CWorldTransitionIOWin >(mGameState, mStateManagers[5],
                                                                  CWorldTransitionIOWin::kWTI_First));
      }
      const CFourCC game = mGameState->GameState().GetGameType();
      rstl::ncrc_ptr< CIOWin > hud;
      if (mStateManagers[0].get() != nullptr) {
        hud = NMultiGameSetupManager::CreateHUDIOWin(game, mStateManagers[0], mGameState, kMR_Exit);
      }
      mGuiManager = NMultiGameSetupManager::CreateInGameGuiManager(game);
      mGameIOWin = NMultiGameSetupManager::CreateGameIOWin(game, mStateManagers[1], mGameState,
                                                           hud.get() != nullptr ? kMR_Normal : kMR_Exit, mGuiManager);
      if (mStateManagers[2].get() != nullptr) {
        mPauseMenuIOWin = rstl::make_ncrc_ptr< CPauseMenuIOWin >(mGameState, mStateManagers[2]);
      }
      if (hud.get() != nullptr) {
        create_iowin(queue, 0x19, 9, hud);
      }
    }
    if (mStateManagers[4].get() != nullptr) {
      create_iowin(queue, 0x12, 5, rstl::make_ncrc_ptr< CGameFlowIOWin >(mGameState, mStateManagers[4]));
    }
    mState = kS_WaitForGuiManager;
    break;

  case kS_WaitForGuiManager:
    if (mGuiManager.get() != nullptr && !mGuiManager->CheckBaseLoadComplete()) {
      return;
    }
    mState = kS_WaitForStateManagers;
    break;

  case kS_WaitForStateManagers: {
    bool ready = true;
    for (const rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr) {
        ready &= mgr->InitializeState();
      }
    }
    if (!ready) {
      return;
    }
    mState = kS_WaitForObjects;
    break;
  }

  case kS_WaitForObjects: {
    bool busy = false;
    for (const rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
      if (mgr.get() != nullptr) {
        busy |= mgr->ObjectManager().UpdateLoadtimeProcessQueue(*mgr, dt);
      }
    }
    if (mGuiManager.get() != nullptr) {
      busy |= !mGuiManager->CheckLoadComplete(*mStateManagers[1]);
    }
    if (busy) {
      return;
    }
    if (mMusicHandle.IsValid() && mMusicHandle.IsPlaying()) {
      mMusicHandle.Stop();
      mMusicHandle.SetNull();
      mMusic->UnlockAndForget();
    }
    mState = kS_Done;
    break;
  }

  case kS_Done:
    break;
  }
}

CIOWin::EMessageResult CGameLoaderIOWin::FrameEnd(CArchitectureQueue& queue, CIOWinUtils&) {
  if (mState != kS_Done) {
    return kMR_Exit;
  }
  CColorAccessibilityManager::ColorAccessibilityDataInitialized();
  queue.Push(NArchMsg::CreateMsg_GameLoadEnd());
  CLoadingScreenIOWin* const screen = CLoadingScreenIOWin::Instance();
  CAudioManager::SetGameState(NAudioManager::kGS_Playing, NAudioManager::kEL_No);
  if (mGameIOWin.get() != nullptr) {
    create_iowin(queue, 0x18, 3, mGameIOWin);
  }
  create_iowin(queue, 0x13, 4, rstl::make_ncrc_ptr< CMovieIOWin >());
  if (mPauseMenuIOWin.get() != nullptr) {
    create_iowin(queue, 0x16, 8, mPauseMenuIOWin);
  }
  if (mStateManagers[3].get() != nullptr) {
    create_iowin(queue, 0x15, 0xb, rstl::make_ncrc_ptr< CFrontEndIOWin >(mGameState, mStateManagers[3]));
  }
  {
    // Those of the world transitions stay.
    TStateManagers toUnload(mStateManagers);
    toUnload[6].take(rstl::strong_ptr< CStateManager >());
    toUnload[5].take(rstl::strong_ptr< CStateManager >());
    create_iowin(queue, 0x1a, 3, rstl::make_ncrc_ptr< CGameUnloaderIOWin >(mGameState, toUnload));
  }

  CGameState& state = mGameState->GameState();
  NGameInstanceState::CGameFlowRequests& requests = state.GameInstanceState()->GameFlowRequests();
  if (state.IsInFrontEndArea(CGameState::kRTIAI_No)) {
    requests.QueueGameFlowMessage(NGameFlow::kGFM_Unknown12);
    screen->SetDeactivateMsg(NGameFlow::kGFM_Unknown12);
  } else {
    requests.QueueGameFlowMessage(NGameFlow::kGFM_Unknown0);
    if (mStateManagers[2].get() != nullptr) {
      screen->SetDeactivateMsg(NGameFlow::kGFM_Unknown18);
    } else {
      screen->FadeOut();
    }
  }
  for (const rstl::strong_ptr< CStateManager >& mgr : mStateManagers) {
    if (mgr.get() != nullptr) {
      mgr->ObjectManager().LoadingFinished(*mgr);
    }
  }
  state.InitQuickLoadBuffer();
  if (mQuitMessage.valid()) {
    queue.Push(*mQuitMessage);
    mQuitMessage.clear();
  }
  return kMR_RemoveIOWinAndExit;
}
