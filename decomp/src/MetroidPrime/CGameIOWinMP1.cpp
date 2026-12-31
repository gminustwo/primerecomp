#include "MetroidPrime/CGameIOWinMP1.hpp"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CColorAccessibilityManager.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CCommandFrame.hpp"
#include "MetroidPrime/CDecalManagerMP1.hpp"
#include "MetroidPrime/CGameRendererMP1.hpp"
#include "MetroidPrime/CHUDIOWinMP1.hpp"
#include "MetroidPrime/CInGameGuiManagerMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/CWorldTransitionIOWin.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCinematicCameraMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Player/CGameOptions.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"

using NCameraFilterMP1::CCameraFilterPass;

// The text of a new game's first landing.
static const rstl::string skFirstSpawnText(rstl::string_l("[CEDB5BA7]_000"));

static inline CHUDIOWinMP1* HudWindow() { return static_cast< CHUDIOWinMP1* >(CHUDIOWin::Instance()); }

// The sound of a world's name; the world is loaded from a saved game then.
static inline CObjectId GetWorldNameSound(CObjectId world) {
  static const rstl::pair< CObjectId, CObjectId > skWorldNameSounds[] = {
      {CObjectId(CGuid("4b5e8635-0f43-4ffb-9427-2e62186e517d")), CObjectId(CGuid("140c5caa-3f0f-40d8-8bb1-83f4213e8330"))},
      {CObjectId(CGuid("914061a2-c17a-4826-94f5-be4faf90cae7")), CObjectId(CGuid("151706b6-4829-4894-b0bc-88a7540ce8fc"))},
      {CObjectId(CGuid("81b62adb-88f3-46f0-a43c-b8ccdfc354df")), CObjectId(CGuid("e9b204fa-0df6-46a3-8eb2-e8afae80ae1a"))},
      {CObjectId(CGuid("73f2640c-cfb2-407b-a786-47a263ef0001")), CObjectId(CGuid("597c3d18-03d0-4aab-ac86-d2fbb26376f4"))},
      {CObjectId(CGuid("d3e02263-def7-4a66-bef4-26a45e8c59a8")), CObjectId(CGuid("771a7489-dc44-4f10-a71d-57da75535658"))},
      {CObjectId(CGuid("f5712eed-dde1-47bf-8670-d0664954861a")), CObjectId(CGuid("7d30264e-00d7-413d-a64f-ae449efb6d09"))},
      {CObjectId(CGuid("73318837-09ac-4dbb-bc66-d26950259b27")), CObjectId(CGuid("f32bd90f-aa18-4cfb-83c3-825ca68f048d"))},
  };
  for (const rstl::pair< CObjectId, CObjectId >& sound : skWorldNameSounds) {
    if (sound.first == world) {
      return sound.second;
    }
  }
  return CObjectId::Invalid();
}

inline CInGameGuiManagerMP1& CGameIOWinMP1::GuiManager() const {
  return static_cast< CInGameGuiManagerMP1& >(*mGuiManager);
}

CGameIOWinMP1::CGameIOWinMP1(const rstl::strong_ptr< CStateManager >& mgr,
                             const rstl::ncrc_ptr< CGameStateManager >& gameState, EMessageResult defaultResult,
                             const rstl::ncrc_ptr< IInGameGuiManager >& guiManager)
: CGameIOWin(rstl::string_l("CGameIOWinMP1"), mgr, gameState, defaultResult)
, mGuiManager(guiManager)
, mFlowState(kGFS_InGame)
, mCineSkipTime(0.f)
, mCineTime(0.f)
, mSkippedCineCam(kInvalidUniqueId)
, mInitialized(false)
, mPlayerAlive(true) {
  if (CWorldTransitionIOWin::CanEnableTextTeleport()) {
    if (gpGameState->GetInitPowerupsAtFirstSpawn()) {
      CWorldTransitionIOWin::EnableTextTeleport(skFirstSpawnText, CObjectId::Invalid());
    } else {
      const CObjectId world = gpGameState->GetCurrentWorldId();
      if (gpUniverseInfo->DoesWorldExist(world)) {
        const CUniverseInfoMP1::SWorldInfoMP1& info = gpUniverseInfo->GetWorldInfo(world);
        if (!info.mName.empty()) {
          CWorldTransitionIOWin::EnableTextTeleport(info.mName, GetWorldNameSound(world));
        }
      }
    }
  }
}

CGameIOWinMP1::~CGameIOWinMP1() { CDecalManagerMP1::Reinitialize(*mStateManager); }

bool CGameIOWinMP1::RequiresDraw(const CGameDrawState&) const {
  return !CWorldTransitionIOWin::WillDraw() && !GameLogicMP1(*mStateManager).GetXc10_1();
}

CIOWin::EMessageResult CGameIOWinMP1::FrameBegin(CArchitectureQueue& queue) {
  gpGameState->GameOptions().SyncWithBaseGameOptions(*mStateManager->GetGameState().GameOptions());
  HudWindow()->SetPauseScreen(GameLogicMP1(*mStateManager).GetDesiredPauseScreen());
  const CGameOptions& options = *mStateManager->GetGameState().GameOptions();
  const CTrilogyUtilMPT::EColorAssistMode mode = CTrilogyUtilMPT::ConvertColorAssistModeToEnum(
      options.GetEnumValue(CTrilogyUtilMPT::GetColorAssistModeDataEnum()));
  const CTrilogyUtilMPT::EColorAssistStrength strength = CTrilogyUtilMPT::ConvertColorAssistStrengthToEnum(
      options.GetEnumValue(CTrilogyUtilMPT::GetColorAssistStrengthDataEnum()));
  CColorAccessibilityManager::QueueColorBlindMode(CTrilogyUtilMPT::GetColorBlindTypeFromOptions(mode, strength));
  return CStateManagerIOWin::FrameBegin(queue);
}

CIOWin::EMessageResult CGameIOWinMP1::UserInput(const CArchMsgParmUserInput& input, CArchitectureQueue& queue) {
  EMessageResult result = GetDefaultMessageResult();
  if (!mInitialized) {
    return result;
  }
  CStateManager& mgr = *mStateManager;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (mFlowState) {
  case kGFS_InGame:
    if (input.mInput.GetControllerIndex() == 0) {
      const CCommandFrame& frame = mgr.GetCommandFrame();
      const CCinematicCameraMP1* const camera =
          TCastToPtr< CCinematicCameraMP1 >(logic.GetCameraManager()->GetCurrentCinematicCamera(mgr));
      if (camera != nullptr) {
        mCineTime = CMath::NeonMin(mCineTime + input.mInput.GetDeltaTime(), 2.f);
#ifdef REPRIMED
        // + (Start) skips as well, not only A (command 1): it opens the map otherwise, not during a cutscene
        const bool start = frame.GetDigitalPressedInput(
            NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_MapExit), input.mInput,
            CCommandFrame::kFM_Filtered);
#else
        const bool start = false;
#endif
        if (logic.GetCinematicSkipObject() != kInvalidUniqueId && mCineTime >= 2.f &&
            (start ||
             frame.GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(1)),
                                          input.mInput, CCommandFrame::kFM_Filtered))) {
          mSkippedCineCam = camera->GetUniqueId();
          mFlowState = kGFS_CinematicSkip;
          mCineSkipTime = 0.f;
          mCineTime = 0.f;
          return result;
        }
      } else {
        mCineTime = 0.f;
        if (frame.GetDigitalPressedInput(
                NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_ExitPauseScreen), input.mInput,
                CCommandFrame::kFM_Filtered)) {
          logic.SetDesiredPauseScreen(CStateManagerGameLogicMP1::kPS_PauseGame);
        }
        if (logic.CanEnterMapScreen() &&
            frame.GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_MapExit),
                                         input.mInput, CCommandFrame::kFM_Filtered)) {
          logic.SetDesiredPauseScreen(CStateManagerGameLogicMP1::kPS_MapScreen);
        }
      }
    }
    // Falls through.
  case kGFS_Paused:
    logic.SetRandomAvailable(true);
    result = CStateManagerIOWin::UserInput(input, queue);
    logic.SetRandomAvailable(false);
    break;
  default:
    break;
  }
  GuiManager().ProcessControllerInput(mgr, input.mInput, queue);
  return result;
}

CIOWin::EMessageResult CGameIOWinMP1::TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) {
  EMessageResult result = GetDefaultMessageResult();
  CStateManager& mgr = *mStateManager;
  mInitialized = true;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mgr.BeginInputFrame();

  switch (mFlowState) {
  case kGFS_CinematicSkip: {
    mCineSkipTime += tick.mDeltaTime;
    const CCinematicCameraMP1* const camera =
        TCastToPtr< CCinematicCameraMP1 >(logic.GetCameraManager()->GetCurrentCinematicCamera(mgr));
    if (camera == nullptr || (mCineSkipTime >= 1.f && logic.SpecialSkipCinematic()) ||
        ((camera->GetFlags() & CCinematicCameraMP1::kF_FinishSkip) != 0 && mSkippedCineCam != camera->GetUniqueId())) {
      GuiManager().StartFadeIn();
      mSkippedCineCam = kInvalidUniqueId;
      mFlowState = kGFS_InGame;
    }
  }
    // Falls through.
  case kGFS_InGame: {
    logic.SetRandomAvailable(true);
    bool pauseScreen = true;
    switch (logic.GetDesiredPauseScreen()) {
    case CStateManagerGameLogicMP1::kPS_InGame:
      result = CGameIOWin::TimerTick(tick, queue);
      pauseScreen = false;
      break;
    case CStateManagerGameLogicMP1::kPS_MapScreen:
      EnterMapScreen();
      break;
    case CStateManagerGameLogicMP1::kPS_PauseGame:
      EnterInventoryScreen();
      break;
    case CStateManagerGameLogicMP1::kPS_LogBook:
      EnterLogBookScreen();
      break;
    case CStateManagerGameLogicMP1::kPS_SaveGame:
      EnterSaveGameScreen();
      break;
    case CStateManagerGameLogicMP1::kPS_MessageScreen:
      EnterMessageScreen();
      break;
    default:
      break;
    }
    logic.PlayerState()->SetIsFusionEnabled(pauseScreen);
    if (mPlayerAlive && !logic.GetPlayerState()->IsPlayerAlive()) {
      PlayerDied();
    }
    logic.SetRandomAvailable(false);
    break;
  }
  case kGFS_Paused:
    if (!GuiManager().IsGamePaused()) {
      logic.SetInSaveUI(GuiManager().GetIsInSaveUI());
      UnpauseGame();
      if (logic.GetPauseHudMessage() != 0) {
        logic.IncrementHudMessageFrameCount();
      }
    }
    break;
  case kGFS_SamusDied:
    if (logic.GetPlayer()->IsPlayerDeadEnough()) {
      HudWindow()->SetGameResult(CHUDIOWinMP1::kGR_PlayerDied);
      result = kMR_RemoveIOWin;
    } else {
      result = CGameIOWin::TimerTick(tick, queue);
    }
    break;
  }

  GuiManager().Update(mgr, tick.mDeltaTime, queue, IsHudUpdate());
  mgr.LegacyEndInputFrame();
  return result;
}

void CGameIOWinMP1::EnterMapScreen() {
  mFlowState = kGFS_Paused;
  GuiManager().PauseGame(*mStateManager, NInGameGuiStatesMP1::kIGGS_MapScreen);
  GameLogicMP1(*mStateManager).SetIsInMapScreen(true);
}

void CGameIOWinMP1::EnterInventoryScreen() {
  mFlowState = kGFS_Paused;
  GuiManager().PauseGame(*mStateManager, NInGameGuiStatesMP1::kIGGS_PauseGame);
}

void CGameIOWinMP1::EnterLogBookScreen() {
  mFlowState = kGFS_Paused;
  GuiManager().PauseGame(*mStateManager, NInGameGuiStatesMP1::kIGGS_PauseLogBook);
}

void CGameIOWinMP1::EnterSaveGameScreen() {
  mFlowState = kGFS_Paused;
  GuiManager().PauseGame(*mStateManager, NInGameGuiStatesMP1::kIGGS_PauseSaveGame);
}

void CGameIOWinMP1::EnterMessageScreen() {
  mFlowState = kGFS_Paused;
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(*mStateManager);
  GuiManager().ShowPauseGameHudMessage(*mStateManager, logic.GetPauseHudMessage(), logic.GetHudMessageTime(),
                                       logic.GetPauseHudMessageLargeText(), logic.GetPauseHudMessageSound());
}

void CGameIOWinMP1::PlayerDied() {
  mFlowState = kGFS_SamusDied;
  mPlayerAlive = false;
}

void CGameIOWinMP1::UnpauseGame() {
  mFlowState = kGFS_InGame;
  GameLogicMP1(*mStateManager).SetDesiredPauseScreen(CStateManagerGameLogicMP1::kPS_InGame);
  GuiManager().UnpauseGame(*mStateManager);
}

bool CGameIOWinMP1::IsHudUpdate() const { return mFlowState == kGFS_InGame || mFlowState == kGFS_SamusDied; }

CIOWin::EMessageResult CGameIOWinMP1::UpdateRenderState(float, CArchitectureQueue&) {
  NRenderUtilMPT::TickRenderTimings();
  CStateManager& mgr = *mStateManager;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.CreateRenderCommandStates();
  CGameRendererMP1& renderer = static_cast< CGameRendererMP1& >(*logic.GameRenderer());
  if (GuiManager().GetIsGameDraw()) {
    mgr.UpdateRenderState();
    renderer.SetPvsMode(0);
  } else {
    logic.IncrementRenderFrameCount();
    renderer.SetPvsMode(1);
  }
  GuiManager().PreRender(mgr, IsHudUpdate());
  GuiManager().Draw(mgr);
  if (mFlowState == kGFS_CinematicSkip) {
    const float color = CMath::Clamp(0.f, 1.f - mCineSkipTime, 1.f);
    CCameraFilterPass::DrawFilter(mgr, 2, *logic.GetGuiStreamedGeometry(), CCameraFilterPass::kFT_Multiply,
                                  CCameraFilterPass::kFS_Fullscreen, CColor4f(color, color, color, color),
                                  rstl::optional_object< CToken >(), 1.f);
  }
  logic.PushRenderCommandStates();
  return GetDefaultMessageResult();
}

CIOWin::EMessageResult CGameIOWinMP1::FrameEnd(CArchitectureQueue& queue) {
  const EMessageResult result = CStateManagerIOWin::FrameEnd(queue);
  gpGameState->GameOptions().PushToBaseGameOptions(*mStateManager->GameState().GameOptions());
  return GameLogicMP1(*mStateManager).GetXc10_1() ? kMR_RemoveIOWin : result;
}
