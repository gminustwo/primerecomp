#include "MetroidPrime/COptionsScreenMP1.hpp"

#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiGroup.hpp"
#include "GuiSys/CGuiSliderGroup.hpp"
#include "GuiSys/CGuiTableGroup.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiTextSupport.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CPauseScreenManagerMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"

#define TEXT_ID(name) "[500EC6A0]_" name
#define ITEM_ID(name) "[0552A456]_" name

namespace {

struct SOption {
  COptionsScreenMP1::EOption mOption;
  const char* mName;
  float mMin;
  float mMax;
  float mIncrement;
  COptionsScreenMP1::EOptionType mType;
};

struct SOptionCategory {
  int mCount;
  const SOption* mOptions;
  const char* mName;
};

const int skNumOptionCategories = 3; // the fourth one only quits the game
const int skViewRows = 5;

const SOption skControlOptions[] = {
    {COptionsScreenMP1::kO_ControlScheme, "ControlScheme", 0.f, 3.f, 1.f,
     COptionsScreenMP1::kOT_Quadruple},
    {COptionsScreenMP1::kO_SwitchVisorBeam, TEXT_ID("SwichVisorBeamOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_SwapBeamMissile, "SwapBeamMissile", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_SwapVisorMissile, "SwapVisorMissile", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_DualStickCameraControl, "CameraControl", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_DualStickCameraStickX, "CameraStickSensitivityX", 0.5f, 2.5f, 0.05f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCameraStickY, "CameraStickSensitivityY", 0.5f, 5.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCameraGyroX, "CameraGyroSensitivityX", 0.4f, 60.f, 0.4f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCameraGyroY, "CameraGyroSensitivityY", 0.1f, 15.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCursorLock, "CursorLock", 0.f, 3.f, 1.f,
     COptionsScreenMP1::kOT_Quadruple},
    {COptionsScreenMP1::kO_DualStickCursorStickX, "CursorStickSensitivityX", 0.01f, 0.15f, 0.01f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCursorStickY, "CursorStickSensitivityY", 0.01f, 0.15f, 0.01f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCursorGyroX, "CursorGyroSensitivityX", 0.1f, 1.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCursorGyroY, "CursorGyroSensitivityY", 0.1f, 1.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_DualStickCameraPitch, "CameraPitchRecenter", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_DualStickJumpPitch, "JumpPitch", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_DualStickInvertX, "InvertX", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_DualStickInvertY, "InvertY", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_DualStickSpringBall, "SpringBallSensitivity", 0.f, 10.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_PointerCameraX, "CameraSensitivityX", 0.5f, 2.5f, 0.05f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_PointerCameraY, "CameraSensitivityY", 0.1f, 5.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_PointerCursorX, "CursorSensitivityX", 1.f, 25.f, 1.f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_PointerCursorY, "CursorSensitivityY", 1.f, 25.f, 1.f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_PointerCursorLock, "CursorLock", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_PointerResetCursorLock, "ResetCursorLock", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_PointerSpringBall, "SpringBallSensitivity", 0.f, 10.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_HybridCameraStick, "CameraStickSensitivity", 0.5f, 2.5f, 0.05f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_HybridCameraGyroX, "CameraGyroSensitivityX", 0.4f, 60.f, 0.4f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_HybridCameraGyroY, "CameraGyroSensitivityY", 0.1f, 15.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_HybridCursorLock, "CursorLock", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_HybridCursorGyroX, "CursorGyroSensitivityX", 0.1f, 1.f, 0.05f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_HybridCursorGyroY, "CursorGyroSensitivityY", 0.1f, 1.f, 0.05f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_HybridCameraPitch, "CameraPitchRecenter", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_HybridJumpPitch, "JumpPitch", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_HybridInvertX, "InvertX", 0.f, 1.f, 1.f, COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_HybridSpringBall, "SpringBallSensitivity", 0.f, 10.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_ClassicSwapXY, "SwapXY", 0.f, 1.f, 1.f, COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_ClassicMapButton, "LegacyMapButton", 0.f, 2.f, 1.f,
     COptionsScreenMP1::kOT_Triple},
    {COptionsScreenMP1::kO_ClassicInvertX, "InvertX", 0.f, 1.f, 1.f, COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_ClassicInvertY, "InvertY", 0.f, 1.f, 1.f, COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_ClassicCameraStick, "CameraStickSensitivity", 0.5f, 2.5f, 0.05f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_ClassicSpringBall, "SpringBallSensitivity", 0.f, 10.f, 0.1f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_RestoreDefaults, TEXT_ID("RestoreDefaultOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_RestoreDefaults},
};

const SOption skDisplayOptions[] = {
    {COptionsScreenMP1::kO_HudOpacity, TEXT_ID("HudOpacityOption"), 0.f, 255.f, 2.55f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_HelmetVisibility, TEXT_ID("HelmetOpacityOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_HudLag, TEXT_ID("HudLagOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_EnglishHud, TEXT_ID("EnglishHudOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_HintSystem, TEXT_ID("RedundantHintOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_ExtrasAlerts, "ExtrasAlerts", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_ColorblindMode, "ColorblindMode", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Quadruple},
    {COptionsScreenMP1::kO_ColorblindStrength, "ColorblindStrength", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Triple},
    {COptionsScreenMP1::kO_RestoreDefaults, TEXT_ID("RestoreDefaultOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_RestoreDefaults},
};

const SOption skSoundOptions[] = {
    {COptionsScreenMP1::kO_SfxVolume, TEXT_ID("SFXVolumeOption"), 0.f, 100.f, 1.f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_MusicVolume, TEXT_ID("MusicVolumeOption"), 0.f, 100.f, 1.f,
     COptionsScreenMP1::kOT_Slider},
    {COptionsScreenMP1::kO_NarrationMode, "NarrationMode", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Triple},
    {COptionsScreenMP1::kO_Subtitles, "CinematicSubtitles", 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_Double},
    {COptionsScreenMP1::kO_RestoreDefaults, TEXT_ID("RestoreDefaultOption"), 0.f, 1.f, 1.f,
     COptionsScreenMP1::kOT_RestoreDefaults},
};

const SOptionCategory skOptionCategories[] = {
    {43, skControlOptions, TEXT_ID("ControllerOptions")},
    {9, skDisplayOptions, TEXT_ID("DisplayOptions")},
    {5, skSoundOptions, TEXT_ID("SoundOptions")},
    {0, nullptr, TEXT_ID("QuitGameOption")},
};

// Whether an option is there with the way to control the game that is chosen, and with the other
// options.
[[gnu::noinline]] bool is_shown(const CGameOptionsMP1& options, COptionsScreenMP1::EOption option) {
  const CGameOptionsMP1::EControlScheme scheme = options.GetCurrentControllerScheme();
  switch (option) {
  case COptionsScreenMP1::kO_EnglishHud:
    switch (COsContext::GetLanguage()) {
    case COsContext::kLA_Japanese:
    case COsContext::kLA_SimplifiedChinese:
    case COsContext::kLA_TraditionalChinese:
    case COsContext::kLA_Korean:
      return true;
    default:
      return false;
    }
  case COptionsScreenMP1::kO_ColorblindStrength:
    return options.GetColorAssistMode() != 0;
  case COptionsScreenMP1::kO_Subtitles:
    return options.GetNarrationMode() == CGameOptionsMP1::kNM_On ||
           options.GetNarrationMode() == CGameOptionsMP1::kNM_Japanese;

  case COptionsScreenMP1::kO_SwapBeamMissile:
    return scheme == CGameOptionsMP1::kCS_DualStick &&
           !options.GetIsSwitchVisorBeamControls(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_SwapVisorMissile:
    return scheme == CGameOptionsMP1::kCS_DualStick &&
           options.GetIsSwitchVisorBeamControls(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_DualStickCameraControl:
  case COptionsScreenMP1::kO_DualStickCameraStickX:
  case COptionsScreenMP1::kO_DualStickCameraStickY:
  case COptionsScreenMP1::kO_DualStickCursorLock:
  case COptionsScreenMP1::kO_DualStickInvertX:
  case COptionsScreenMP1::kO_DualStickInvertY:
  case COptionsScreenMP1::kO_DualStickSpringBall:
    return scheme == CGameOptionsMP1::kCS_DualStick;
  case COptionsScreenMP1::kO_DualStickCameraGyroX:
  case COptionsScreenMP1::kO_DualStickCameraGyroY:
    return scheme == CGameOptionsMP1::kCS_DualStick &&
           options.GetCameraControl(CGameOptionsMP1::kCS_DualStick) ==
               CGameOptionsMP1::kCC_GyroAndStick;
  case COptionsScreenMP1::kO_DualStickCursorStickX:
  case COptionsScreenMP1::kO_DualStickCursorStickY:
    return scheme == CGameOptionsMP1::kCS_DualStick &&
           (options.GetCursorLock(CGameOptionsMP1::kCS_DualStick) == CGameOptionsMP1::kCL_Stick ||
            options.GetCursorLock(CGameOptionsMP1::kCS_DualStick) == CGameOptionsMP1::kCL_Both);
  case COptionsScreenMP1::kO_DualStickCursorGyroX:
  case COptionsScreenMP1::kO_DualStickCursorGyroY:
    return scheme == CGameOptionsMP1::kCS_DualStick &&
           (options.GetCursorLock(CGameOptionsMP1::kCS_DualStick) == CGameOptionsMP1::kCL_Gyro ||
            options.GetCursorLock(CGameOptionsMP1::kCS_DualStick) == CGameOptionsMP1::kCL_Both);
  case COptionsScreenMP1::kO_DualStickCameraPitch:
  case COptionsScreenMP1::kO_DualStickJumpPitch:
    return scheme == CGameOptionsMP1::kCS_DualStick &&
           options.GetCameraControl(CGameOptionsMP1::kCS_DualStick) ==
               CGameOptionsMP1::kCC_StickOnly;

  case COptionsScreenMP1::kO_PointerCameraX:
  case COptionsScreenMP1::kO_PointerCameraY:
  case COptionsScreenMP1::kO_PointerCursorX:
  case COptionsScreenMP1::kO_PointerCursorY:
  case COptionsScreenMP1::kO_PointerCursorLock:
  case COptionsScreenMP1::kO_PointerSpringBall:
    return scheme == CGameOptionsMP1::kCS_Pointer;
  case COptionsScreenMP1::kO_PointerResetCursorLock:
    return scheme == CGameOptionsMP1::kCS_Pointer &&
           options.GetCursorLock(CGameOptionsMP1::kCS_Pointer) == CGameOptionsMP1::kCL_Off;

  case COptionsScreenMP1::kO_HybridCameraStick:
  case COptionsScreenMP1::kO_HybridCameraGyroX:
  case COptionsScreenMP1::kO_HybridCameraGyroY:
  case COptionsScreenMP1::kO_HybridCursorLock:
  case COptionsScreenMP1::kO_HybridJumpPitch:
  case COptionsScreenMP1::kO_HybridInvertX:
  case COptionsScreenMP1::kO_HybridSpringBall:
    return scheme == CGameOptionsMP1::kCS_Hybrid;
  case COptionsScreenMP1::kO_HybridCursorGyroX:
  case COptionsScreenMP1::kO_HybridCursorGyroY:
    return scheme == CGameOptionsMP1::kCS_Hybrid &&
           options.GetCursorLock(CGameOptionsMP1::kCS_Hybrid) == CGameOptionsMP1::kCL_Gyro;
  case COptionsScreenMP1::kO_HybridCameraPitch:
    return false;

  case COptionsScreenMP1::kO_ClassicSwapXY:
  case COptionsScreenMP1::kO_ClassicMapButton:
  case COptionsScreenMP1::kO_ClassicInvertX:
  case COptionsScreenMP1::kO_ClassicInvertY:
  case COptionsScreenMP1::kO_ClassicCameraStick:
  case COptionsScreenMP1::kO_ClassicSpringBall:
    return scheme == CGameOptionsMP1::kCS_Classic;
  default:
    return true;
  }
}

[[gnu::noinline]] int get_option(COptionsScreenMP1::EOption option) {
  const CGameOptionsMP1& options = gpGameState->GetGameOptions();
  switch (option) {
  case COptionsScreenMP1::kO_HudOpacity:
    return options.GetHudAlpha();
  case COptionsScreenMP1::kO_HelmetVisibility:
    return options.GetIsHelmetOn();
  case COptionsScreenMP1::kO_HudLag:
    return options.GetIsHudLag();
  case COptionsScreenMP1::kO_EnglishHud:
    return options.GetIsEnglishHud();
  case COptionsScreenMP1::kO_HintSystem:
    return options.GetIsRedundantHintSystem();
  case COptionsScreenMP1::kO_ExtrasAlerts:
    return options.GetIsExtrasAlertsOn();
  case COptionsScreenMP1::kO_ColorblindMode:
    return options.GetColorAssistMode();
  case COptionsScreenMP1::kO_ColorblindStrength:
    return options.GetColorAssistStrength();
  case COptionsScreenMP1::kO_SfxVolume:
    return options.GetSfxVolume();
  case COptionsScreenMP1::kO_MusicVolume:
    return options.GetMusicVolume();
  case COptionsScreenMP1::kO_NarrationMode:
    return options.GetNarrationMode();
  case COptionsScreenMP1::kO_Subtitles:
    return options.GetSubtitleMode();
  case COptionsScreenMP1::kO_ControlScheme:
    return options.GetCurrentControllerScheme();
  case COptionsScreenMP1::kO_SwitchVisorBeam:
    return options.GetIsSwitchVisorBeamControls(options.GetCurrentControllerScheme());
  case COptionsScreenMP1::kO_SwapBeamMissile:
  case COptionsScreenMP1::kO_SwapVisorMissile:
    return options.GetIsSwapBeamMissile(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_DualStickCameraControl:
    return options.GetCameraControl(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_DualStickCursorLock:
    return options.GetCursorLock(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_DualStickCameraPitch:
    return options.GetCameraPitchRecenter(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_DualStickJumpPitch:
    return options.GetIsJumpPitch(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_DualStickInvertX:
    return options.GetIsInvertX(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_DualStickInvertY:
    return options.GetIsInvertY(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_PointerCursorLock:
    return options.GetCursorLock(CGameOptionsMP1::kCS_Pointer);
  case COptionsScreenMP1::kO_PointerResetCursorLock:
    return options.GetIsCursorLockReset(CGameOptionsMP1::kCS_Pointer);
  case COptionsScreenMP1::kO_HybridCursorLock:
    return options.GetCursorLock(CGameOptionsMP1::kCS_Hybrid);
  case COptionsScreenMP1::kO_HybridCameraPitch:
    return options.GetCameraPitchRecenter(CGameOptionsMP1::kCS_Hybrid) - 1; // it can't be off
  case COptionsScreenMP1::kO_HybridJumpPitch:
    return options.GetIsJumpPitch(CGameOptionsMP1::kCS_Hybrid);
  case COptionsScreenMP1::kO_HybridInvertX:
    return options.GetIsInvertX(CGameOptionsMP1::kCS_Hybrid);
  case COptionsScreenMP1::kO_ClassicSwapXY:
    return options.GetIsSwapXY(CGameOptionsMP1::kCS_Classic);
  case COptionsScreenMP1::kO_ClassicMapButton:
    return options.GetLegacyMapButton(CGameOptionsMP1::kCS_Classic);
  case COptionsScreenMP1::kO_ClassicInvertX:
    return options.GetIsInvertX(CGameOptionsMP1::kCS_Classic);
  case COptionsScreenMP1::kO_ClassicInvertY:
    return options.GetIsInvertY(CGameOptionsMP1::kCS_Classic);
  default:
    return 0;
  }
}

[[gnu::noinline]] void set_option(COptionsScreenMP1::EOption option, int value) {
  CGameOptionsMP1& options = gpGameState->GameOptions();
  switch (option) {
  case COptionsScreenMP1::kO_HudOpacity:
    options.SetHudAlpha(value);
    break;
  case COptionsScreenMP1::kO_HelmetVisibility:
    options.SetIsHelmetOn(value > 0);
    break;
  case COptionsScreenMP1::kO_HudLag:
    options.SetIsHudLag(value > 0);
    break;
  case COptionsScreenMP1::kO_EnglishHud:
    options.SetIsEnglishHud(value > 0);
    break;
  case COptionsScreenMP1::kO_HintSystem:
    options.SetIsRedundantHintSystem(value > 0);
    break;
  case COptionsScreenMP1::kO_ExtrasAlerts:
    options.SetIsExtrasAlertsOn(value > 0);
    break;
  case COptionsScreenMP1::kO_ColorblindMode:
    options.SetColorAssistMode(CTrilogyUtilMPT::EColorAssistMode(value));
    break;
  case COptionsScreenMP1::kO_ColorblindStrength:
    options.SetColorAssistStrength(CTrilogyUtilMPT::EColorAssistStrength(value));
    break;
  case COptionsScreenMP1::kO_SfxVolume:
    options.SetSfxVolume(value);
    break;
  case COptionsScreenMP1::kO_MusicVolume:
    options.SetMusicVolume(value);
    break;
  case COptionsScreenMP1::kO_NarrationMode:
    options.SetNarrationMode(CGameOptionsMP1::ENarrationMode(value));
    break;
  case COptionsScreenMP1::kO_Subtitles:
    options.SetSubtitleMode(CGameOptionsMP1::ESubtitleMode(value));
    break;
  case COptionsScreenMP1::kO_ControlScheme:
    options.SetCurrentControllerScheme(CGameOptionsMP1::EControlScheme(value));
    break;
  case COptionsScreenMP1::kO_SwitchVisorBeam:
    options.SetIsSwitchVisorBeamControls(options.GetCurrentControllerScheme(), value > 0);
    break;
  case COptionsScreenMP1::kO_SwapBeamMissile:
  case COptionsScreenMP1::kO_SwapVisorMissile:
    options.SetIsSwapBeamMissile(CGameOptionsMP1::kCS_DualStick, value > 0);
    break;
  case COptionsScreenMP1::kO_DualStickCameraControl:
    options.SetCameraControl(CGameOptionsMP1::kCS_DualStick,
                             CGameOptionsMP1::ECameraControl(value));
    break;
  case COptionsScreenMP1::kO_DualStickCursorLock:
    options.SetCursorLock(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::ECursorLock(value));
    break;
  case COptionsScreenMP1::kO_DualStickCameraPitch:
    options.SetCameraPitchRecenter(CGameOptionsMP1::kCS_DualStick,
                                   CGameOptionsMP1::ECameraPitchRecenter(value));
    break;
  case COptionsScreenMP1::kO_DualStickJumpPitch:
    options.SetIsJumpPitch(CGameOptionsMP1::kCS_DualStick, value > 0);
    break;
  case COptionsScreenMP1::kO_DualStickInvertX:
    options.SetIsInvertX(CGameOptionsMP1::kCS_DualStick, value > 0);
    break;
  case COptionsScreenMP1::kO_DualStickInvertY:
    options.SetIsInvertY(CGameOptionsMP1::kCS_DualStick, value > 0);
    break;
  case COptionsScreenMP1::kO_PointerCursorLock:
    options.SetCursorLock(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::ECursorLock(value));
    break;
  case COptionsScreenMP1::kO_PointerResetCursorLock:
    options.SetIsCursorLockReset(CGameOptionsMP1::kCS_Pointer, value > 0);
    break;
  case COptionsScreenMP1::kO_HybridCursorLock:
    options.SetCursorLock(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::ECursorLock(value));
    break;
  case COptionsScreenMP1::kO_HybridCameraPitch:
    options.SetCameraPitchRecenter(CGameOptionsMP1::kCS_Hybrid,
                                   CGameOptionsMP1::ECameraPitchRecenter(value + 1));
    break;
  case COptionsScreenMP1::kO_HybridJumpPitch:
    options.SetIsJumpPitch(CGameOptionsMP1::kCS_Hybrid, value > 0);
    break;
  case COptionsScreenMP1::kO_HybridInvertX:
    options.SetIsInvertX(CGameOptionsMP1::kCS_Hybrid, value > 0);
    break;
  case COptionsScreenMP1::kO_ClassicSwapXY:
    options.SetIsSwapXY(CGameOptionsMP1::kCS_Classic, value > 0);
    break;
  case COptionsScreenMP1::kO_ClassicMapButton:
    options.SetLegacyMapButton(CGameOptionsMP1::kCS_Classic,
                               CGameOptionsMP1::ELegacyMapButton(value));
    break;
  case COptionsScreenMP1::kO_ClassicInvertX:
    options.SetIsInvertX(CGameOptionsMP1::kCS_Classic, value > 0);
    break;
  case COptionsScreenMP1::kO_ClassicInvertY:
    options.SetIsInvertY(CGameOptionsMP1::kCS_Classic, value > 0);
    break;
  default:
    break;
  }
}

// How sensitive what the option sets is.
inline float get_slider_value(COptionsScreenMP1::EOption option) {
  const CGameOptionsMP1& options = gpGameState->GetGameOptions();
  switch (option) {
  case COptionsScreenMP1::kO_DualStickCameraStickX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraStick)
        .GetX();
  case COptionsScreenMP1::kO_DualStickCameraStickY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraStick)
        .GetY();
  case COptionsScreenMP1::kO_DualStickCameraGyroX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraGyro)
        .GetX();
  case COptionsScreenMP1::kO_DualStickCameraGyroY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraGyro)
        .GetY();
  case COptionsScreenMP1::kO_DualStickCursorStickX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorStick)
        .GetX();
  case COptionsScreenMP1::kO_DualStickCursorStickY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorStick)
        .GetY();
  case COptionsScreenMP1::kO_DualStickCursorGyroX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorGyro)
        .GetX();
  case COptionsScreenMP1::kO_DualStickCursorGyroY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorGyro)
        .GetY();
  case COptionsScreenMP1::kO_DualStickSpringBall:
    return options.GetSpringBallSensitivity(CGameOptionsMP1::kCS_DualStick);
  case COptionsScreenMP1::kO_PointerCameraX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CameraStick)
        .GetX();
  case COptionsScreenMP1::kO_PointerCameraY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CameraStick)
        .GetY();
  case COptionsScreenMP1::kO_PointerCursorX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CursorStick)
        .GetX();
  case COptionsScreenMP1::kO_PointerCursorY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CursorStick)
        .GetY();
  case COptionsScreenMP1::kO_PointerSpringBall:
    return options.GetSpringBallSensitivity(CGameOptionsMP1::kCS_Pointer);
  case COptionsScreenMP1::kO_HybridCameraStick:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CameraStick)
        .GetX();
  case COptionsScreenMP1::kO_HybridCameraGyroX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CameraGyro)
        .GetX();
  case COptionsScreenMP1::kO_HybridCameraGyroY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CameraGyro)
        .GetY();
  case COptionsScreenMP1::kO_HybridCursorGyroX:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CursorGyro)
        .GetX();
  case COptionsScreenMP1::kO_HybridCursorGyroY:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CursorGyro)
        .GetY();
  case COptionsScreenMP1::kO_HybridSpringBall:
    return options.GetSpringBallSensitivity(CGameOptionsMP1::kCS_Hybrid);
  case COptionsScreenMP1::kO_ClassicCameraStick:
    return options
        .GetControlSensitivity(CGameOptionsMP1::kCS_Classic, CGameOptionsMP1::kST_CameraStick)
        .GetX();
  case COptionsScreenMP1::kO_ClassicSpringBall:
    return options.GetSpringBallSensitivity(CGameOptionsMP1::kCS_Classic);
  default:
    return static_cast< float >(get_option(option));
  }
}

inline void set_slider_value(COptionsScreenMP1::EOption option, float value) {
  CGameOptionsMP1& options = gpGameState->GameOptions();
  switch (option) {
  case COptionsScreenMP1::kO_DualStickCameraStickX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraStick,
                                  0, value);
    break;
  case COptionsScreenMP1::kO_DualStickCameraStickY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraStick,
                                  1, value);
    break;
  case COptionsScreenMP1::kO_DualStickCameraGyroX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraGyro,
                                  0, value);
    break;
  case COptionsScreenMP1::kO_DualStickCameraGyroY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CameraGyro,
                                  1, value);
    break;
  case COptionsScreenMP1::kO_DualStickCursorStickX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorStick,
                                  0, value);
    break;
  case COptionsScreenMP1::kO_DualStickCursorStickY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorStick,
                                  1, value);
    break;
  case COptionsScreenMP1::kO_DualStickCursorGyroX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorGyro,
                                  0, value);
    break;
  case COptionsScreenMP1::kO_DualStickCursorGyroY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_DualStick, CGameOptionsMP1::kST_CursorGyro,
                                  1, value);
    break;
  case COptionsScreenMP1::kO_DualStickSpringBall:
    options.SetSpringBallSensitivity(CGameOptionsMP1::kCS_DualStick, value);
    break;
  case COptionsScreenMP1::kO_PointerCameraX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CameraStick, 0,
                                  value);
    break;
  case COptionsScreenMP1::kO_PointerCameraY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CameraStick, 1,
                                  value);
    break;
  case COptionsScreenMP1::kO_PointerCursorX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CursorStick, 0,
                                  value);
    break;
  case COptionsScreenMP1::kO_PointerCursorY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Pointer, CGameOptionsMP1::kST_CursorStick, 1,
                                  value);
    break;
  case COptionsScreenMP1::kO_PointerSpringBall:
    options.SetSpringBallSensitivity(CGameOptionsMP1::kCS_Pointer, value);
    break;
  case COptionsScreenMP1::kO_HybridCameraStick:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CameraStick, 0,
                                  value);
    break;
  case COptionsScreenMP1::kO_HybridCameraGyroX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CameraGyro, 0,
                                  value);
    break;
  case COptionsScreenMP1::kO_HybridCameraGyroY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CameraGyro, 1,
                                  value);
    break;
  case COptionsScreenMP1::kO_HybridCursorGyroX:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CursorGyro, 0,
                                  value);
    break;
  case COptionsScreenMP1::kO_HybridCursorGyroY:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Hybrid, CGameOptionsMP1::kST_CursorGyro, 1,
                                  value);
    break;
  case COptionsScreenMP1::kO_HybridSpringBall:
    options.SetSpringBallSensitivity(CGameOptionsMP1::kCS_Hybrid, value);
    break;
  case COptionsScreenMP1::kO_ClassicCameraStick:
    options.SetControlSensitivity(CGameOptionsMP1::kCS_Classic, CGameOptionsMP1::kST_CameraStick, 0,
                                  value);
    break;
  case COptionsScreenMP1::kO_ClassicSpringBall:
    options.SetSpringBallSensitivity(CGameOptionsMP1::kCS_Classic, value);
    break;
  default:
    set_option(option, int(value));
    break;
  }
}

template < int N > inline const char* pick(const char* const (&texts)[N], int value) {
  return uint(value) < uint(N) ? texts[value] : "";
}

[[gnu::noinline]] const char* get_tool_tip(COptionsScreenMP1::EOption option, int value) {
  static const char* const skHelmetVisibility[] = {"HelmetVisibilityTooltip0",
                                                   "HelmetVisibilityTooltip1"};
  static const char* const skHudLag[] = {"HudLagTooltip0", "HudLagTooltip1"};
  static const char* const skHudEnglish[] = {"HudEnglishTooltip0", "HudEnglishTooltip1"};
  static const char* const skHintSystem[] = {"HintSystemTooltip0", "HintSystemTooltip1"};
  static const char* const skExtrasAlerts[] = {"ExtrasAlertsTooltip0", "ExtrasAlertsTooltip1"};
  static const char* const skColorblindMode[] = {"ColorblindModeTooltip0", "ColorblindModeTooltip1",
                                                 "ColorblindModeTooltip2",
                                                 "ColorblindModeTooltip3"};
  static const char* const skColorblindStrength[] = {
      "ColorblindStrengthTooltip0", "ColorblindStrengthTooltip1", "ColorblindStrengthTooltip2"};
  static const char* const skNarrationMode[] = {"NarrationModeTooltip0", "NarrationModeTooltip1",
                                                "NarrationModeTooltip2"};
  static const char* const skSubtitles[] = {"SubtitlesTooltip0", "SubtitlesTooltip1"};
  static const char* const skControlScheme[] = {"ControlSchemeTooltip0", "ControlSchemeTooltip1",
                                                "ControlSchemeTooltip2", "ControlSchemeTooltip3"};
  static const char* const skCameraControl[] = {"CameraControlTooltip0", "CameraControlTooltip1"};
  static const char* const skLockOnCursor[] = {"LockOnCursorTooltip0", "LockOnCursorTooltip1",
                                               "LockOnCursorTooltip2", "LockOnCursorTooltip3"};
  static const char* const skCameraPitch[] = {"CameraPitchTooltip0", "CameraPitchTooltip1",
                                              "CameraPitchTooltip2"};
  static const char* const skRightStickInvertX[] = {"RStickInvertXTooltip0",
                                                    "RStickInvertXTooltip1"};
  static const char* const skRightStickInvertY[] = {"RStickInvertYTooltip0",
                                                    "RStickInvertYTooltip1"};
  static const char* const skResetCursor[] = {"ResetCursorTooltip0", "ResetCursorTooltip1"};
  static const char* const skLockOnCursorGyro[] = {"LockOnCursorTooltip0", "LockOnCursorTooltip1"};
  static const char* const skHybridCameraPitch[] = {"CameraPitchTooltip1", "CameraPitchTooltip2"};
  static const char* const skJumpPitch[] = {"JumpPitchTooltip0", "JumpPitchTooltip1"};
  static const char* const skLeftStickInvertX[] = {"LStickInvertXTooltip0",
                                                   "LStickInvertXTooltip1"};
  static const char* const skLeftStickInvertY[] = {"LStickInvertYTooltip0",
                                                   "LStickInvertYTooltip1"};

  switch (option) {
  case COptionsScreenMP1::kO_HudOpacity:
    return "VisorOpacityTooltip";
  case COptionsScreenMP1::kO_HelmetVisibility:
    return pick(skHelmetVisibility, value);
  case COptionsScreenMP1::kO_HudLag:
    return pick(skHudLag, value);
  case COptionsScreenMP1::kO_EnglishHud:
    return pick(skHudEnglish, value);
  case COptionsScreenMP1::kO_HintSystem:
    return pick(skHintSystem, value);
  case COptionsScreenMP1::kO_ExtrasAlerts:
    return pick(skExtrasAlerts, value);
  case COptionsScreenMP1::kO_ColorblindMode:
    return pick(skColorblindMode, value);
  case COptionsScreenMP1::kO_ColorblindStrength:
    return pick(skColorblindStrength, value);
  case COptionsScreenMP1::kO_SfxVolume:
    return "SFXVolumeTooltip";
  case COptionsScreenMP1::kO_MusicVolume:
    return "MusicVolumeTooltip";
  case COptionsScreenMP1::kO_NarrationMode:
    return pick(skNarrationMode, value);
  case COptionsScreenMP1::kO_Subtitles:
    return pick(skSubtitles, value);
  case COptionsScreenMP1::kO_ControlScheme:
    return pick(skControlScheme, value);
  case COptionsScreenMP1::kO_SwitchVisorBeam:
    return "SwapBeamVisorTooltip";
  case COptionsScreenMP1::kO_SwapBeamMissile:
    return "SwapBeamMissileTooltip";
  case COptionsScreenMP1::kO_SwapVisorMissile:
    return "SwapVisorMissileTooltip";
  case COptionsScreenMP1::kO_DualStickCameraControl:
    return pick(skCameraControl, value);
  case COptionsScreenMP1::kO_DualStickCameraStickX:
    return "CameraStickSensitivityXTooltip";
  case COptionsScreenMP1::kO_DualStickCameraStickY:
    return "CameraStickSensitivityYTooltip";
  case COptionsScreenMP1::kO_DualStickCameraGyroX:
  case COptionsScreenMP1::kO_HybridCameraGyroX:
    return "CameraGyroSensitivityXTooltip";
  case COptionsScreenMP1::kO_DualStickCameraGyroY:
  case COptionsScreenMP1::kO_HybridCameraGyroY:
    return "CameraGyroSensitivityYTooltip";
  case COptionsScreenMP1::kO_DualStickCursorLock:
    return pick(skLockOnCursor, value);
  case COptionsScreenMP1::kO_DualStickCursorStickX:
    return "CursorStickSensitivityXTooltip";
  case COptionsScreenMP1::kO_DualStickCursorStickY:
    return "CursorStickSensitivityYTooltip";
  case COptionsScreenMP1::kO_DualStickCursorGyroX:
  case COptionsScreenMP1::kO_HybridCursorGyroX:
    return "CursorGyroSensitivityXTooltip";
  case COptionsScreenMP1::kO_DualStickCursorGyroY:
  case COptionsScreenMP1::kO_HybridCursorGyroY:
    return "CursorGyroSensitivityYTooltip";
  case COptionsScreenMP1::kO_DualStickCameraPitch:
    return pick(skCameraPitch, value);
  case COptionsScreenMP1::kO_DualStickJumpPitch:
  case COptionsScreenMP1::kO_HybridJumpPitch:
    return pick(skJumpPitch, value);
  case COptionsScreenMP1::kO_DualStickInvertX:
    return pick(skRightStickInvertX, value);
  case COptionsScreenMP1::kO_DualStickInvertY:
    return pick(skRightStickInvertY, value);
  case COptionsScreenMP1::kO_DualStickSpringBall:
  case COptionsScreenMP1::kO_PointerSpringBall:
  case COptionsScreenMP1::kO_HybridSpringBall:
  case COptionsScreenMP1::kO_ClassicSpringBall:
    return "SpringBallSensitivityTooltip";
  case COptionsScreenMP1::kO_PointerCameraX:
    return "CameraSensitivityXTooltip";
  case COptionsScreenMP1::kO_PointerCameraY:
    return "CameraSensitivityYTooltip";
  case COptionsScreenMP1::kO_PointerCursorX:
    return "CursorSensitivityXTooltip";
  case COptionsScreenMP1::kO_PointerCursorY:
    return "CursorSensitivityYTooltip";
  case COptionsScreenMP1::kO_PointerCursorLock:
  case COptionsScreenMP1::kO_HybridCursorLock:
    return pick(skLockOnCursorGyro, value);
  case COptionsScreenMP1::kO_PointerResetCursorLock:
    return pick(skResetCursor, value);
  case COptionsScreenMP1::kO_HybridCameraStick:
  case COptionsScreenMP1::kO_ClassicCameraStick:
    return "CameraStickSensitivityTooltip";
  case COptionsScreenMP1::kO_HybridCameraPitch:
    return pick(skHybridCameraPitch, value);
  case COptionsScreenMP1::kO_HybridInvertX:
  case COptionsScreenMP1::kO_ClassicInvertX:
    return pick(skLeftStickInvertX, value);
  case COptionsScreenMP1::kO_ClassicSwapXY:
    return "SwapXYInputsTooltip";
  case COptionsScreenMP1::kO_ClassicMapButton:
    return "LegacyMapTooltip";
  case COptionsScreenMP1::kO_ClassicInvertY:
    return pick(skLeftStickInvertY, value);
  case COptionsScreenMP1::kO_RestoreDefaults:
    return "Blank";
  default:
    return "";
  }
}

// The row of the menu counts only what is shown; the last option, which restores the defaults,
// always is.
inline int get_option_index(int category, int selection) {
  static const COptionsScreenMP1::EOption skFirstOptions[] = {COptionsScreenMP1::kO_ControlScheme,
                                                              COptionsScreenMP1::kO_HudOpacity,
                                                              COptionsScreenMP1::kO_SfxVolume};
  static const COptionsScreenMP1::EOption skLastOptions[] = {
      COptionsScreenMP1::kO_ClassicSpringBall, COptionsScreenMP1::kO_ColorblindStrength,
      COptionsScreenMP1::kO_Subtitles};
  static const int skRestoreDefaults[] = {42, 8, 4};
  if (uint(category) >= uint(skNumOptionCategories)) {
    return selection;
  }
  const CGameOptionsMP1& options = gpGameState->GetGameOptions();
  const int first = skFirstOptions[category];
  for (int option = first; option <= skLastOptions[category]; ++option) {
    if (is_shown(options, COptionsScreenMP1::EOption(option)) && selection-- < 1) {
      return option - first;
    }
  }
  return skRestoreDefaults[category];
}

typedef rstl::reserved_vector< CMessageTableManager::STextParam, 5 > TTextParams;

inline void add_text(TTextParams& params, const char* id) {
  CMessageTableManager::STextParam param;
  param.mText = CStringTableMPT::GetString(id);
  params.push_back(param);
}

inline void set_text(CGuiTextPane* pane, const char* id) {
  pane->TextSupport().SetTextByStringId(id, false, CGuiTextSupport::kFR_No);
}

inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 127, 64, true, 127, false, 0);
}

inline bool is_pressed(const CStateManager& mgr, const CFinalInput& input,
                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

const NControlCommands::ECommand skToggleDiagram = NControlCommands::ECommand(0x7d);
const float skDiagramSpeed = 3.f;
const float skSmallDiagramAlpha = 0.3f;

} // namespace

COptionsScreenMP1::COptionsScreenMP1(const CPauseScreenManagerMP1* manager,
                                     const CStateManager& mgr, CGuiFrame& frame)
: CPauseScreenMP1(manager, mgr, frame)
, mConsole(NEW COptionsConsoleMP1())
, mSliderSound(CAudioHandle::NullHandle())
, mOptionAlpha(0.f)
, mDiagramState(kDS_Hidden)
, mDiagramAlpha(0.f)
, mDiagramZoom(0.f)
, mDiagramTextAlpha(1.f)
, mBaseWidgetDiagramTitle(nullptr)
, mBaseWidgetDiagramText(nullptr)
, mTextPaneDiagramTitle(nullptr)
, mTextPaneControlsType(nullptr)
, mTextPaneToggleMode(nullptr)
, mTextPaneZL(nullptr)
, mTextPaneL(nullptr)
, mTextPaneMinus(nullptr)
, mTextPaneLeftStick(nullptr)
, mTextPaneDPadRight(nullptr)
, mTextPaneDPadUp(nullptr)
, mTextPaneDPadLeft(nullptr)
, mTextPaneDPadDown(nullptr)
, mTextPaneLeftGyro(nullptr)
, mTextPaneZR(nullptr)
, mTextPaneR(nullptr)
, mTextPanePlus(nullptr)
, mTextPaneX(nullptr)
, mTextPaneA(nullptr)
, mTextPaneB(nullptr)
, mTextPaneY(nullptr)
, mTextPaneRightStick(nullptr)
, mTextPaneRightGyro(nullptr)
, mGroupColorAssistMode(nullptr)
, mGroupColorAssistStrength(nullptr)
, mTextPaneToolTip(nullptr)
, mNextToolTip(nullptr)
, mToolTipDelay(0.f)
, mMorphballDiagram(false)
, mOptionsVisible(false)
, mDefaultsRestored(false) {}

COptionsScreenMP1::~COptionsScreenMP1() {
  RightMenuScrollResetSoResetChozoIcons();
  mSliderSound.Stop();
  mGroupColorAssistMode->SetIsVisible(false);
  mGroupColorAssistStrength->SetIsVisible(false);
  mTextPaneToolTip->SetVisibility(false, NGuiUtils::kTM_Children);
}

void COptionsScreenMP1::BeginTransitionOut() { mTransitionState = kTS_Out; }

bool COptionsScreenMP1::IsStateTransitioning() const {
  return mDiagramZoom > 0.f || mQuitGame.get() != nullptr || mRestoreDefaults.get() != nullptr ||
         mTransitionState == kTS_Changing;
}

void COptionsScreenMP1::ProcessControllerInput(const CFinalInput& input) {
  if (CYesNoMenu* const menu = GetActiveMenu()) {
    menu->ProcessControllerInput(mStateManager, input);
    return;
  }

  if (mDiagramState < kDS_ZoomingIn) {
    if (mDiagramState == kDS_Small && is_pressed(mStateManager, input, skToggleDiagram)) {
      play_sound(NMP1AudioSounds::SFXui_x_invzoom_00_oneshot);
      InitializeDiagramText();
      mDiagramState = kDS_ZoomingIn;
    }
    CPauseScreenMP1::ProcessControllerInput(input);
    const int category = mTableGroupLeftLog->GetUserSelection();
    ProcessDefaultSelectionControllerInput(input, category,
                                           get_option_index(category, mRightSelection), false);
    const bool accept = is_pressed(mStateManager, input, NControlCommands::kC_MenuAccept);
    if (mTableGroupLeftLog->GetUserSelection() == kOC_QuitGame && accept &&
        !mManager->GetIsInTransition()) {
      play_sound(NMP1AudioSounds::SFXui_x_invchoos_00_oneshot);
      mQuitGame.reset(NEW CYesNoMenu(CYesNoMenu::kM_QuitGame));
    }
  } else if (mDiagramState == kDS_Large) {
    const bool toggle = is_pressed(mStateManager, input, skToggleDiagram);
    const bool cancel = is_pressed(mStateManager, input, NControlCommands::kC_MenuCancel);
    if (toggle) {
      play_sound(NMP1AudioSounds::SFXui_x_invscrol_00_oneshot);
      mDiagramState = kDS_TextFadingOut;
    } else if (cancel) {
      play_sound(NMP1AudioSounds::SFXui_x_invzoom_01_oneshot);
      mDiagramState = kDS_ZoomingOut;
      mMorphballDiagram = false;
    }
  }
}

void COptionsScreenMP1::InitializeDiagramText() {
  if (mMorphballDiagram) {
    InitializeMorphballDiagramText();
  } else {
    InitializeFPSDiagramText();
  }
}

void COptionsScreenMP1::ProcessDefaultSelectionControllerInput(const CFinalInput& input,
                                                               int category, int option,
                                                               bool startSounds) {
  if (category == kOC_QuitGame ||
      skOptionCategories[category].mOptions[option].mOption != kO_RestoreDefaults ||
      mManager->GetIsInTransition() ||
      !is_pressed(mStateManager, input, NControlCommands::kC_MenuAccept)) {
    return;
  }
  if (startSounds) {
    play_sound(NMP1AudioSounds::SFXui_x_start_00_oneshot);
    play_sound(NMP1AudioSounds::SFXui_x_start_00r_oneshot);
  } else {
    play_sound(NMP1AudioSounds::SFXui_x_invchoos_00_oneshot);
  }
  mRestoreDefaults.reset(NEW CYesNoMenu(CYesNoMenu::kM_RestoreDefaults));
  mTextPaneBody->SetVisibility(false, NGuiUtils::kTM_Children);
}

void COptionsScreenMP1::Touch() {
  if (mConsole.get() != nullptr) {
    mConsole->Touch(mStateManager.SceneManager()->GetMasterScene());
  }
  if (mQuitGame.get() != nullptr) {
    mQuitGame->Touch(mStateManager);
  }
  if (mRestoreDefaults.get() != nullptr) {
    mRestoreDefaults->Touch(mStateManager);
  }
}

void COptionsScreenMP1::Update(CRandom16& random, float dt, CArchitectureQueue& queue) {
  CPauseScreenMP1::Update(random, dt, queue);

  if (mDefaultsRestored) {
    // Another number of options may be shown now, but the selection stays on the last one.
    int selection = 0;
    const int category = mTableGroupLeftLog->GetUserSelection();
    if (category != kOC_QuitGame) {
      const SOptionCategory& options = skOptionCategories[category];
      int count = 0;
      for (int i = 0; i < options.mCount; ++i) {
        if (options.mOptions[i].mOption == kO_RestoreDefaults) {
          selection = count;
          break;
        }
        if (is_shown(gpGameState->GetGameOptions(), options.mOptions[i].mOption)) {
          ++count;
        }
      }
    }
    mRightSelection = selection;
    mFirstViewRightSelection = rstl::max_val(selection, skViewRows - 1) - (skViewRows - 1);
    RightMenuSelectionChanged(0, 0);
    mDefaultsRestored = false;
  }

  if (mNextToolTip != nullptr) {
    mToolTipDelay = CMath::NeonMax(mToolTipDelay - dt, 0.f);
    if (__builtin_fabsf(mToolTipDelay) < 1e-05f) {
      mTextPaneToolTip->TextSupport().SetTextByStringId(mNextToolTip, false,
                                                        CGuiTextSupport::kFR_Yes);
      mNextToolTip = nullptr;
    }
  }

  const bool sliding = mSliderGroup->GetState() != CGuiSliderGroup::kS_None;
  if (sliding != !(mSliderSound == CAudioHandle::NullHandle())) {
    if (sliding) {
      mSliderSound = NMP1AudioUtils::CSfxManager::SfxStart(
          NMP1AudioSounds::SFXui_x_invslide_lp_00_looped, 127, 64, true, 127, true, 0);
    } else {
      mSliderSound.Stop();
      mSliderSound = CAudioHandle::NullHandle();
    }
  }

  if (mOptionsVisible) {
    mOptionAlpha = CMath::NeonMin(dt * 4.f + mOptionAlpha, 1.f);
  } else {
    mOptionAlpha = CMath::NeonMax(mOptionAlpha - dt * 4.f, 0.f);
  }
  if (__builtin_fabsf(mOptionAlpha) < 1e-05f) {
    DeactivateOptionController();
  }
  const CColor4f optionColor(1.f, 1.f, 1.f, mOptionAlpha);
  mSliderGroup->SetColor(optionColor);
  mTableGroupDouble->SetColor(optionColor);
  mTableGroupTriple->SetColor(optionColor);
  mTableGroupQuadruple->SetColor(optionColor);
  mTextPaneBody->SetColor(optionColor);

  UpdateQuitScreen(dt, queue);
  UpdateRestoreDefaultsScreen(dt);
  if (mConsole.get() != nullptr && __builtin_fabsf(mLightingChangeCooldown) < 1e-05f) {
    mConsole->Update(dt);
  }

  switch (mDiagramState) {
  case kDS_FadingIn:
    mDiagramAlpha = CMath::NeonMin(dt * skDiagramSpeed + mDiagramAlpha, skSmallDiagramAlpha);
    if (mDiagramAlpha == skSmallDiagramAlpha) {
      mDiagramState = kDS_Small;
    }
    break;
  case kDS_FadingOut:
    mDiagramAlpha = CMath::NeonMax(mDiagramAlpha - dt * skDiagramSpeed, 0.f);
    if (mDiagramAlpha == 0.f) {
      mDiagramState = kDS_Hidden;
    }
    break;
  case kDS_ZoomingIn:
    mDiagramZoom = CMath::NeonMin(dt * skDiagramSpeed + mDiagramZoom, 1.f);
    mDiagramAlpha = mDiagramZoom * (1.f - skSmallDiagramAlpha) + skSmallDiagramAlpha;
    if (mDiagramZoom == 1.f) {
      mDiagramState = kDS_Large;
    }
    break;
  case kDS_ZoomingOut:
    mDiagramZoom = CMath::NeonMax(mDiagramZoom - dt * skDiagramSpeed, 0.f);
    mDiagramAlpha = mDiagramZoom * (1.f - skSmallDiagramAlpha) + skSmallDiagramAlpha;
    if (mDiagramZoom == 0.f) {
      mDiagramState = kDS_Small;
    }
    break;
  case kDS_TextFadingOut:
    mDiagramTextAlpha = CMath::NeonMax(mDiagramTextAlpha - dt * skDiagramSpeed, 0.f);
    if (mDiagramTextAlpha == 0.f) {
      mMorphballDiagram = !mMorphballDiagram;
      InitializeDiagramText();
      mDiagramState = kDS_TextFadingIn;
    }
    break;
  case kDS_TextFadingIn:
    mDiagramTextAlpha = CMath::NeonMin(dt * skDiagramSpeed + mDiagramTextAlpha, 1.f);
    if (mDiagramTextAlpha == 1.f) {
      mDiagramState = kDS_Large;
    }
    break;
  default:
    break;
  }

  mBaseWidgetControllerDiagram->SetVisibility(mDiagramState != kDS_Hidden, NGuiUtils::kTM_Children);
  mBaseWidgetControllerDiagram->SetColor(CColor4f(1.f, 1.f, 1.f, mDiagramAlpha));
  const bool showTexts = mDiagramState >= kDS_ZoomingIn;
  mBaseWidgetDiagramTitle->SetVisibility(showTexts, NGuiUtils::kTM_Children);
  mBaseWidgetDiagramTitle->SetColor(CColor4f(1.f, 1.f, 1.f, mDiagramZoom));
  mBaseWidgetDiagramText->SetColor(CColor4f(1.f, 1.f, 1.f, mDiagramTextAlpha));
  const bool showButton = mDiagramState != kDS_Hidden && mDiagramState != kDS_Large;
  mBaseWidgetYIcon->SetVisibility(showButton, NGuiUtils::kTM_Children);
  const float buttonAlpha = showButton ? CMath::NeonMax(1.f - mDiagramZoom, 0.f) : 0.f;
  mBaseWidgetYIcon->SetColor(CColor4f(1.f, 1.f, 1.f, buttonAlpha));
  mTextPaneToolTip->SetColor(CColor4f(1.f, 1.f, 1.f, showTexts ? buttonAlpha : mOptionAlpha));
}

void COptionsScreenMP1::DeactivateOptionController() {
  mSliderGroup->SetIsActive(false);
  mSliderGroup->SetVisibility(false, NGuiUtils::kTM_Children);
  mTableGroupDouble->SetIsVisible(false);
  mTableGroupDouble->SetIsActive(false);
  mTableGroupTriple->SetIsActive(false);
  mTableGroupTriple->SetIsVisible(false);
  mTableGroupQuadruple->SetIsActive(false);
  mTableGroupQuadruple->SetIsVisible(false);
  mTextPaneBody->SetVisibility(false, NGuiUtils::kTM_Children);
}

void COptionsScreenMP1::UpdateQuitScreen(float dt, CArchitectureQueue& queue) {
  if (mQuitGame.get() == nullptr) {
    return;
  }
  switch (mQuitGame->Update(dt)) {
  case CYesNoMenu::kR_No:
    mQuitGame.reset(nullptr);
    break;
  case CYesNoMenu::kR_Yes:
    queue.Push(NArchMsg::CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType(3)));
    break;
  default:
    break;
  }
}

void COptionsScreenMP1::UpdateRestoreDefaultsScreen(float dt) {
  if (mRestoreDefaults.get() == nullptr) {
    return;
  }
  switch (mRestoreDefaults->Update(dt)) {
  case CYesNoMenu::kR_No:
    InitializeOptionController();
    mRestoreDefaults.reset(nullptr);
    break;
  case CYesNoMenu::kR_Yes: {
    CGameOptionsMP1& options = gpGameState->GameOptions();
    switch (mTableGroupLeftLog->GetUserSelection()) {
    case kOC_Controls:
      options.RestoreControlDefaults();
      break;
    case kOC_Display:
      options.RestoreDisplayDefaults();
      break;
    case kOC_Sound:
      options.RestoreSoundDefaults();
      break;
    default:
      break;
    }
    options.ApplyOptions();
    mDefaultsRestored = true;
    mRestoreDefaults.reset(nullptr);
    break;
  }
  default:
    break;
  }
}

void COptionsScreenMP1::PreRender() {
  CPauseScreenMP1::PreRender();
  if (mConsole.get() != nullptr) {
    mConsole->PreRender();
  }
}

void COptionsScreenMP1::Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState,
                             float transition, float frameAlpha, float outOfHelmet) const {
  CPauseScreenMP1::Draw(state, gameState, transition, frameAlpha, outOfHelmet);
  if (!mReady) {
    return;
  }
  if (mConsole.get() != nullptr) {
    if (const CGuiCamera* const camera = mFrame.GetFrameCamera()) {
      state.SetPauseScreenModelTransformData(camera->GetProjectionState(),
                                             camera->GetViewToWorldTransform());
    }
    mConsole->Draw(gameState, (1.f - mOptionAlpha) * transition);
  }
  if (const CYesNoMenu* const menu = GetActiveMenu()) {
    menu->Draw(state);
  }
}

bool COptionsScreenMP1::TryFinishLoad() { return true; }

void COptionsScreenMP1::InitializeFrameScreenSpecific(CStateManager& mgr) {
  mTextPanePercent->SetColor(CColor4f(0.f, 0.f, 0.f, 0.f));
  for (int i = 0; i < int(sizeof(skOptionCategories) / sizeof(skOptionCategories[0])); ++i) {
    set_text(mTextPaneCategories[i], skOptionCategories[i].mName);
  }
  set_text(mTextPaneTitle, TEXT_ID("OptionsTitle"));
  set_text(mTextPaneYText, "ViewControls");
  mTableGroupLeftLog->GetWorkerWidget(4)->SetIsEnabled(false);
  mTextPaneBody->TextSupport().SetJustification(NGuiUtils::kJH_Center);
  mTextPaneBody->TextSupport().SetVerticalJustification(NGuiUtils::kJV_Center);
  mTextPaneBody->SetVisibility(false, NGuiUtils::kTM_Children);
  set_text(static_cast< CGuiTextPane* >(mTableGroupDouble->GetWorkerWidget(0)), TEXT_ID("Off"));
  set_text(static_cast< CGuiTextPane* >(mTableGroupDouble->GetWorkerWidget(1)), TEXT_ID("On"));

  mSliderGroup->SetSelectionChangedCallback(TFunctorR< void, CGuiSliderGroup* const, const float >(
      this, &COptionsScreenMP1::OnSliderSelectionChange));
  mTableGroupDouble->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >(
          this, &COptionsScreenMP1::OnOptionsMenuSelectionChange));
  mTableGroupTriple->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >(
          this, &COptionsScreenMP1::OnOptionsMenuSelectionChange));
  mTableGroupQuadruple->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >(
          this, &COptionsScreenMP1::OnOptionsMenuSelectionChange));

  mBaseWidgetDiagramTitle = mFrame.FindWidget("basewidget_diagramtitle");
  mBaseWidgetDiagramText = mFrame.FindWidget("basewidget_diagramtext");
  mTextPaneDiagramTitle = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_diagramtitle"));
  mTextPaneControlsType = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_controlstype"));
  mTextPaneToggleMode = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_togglemode"));
  mTextPaneZL = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_ZL"));
  mTextPaneL = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_L"));
  mTextPaneMinus = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_minus"));
  mTextPaneLeftStick = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_leftstick"));
  mTextPaneDPadRight = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_dpadright"));
  mTextPaneDPadUp = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_dpadup"));
  mTextPaneDPadLeft = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_dpadleft"));
  mTextPaneDPadDown = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_dpaddown"));
  mTextPaneLeftGyro = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_leftgyro"));
  mTextPaneZR = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_ZR"));
  mTextPaneR = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_R"));
  mTextPanePlus = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_plus"));
  mTextPaneX = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_X"));
  mTextPaneA = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_A"));
  mTextPaneB = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_B"));
  mTextPaneY = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_Y"));
  mTextPaneRightStick = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_rightstick"));
  mTextPaneRightGyro = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_rightgyro"));
  mGroupColorAssistMode = static_cast< CGuiGroup* >(mFrame.FindWidget("group_colorassistmode"));
  mGroupColorAssistStrength =
      static_cast< CGuiGroup* >(mFrame.FindWidget("group_colorassiststrength"));
  mTextPaneToolTip = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_tooltip"));
  mTextPaneToolTip->SetVisibility(true, NGuiUtils::kTM_Children);
  mMorphballDiagram = false;

  // The name is a guess: which lights the room of the pause screen has.
  static const CDataEnumValue skOptionsLights(
      NCOMPILE_TIME_CRC32::crc32guid("a350fc0d-211d-44da-8b02-a6c7892e8718"));
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::EUIProxyEvent(13);
  event.mFilter.mValue = skOptionsLights;
  mgr.EmitUIProxyEvent(event);
  StartLightingChangeCooldown();
}

void COptionsScreenMP1::OnSliderSelectionChange(CGuiSliderGroup* const slider, const float value) {
  if (mFocusMenu != kFM_RightMenu) {
    return;
  }
  const int category = mTableGroupLeftLog->GetUserSelection();
  const int index = get_option_index(category, mRightSelection);
  if (index >= skOptionCategories[category].mCount) {
    return;
  }
  const SOption& option = skOptionCategories[category].mOptions[index];
  if (option.mType == kOT_Slider) {
    set_slider_value(option.mOption, slider->GetCurVal());
  }
}

void COptionsScreenMP1::OnOptionsMenuSelectionChange(CGuiTableGroup* const table,
                                                     const int oldSelection) {
  if (mFocusMenu != kFM_RightMenu) {
    return;
  }
  const int category = mTableGroupLeftLog->GetUserSelection();
  const int index = get_option_index(category, mRightSelection);
  if (index >= skOptionCategories[category].mCount) {
    return;
  }
  const SOption& option = skOptionCategories[category].mOptions[index];
  if (option.mType != kOT_Double && option.mType != kOT_Triple && option.mType != kOT_Quadruple) {
    return;
  }

  const int selection = table->GetUserSelection();
  set_option(option.mOption, selection);
  mNextToolTip = get_tool_tip(option.mOption, selection);
  mToolTipDelay = 0.05f;
  UpdateMenuHighlights(table, gpTweakGuiColors->GetPauseOptionActiveColor(),
                       gpTweakGuiColors->GetPauseOptionInactiveColor());
  play_sound(NMP1AudioSounds::SFXui_x_invslide_00_oneshot);

  if (option.mOption == kO_ColorblindStrength) {
    const int mode = gpGameState->GetGameOptions().GetColorAssistMode();
    mGroupColorAssistStrength->SelectWorkerWidget(selection + mode * 3 - 3, true, true);
  } else if (option.mOption == kO_ColorblindMode) {
    mGroupColorAssistMode->SelectWorkerWidget(selection, true, true);
  }

  // These decide which other options there are.
  switch (option.mOption) {
  case kO_ColorblindMode:
  case kO_NarrationMode:
  case kO_ControlScheme:
  case kO_SwitchVisorBeam:
  case kO_DualStickCameraControl:
  case kO_DualStickCursorLock:
  case kO_PointerCursorLock:
  case kO_HybridCursorLock:
    SetRightMenuStrings();
    break;
  default:
    break;
  }
}

void COptionsScreenMP1::OnFocusMenuChanged(EFocusMenu old) {
  if (mFocusMenu == kFM_RightMenu) {
    RightMenuSelectionChanged(mRightSelection, mRightSelection);
    mOptionsVisible = true;
  } else {
    mOptionsVisible = false;
  }
  if (old == kFM_RightMenu) {
    if (mDiagramState != kDS_Hidden) {
      mDiagramState = kDS_FadingOut;
    }
    mGroupColorAssistMode->SetIsVisible(false);
    mGroupColorAssistStrength->SetIsVisible(false);
  }
}

void COptionsScreenMP1::InitializeRightMenu() {
  CPauseScreenMP1::InitializeRightMenu();
  SetRightMenuStrings();
}

void COptionsScreenMP1::SetRightMenuStrings() {
  const int category = mTableGroupLeftLog->GetUserSelection();
  const SOptionCategory& options = skOptionCategories[category];
  bool atEnd = false;
  for (int i = 0; i < skViewRows; ++i) {
    if (!atEnd) {
      const int index = get_option_index(category, mFirstViewRightSelection + i);
      if (index < options.mCount) {
        set_text(mTextPaneTitles[i], options.mOptions[index].mName);
        atEnd = index + 1 == options.mCount;
        continue;
      }
    }
    mTextPaneTitles[i]->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false,
                                              CGuiTextSupport::kFR_No);
  }
  RightMenuScrolledSoUpdateChozoIcons();
}

int COptionsScreenMP1::GetNumRightMenuItems() const {
  const int category = mTableGroupLeftLog->GetUserSelection();
  if (category == kOC_QuitGame) {
    return 0;
  }
  const SOptionCategory& options = skOptionCategories[category];
  const CGameOptionsMP1& gameOptions = gpGameState->GetGameOptions();
  int count = 0;
  for (int i = 0; i < options.mCount; ++i) {
    count += is_shown(gameOptions, options.mOptions[i].mOption);
  }
  return count;
}

bool COptionsScreenMP1::CanLeftMenuAdvance() const {
  return mTableGroupLeftLog->GetUserSelection() != kOC_QuitGame;
}

bool COptionsScreenMP1::CanRightMenuAdvance() const { return false; }

void COptionsScreenMP1::RightMenuSelectionChangedScreenSpecific(int oldSelection,
                                                                int newSelection) {
  SetRightMenuStrings();
  InitializeOptionController();

  const int category = mTableGroupLeftLog->GetUserSelection();
  const int index = get_option_index(category, mRightSelection);
  if (index >= skOptionCategories[category].mCount) {
    return;
  }
  const SOption& option = skOptionCategories[category].mOptions[index];
  mDiagramState = option.mOption == kO_ControlScheme ? kDS_FadingIn : kDS_FadingOut;
  if (option.mOption == kO_ColorblindMode) {
    mGroupColorAssistMode->SelectWorkerWidget(gpGameState->GetGameOptions().GetColorAssistMode(),
                                              true, true);
  } else {
    mGroupColorAssistMode->SetIsVisible(false);
  }
  if (option.mOption == kO_ColorblindStrength) {
    const int mode = gpGameState->GetGameOptions().GetColorAssistMode();
    mGroupColorAssistStrength->SelectWorkerWidget(mode * 3 + get_option(kO_ColorblindStrength) - 3,
                                                  true, true);
  } else {
    mGroupColorAssistStrength->SetIsVisible(false);
  }
}

void COptionsScreenMP1::InitializeOptionController() {
  DeactivateOptionController();
  const int category = mTableGroupLeftLog->GetUserSelection();
  if (category == kOC_QuitGame) {
    return;
  }
  const int index = get_option_index(category, mRightSelection);
  if (index >= skOptionCategories[category].mCount) {
    return;
  }
  const SOption& option = skOptionCategories[category].mOptions[index];
  set_text(mTextPaneToolTip, get_tool_tip(option.mOption, get_option(option.mOption)));
  mNextToolTip = nullptr;
  mToolTipDelay = 0.f;

  switch (option.mType) {
  case kOT_Slider:
    mSliderGroup->SetIsActive(true);
    mSliderGroup->SetVisibility(true, NGuiUtils::kTM_Children);
    mSliderGroup->SetMinVal(option.mMin);
    mSliderGroup->SetMaxVal(option.mMax);
    mSliderGroup->SetIncrement(option.mIncrement);
    mSliderGroup->SetCurVal(get_slider_value(option.mOption));
    mSliderGroup->SetLocalPosition(mSliderStart + CVector3f(0.f, 0.f, 0.f));
    break;

  case kOT_Double: {
    mTableGroupDouble->SetUserSelection(get_option(option.mOption));
    mTableGroupDouble->SetIsVisible(true);
    mTableGroupDouble->SetIsActive(true);
    UpdateMenuHighlights(mTableGroupDouble, gpTweakGuiColors->GetPauseOptionActiveColor(),
                         gpTweakGuiColors->GetPauseOptionInactiveColor());
    mTableGroupDouble->SetLocalPosition(mTableDoubleStart + CVector3f(0.f, 0.f, 0.f));
    CGuiTextPane* const first = static_cast< CGuiTextPane* >(mTableGroupDouble->GetWorkerWidget(0));
    CGuiTextPane* const second =
        static_cast< CGuiTextPane* >(mTableGroupDouble->GetWorkerWidget(1));
    switch (option.mOption) {
    case kO_EnglishHud:
      set_text(first, TEXT_ID("HudLanaguageJapanese"));
      set_text(second, TEXT_ID("HudLanaguageEnglish"));
      break;
    case kO_DualStickCameraControl:
      set_text(first, "CameraControl_StickOnly");
      set_text(second, "CameraControl_GyroAndStick");
      break;
    case kO_DualStickCameraPitch:
      set_text(first, TEXT_ID("Off"));
      set_text(second, "CameraPitchRecenter_Horizon");
      break;
    case kO_HybridCameraPitch:
      set_text(first, "CameraPitchRecenter_Horizon");
      set_text(second, "CameraPitchRecenter_Terrain");
      break;
    default:
      set_text(first, TEXT_ID("Off"));
      set_text(second, TEXT_ID("On"));
      break;
    }
    break;
  }

  case kOT_Triple: {
    CGuiTextPane* const first = static_cast< CGuiTextPane* >(mTableGroupTriple->GetWorkerWidget(0));
    CGuiTextPane* const second =
        static_cast< CGuiTextPane* >(mTableGroupTriple->GetWorkerWidget(1));
    CGuiTextPane* const third = static_cast< CGuiTextPane* >(mTableGroupTriple->GetWorkerWidget(2));
    switch (option.mOption) {
    case kO_ClassicMapButton:
      set_text(first, TEXT_ID("Off"));
      second->TextSupport().SetText(CStringTableMPT::GetString("LegacyMapButton_R"), nullptr, false,
                                    CGuiTextSupport::kFR_No);
      third->TextSupport().SetText(CStringTableMPT::GetString("LegacyMapButton_ZR"), nullptr, false,
                                   CGuiTextSupport::kFR_No);
      break;
    case kO_NarrationMode:
      set_text(first, TEXT_ID("Off"));
      set_text(second, "NarrationModePartial");
      set_text(third, "NarrationModeFull");
      break;
    case kO_ColorblindStrength:
      set_text(first, "ColorblindStrengthPreset0");
      set_text(second, "ColorblindStrengthPreset1");
      set_text(third, "ColorblindStrengthPreset2");
      break;
    default:
      break;
    }
    mTableGroupTriple->SetUserSelection(get_option(option.mOption));
    mTableGroupTriple->SetIsVisible(true);
    mTableGroupTriple->SetIsActive(true);
    UpdateMenuHighlights(mTableGroupTriple, gpTweakGuiColors->GetPauseOptionActiveColor(),
                         gpTweakGuiColors->GetPauseOptionInactiveColor());
    mTableGroupTriple->SetLocalPosition(CVector3f(mTableTripleStart));
    break;
  }

  case kOT_Quadruple: {
    CGuiTextPane* const first =
        static_cast< CGuiTextPane* >(mTableGroupQuadruple->GetWorkerWidget(0));
    CGuiTextPane* const second =
        static_cast< CGuiTextPane* >(mTableGroupQuadruple->GetWorkerWidget(1));
    CGuiTextPane* const third =
        static_cast< CGuiTextPane* >(mTableGroupQuadruple->GetWorkerWidget(2));
    CGuiTextPane* const fourth =
        static_cast< CGuiTextPane* >(mTableGroupQuadruple->GetWorkerWidget(3));
    switch (option.mOption) {
    case kO_ColorblindMode:
      set_text(first, TEXT_ID("Off"));
      set_text(second, "ColorblindPreset0");
      set_text(third, "ColorblindPreset1");
      set_text(fourth, "ColorblindPreset2");
      break;
    case kO_DualStickCursorLock:
      set_text(first, TEXT_ID("Off"));
      set_text(second, "CursorLock_Gyro");
      set_text(third, "CursorLock_Stick");
      set_text(fourth, "CursorLock_Both");
      break;
    case kO_ControlScheme:
      set_text(first, "DualStick");
      set_text(second, "Pointer");
      set_text(third, "Hybrid");
      set_text(fourth, "Classic");
      break;
    default:
      break;
    }
    mTableGroupQuadruple->SetUserSelection(get_option(option.mOption));
    mTableGroupQuadruple->SetIsVisible(true);
    mTableGroupQuadruple->SetIsActive(true);
    UpdateMenuHighlights(mTableGroupQuadruple, gpTweakGuiColors->GetPauseOptionActiveColor(),
                         gpTweakGuiColors->GetPauseOptionInactiveColor());
    mTableGroupQuadruple->SetLocalPosition(CVector3f(mTableQuadrupleStart));
    break;
  }

  case kOT_RestoreDefaults:
    mTextPaneBody->SetIsVisible(true);
    switch (category) {
    case kOC_Controls:
      set_text(mTextPaneBody, "RestoreDefaultsPromptController");
      break;
    case kOC_Display:
      set_text(mTextPaneBody, "RestoreDefaultsPromptDisplay");
      break;
    case kOC_Sound:
      set_text(mTextPaneBody, "RestoreDefaultsPromptSound");
      break;
    default:
      break;
    }
    break;

  default:
    break;
  }
}

void COptionsScreenMP1::InitializeMorphballDiagramText() {
  set_text(mTextPaneControlsType, "DiagramPage_MorphballControls");
  TTextParams params;
  rstl::u16string text;
  add_text(params, "DiagramPage_FPSControls");
  CStringTableMPT::GetString("DiagramPage_ToggleControlMode", params, text);
  mTextPaneToggleMode->TextSupport().SetText(text, "DiagramPage_ToggleControlMode", false,
                                             CGuiTextSupport::kFR_No);

  const CGameOptionsMP1& options = gpGameState->GetGameOptions();
  switch (options.GetCurrentControllerScheme()) {
  case CGameOptionsMP1::kCS_DualStick: {
    set_text(mTextPaneDiagramTitle, "DiagramTitle_DualStick");
    set_text(mTextPaneZL, "DiagramPage_SpiderBall");
    set_text(mTextPaneL, "DiagramPage_BoostBall");
    set_text(mTextPaneMinus, "DiagramPage_Menu");
    set_text(mTextPaneLeftStick, "DiagramPage_Move");
    set_text(mTextPaneDPadUp, "DiagramPage_None");
    set_text(mTextPaneDPadLeft, "DiagramPage_None");
    set_text(mTextPaneDPadRight, "DiagramPage_None");
    set_text(mTextPaneDPadDown, "DiagramPage_None");
    set_text(mTextPaneLeftGyro, "DiagramPage_None");
    set_text(mTextPaneZR, "DiagramPage_Bomb");
    set_text(mTextPanePlus, "DiagramPage_Map");
    set_text(mTextPaneY, "DiagramPage_Morphball");
    set_text(mTextPaneA, "DiagramPage_Bomb");
    set_text(mTextPaneB, "DiagramPage_BoostBall");
    set_text(mTextPaneRightStick, "DiagramPage_None");
    params.clear();
    add_text(params, "DiagramPage_SpringBall");
    add_text(params, "Blank");
    CStringTableMPT::GetString("DiagramPage_GyroControl", params, text);
    mTextPaneRightGyro->TextSupport().SetText(text, "DiagramPage_GyroControl", false,
                                              CGuiTextSupport::kFR_No);
    const bool swap = options.GetIsSwapBeamMissile(CGameOptionsMP1::kCS_DualStick);
    set_text(mTextPaneR, swap ? "DiagramPage_SpringBall" : "DiagramPage_PowerBomb");
    set_text(mTextPaneX, swap ? "DiagramPage_PowerBomb" : "DiagramPage_SpringBall");
    break;
  }

  case CGameOptionsMP1::kCS_Pointer:
  case CGameOptionsMP1::kCS_Hybrid:
    set_text(mTextPaneDiagramTitle,
             options.GetCurrentControllerScheme() == CGameOptionsMP1::kCS_Pointer
                 ? "DiagramTitle_Pointer"
                 : "DiagramTitle_Hybrid");
    set_text(mTextPaneZL, "DiagramPage_SpiderBall");
    set_text(mTextPaneL, "DiagramPage_BoostBall");
    set_text(mTextPaneMinus, "DiagramPage_Menu");
    set_text(mTextPaneLeftStick, "DiagramPage_Move");
    set_text(mTextPaneDPadUp, "DiagramPage_None");
    set_text(mTextPaneDPadLeft, "DiagramPage_None");
    set_text(mTextPaneDPadRight, "DiagramPage_None");
    set_text(mTextPaneDPadDown, "DiagramPage_None");
    set_text(mTextPaneLeftGyro, "DiagramPage_None");
    set_text(mTextPaneZR, "DiagramPage_None");
    set_text(mTextPaneR, "DiagramPage_None");
    set_text(mTextPanePlus, "DiagramPage_Map");
    set_text(mTextPaneX, "DiagramPage_PowerBomb");
    set_text(mTextPaneY, "DiagramPage_Morphball");
    set_text(mTextPaneA, "DiagramPage_Bomb");
    set_text(mTextPaneB, "DiagramPage_BoostBall");
    set_text(mTextPaneRightStick, "DiagramPage_None");
    params.clear();
    add_text(params, "DiagramPage_SpringBall");
    add_text(params, "Blank");
    CStringTableMPT::GetString("DiagramPage_GyroControl", params, text);
    mTextPaneRightGyro->TextSupport().SetText(text, "DiagramPage_GyroControl", false,
                                              CGuiTextSupport::kFR_No);
    break;

  case CGameOptionsMP1::kCS_Classic: {
    static const char* const skZRTexts[] = {"DiagramPage_ClassicSpiderBall",
                                            "DiagramPage_ClassicSpiderBall", "DiagramPage_Map"};
    static const char* const skRTexts[] = {"DiagramPage_ClassicSpiderBall", "DiagramPage_Map",
                                           "DiagramPage_ClassicSpiderBall"};
    set_text(mTextPaneDiagramTitle, "DiagramTitle_Classic");
    set_text(mTextPaneZL, "DiagramPage_ClassicLockChase");
    set_text(mTextPaneL, "DiagramPage_ClassicLockChase");
    set_text(mTextPaneMinus, "DiagramPage_Menu");
    set_text(mTextPaneLeftStick, "DiagramPage_Move");
    set_text(mTextPaneDPadUp, "DiagramPage_None");
    set_text(mTextPaneDPadLeft, "DiagramPage_None");
    set_text(mTextPaneDPadRight, "DiagramPage_None");
    set_text(mTextPaneDPadDown, "DiagramPage_None");
    set_text(mTextPaneLeftGyro, "DiagramPage_None");
    set_text(mTextPanePlus, "DiagramPage_Map");
    set_text(mTextPaneA, "DiagramPage_Bomb");
    set_text(mTextPaneB, "DiagramPage_BoostBall");
    set_text(mTextPaneRightStick, "DiagramPage_None");
    params.clear();
    add_text(params, "DiagramPage_SpringBall");
    add_text(params, "Blank");
    CStringTableMPT::GetString("DiagramPage_GyroControl", params, text);
    mTextPaneRightGyro->TextSupport().SetText(text, "DiagramPage_GyroControl", false,
                                              CGuiTextSupport::kFR_No);
    const uint button = options.GetLegacyMapButton(CGameOptionsMP1::kCS_Classic);
    if (button < 3) {
      set_text(mTextPaneZR, skZRTexts[button]);
      set_text(mTextPaneR, skRTexts[button]);
    }
    const bool swap = options.GetIsSwapXY(CGameOptionsMP1::kCS_Classic);
    set_text(mTextPaneX, swap ? "DiagramPage_Morphball" : "DiagramPage_PowerBomb");
    set_text(mTextPaneY, swap ? "DiagramPage_PowerBomb" : "DiagramPage_Morphball");
    break;
  }

  default:
    break;
  }
}

void COptionsScreenMP1::InitializeFPSDiagramText() {
  set_text(mTextPaneControlsType, "DiagramPage_FPSControls");
  TTextParams params;
  rstl::u16string text;
  add_text(params, "DiagramPage_MorphballControls");
  CStringTableMPT::GetString("DiagramPage_ToggleControlMode", params, text);
  mTextPaneToggleMode->TextSupport().SetText(text, "DiagramPage_ToggleControlMode", false,
                                             CGuiTextSupport::kFR_No);

  const CGameOptionsMP1& options = gpGameState->GetGameOptions();
  switch (options.GetCurrentControllerScheme()) {
  case CGameOptionsMP1::kCS_DualStick: {
    set_text(mTextPaneDiagramTitle, "DiagramTitle_DualStick");
    set_text(mTextPaneZL, "DiagramPage_LockOn");
    set_text(mTextPaneL, "DiagramPage_Jump");
    set_text(mTextPaneMinus, "DiagramPage_Menu");
    set_text(mTextPaneLeftStick, "DiagramPage_Move");
    set_text(mTextPaneLeftGyro, "DiagramPage_None");
    set_text(mTextPaneZR, "DiagramPage_Beam");
    set_text(mTextPanePlus, "DiagramPage_Map");
    set_text(mTextPaneY, "DiagramPage_Morphball");
    set_text(mTextPaneA, "DiagramPage_Beam");
    set_text(mTextPaneB, "DiagramPage_Jump");

    // The directional pad selects the visors, or the beams while X is held, or the other way
    // around.
    struct SDirection {
      CGuiTextPane* mPane;
      const char* mBeam;
      const char* mVisor;
    };
    const bool beams = options.GetIsSwitchVisorBeamControls(CGameOptionsMP1::kCS_DualStick);
    const SDirection directions[] = {
        {mTextPaneDPadUp, ITEM_ID("PowerBeam"), ITEM_ID("CombatVisor")},
        {mTextPaneDPadLeft, ITEM_ID("PlasmaBeam"), ITEM_ID("XRayVisor")},
        {mTextPaneDPadRight, ITEM_ID("WaveBeam"), ITEM_ID("ScanVisor")},
        {mTextPaneDPadDown, ITEM_ID("IceBeam"), ITEM_ID("ThermoVisor")},
    };
    for (const SDirection& direction : directions) {
      const char* const first = beams ? direction.mBeam : direction.mVisor;
      params.clear();
      add_text(params, first);
      add_text(params, beams ? direction.mVisor : direction.mBeam);
      CStringTableMPT::GetString("DiagramPage_VisorBeamSelect", params, text);
      direction.mPane->TextSupport().SetText(text, first, false, CGuiTextSupport::kFR_No);
    }

    const bool swap = options.GetIsSwapBeamMissile(CGameOptionsMP1::kCS_DualStick);
    set_text(mTextPaneR, swap ? "DiagramPage_BeamSwap" : "DiagramPage_Missile");
    set_text(mTextPaneX, swap ? "DiagramPage_Missile" : "DiagramPage_BeamSwap");

    const CGameOptionsMP1::ECursorLock cursorLock =
        options.GetCursorLock(CGameOptionsMP1::kCS_DualStick);
    text = CStringTableMPT::GetString("DiagramPage_Camera");
    if (cursorLock == CGameOptionsMP1::kCL_Stick || cursorLock == CGameOptionsMP1::kCL_Both) {
      text += u"\n" + CStringTableMPT::GetString("DiagramPage_DualCameraFreeAim");
    }
    mTextPaneRightStick->TextSupport().SetText(text, "DiagramPage_Camera", false,
                                               CGuiTextSupport::kFR_No);
    params.clear();
    if (options.GetCameraControl(CGameOptionsMP1::kCS_DualStick) ==
        CGameOptionsMP1::kCC_GyroAndStick) {
      add_text(params, "DiagramPage_Camera");
      add_text(params,
               cursorLock == CGameOptionsMP1::kCL_Gyro || cursorLock == CGameOptionsMP1::kCL_Both
                   ? "DiagramPage_CameraFreeAim"
                   : "Blank");
    } else {
      add_text(params, "DiagramPage_None");
      add_text(params, "Blank");
    }
    CStringTableMPT::GetString("DiagramPage_GyroControl", params, text);
    mTextPaneRightGyro->TextSupport().SetText(text, "DiagramPage_GyroControl", false,
                                              CGuiTextSupport::kFR_No);
    break;
  }

  case CGameOptionsMP1::kCS_Pointer:
  case CGameOptionsMP1::kCS_Hybrid: {
    const CGameOptionsMP1::EControlScheme scheme = options.GetCurrentControllerScheme();
    const bool pointer = scheme == CGameOptionsMP1::kCS_Pointer;
    set_text(mTextPaneDiagramTitle, pointer ? "DiagramTitle_Pointer" : "DiagramTitle_Hybrid");
    set_text(mTextPaneZL, "DiagramPage_LockOn");
    set_text(mTextPaneL, "DiagramPage_Jump");
    set_text(mTextPaneMinus, "DiagramPage_Menu");
    set_text(mTextPaneLeftStick, "DiagramPage_Move");
    set_text(mTextPaneLeftGyro, "DiagramPage_None");
    set_text(mTextPaneZR, pointer ? "DiagramPage_ResetGyro" : "DiagramPage_GyroMode");
    set_text(mTextPaneR, pointer ? "DiagramPage_ResetGyro" : "DiagramPage_GyroMode");
    set_text(mTextPanePlus, "DiagramPage_Map");
    set_text(mTextPaneX, "DiagramPage_Missile");
    set_text(mTextPaneY, "DiagramPage_Morphball");
    set_text(mTextPaneA, "DiagramPage_Beam");
    set_text(mTextPaneB, "DiagramPage_Jump");
    const bool beams = options.GetIsSwitchVisorBeamControls(scheme);
    set_text(mTextPaneDPadUp, beams ? ITEM_ID("PowerBeam") : ITEM_ID("CombatVisor"));
    set_text(mTextPaneDPadLeft, beams ? ITEM_ID("PlasmaBeam") : ITEM_ID("XRayVisor"));
    set_text(mTextPaneDPadRight, beams ? ITEM_ID("WaveBeam") : ITEM_ID("ScanVisor"));
    set_text(mTextPaneDPadDown, beams ? ITEM_ID("IceBeam") : ITEM_ID("ThermoVisor"));
    set_text(mTextPaneRightStick,
             beams ? "DiagramPage_QuickSelectVisor" : "DiagramPage_QuickSelectBeam");
    const CGameOptionsMP1::ECursorLock cursorLock = options.GetCursorLock(scheme);
    params.clear();
    add_text(params, "DiagramPage_Camera");
    add_text(params,
             cursorLock != CGameOptionsMP1::kCL_Off ? "DiagramPage_CameraFreeAim" : "Blank");
    CStringTableMPT::GetString("DiagramPage_GyroControl", params, text);
    mTextPaneRightGyro->TextSupport().SetText(text, "DiagramPage_GyroControl", false,
                                              CGuiTextSupport::kFR_No);
    break;
  }

  case CGameOptionsMP1::kCS_Classic: {
    static const char* const skZRTexts[] = {"DiagramPage_ClassicCameraMode",
                                            "DiagramPage_ClassicCameraMode", "DiagramPage_Map"};
    static const char* const skRTexts[] = {"DiagramPage_ClassicCameraMode", "DiagramPage_Map",
                                           "DiagramPage_ClassicCameraMode"};
    set_text(mTextPaneDiagramTitle, "DiagramTitle_Classic");
    set_text(mTextPaneZL, "DiagramPage_LockOn");
    set_text(mTextPaneL, "DiagramPage_LockOn");
    set_text(mTextPaneMinus, "DiagramPage_Menu");
    set_text(mTextPaneLeftStick, "DiagramPage_ClassicMove");
    set_text(mTextPaneLeftGyro, "DiagramPage_None");
    set_text(mTextPanePlus, "DiagramPage_Map");
    set_text(mTextPaneA, "DiagramPage_Beam");
    set_text(mTextPaneB, "DiagramPage_Jump");
    params.clear();
    add_text(params, "DiagramPage_None");
    add_text(params, "Blank");
    CStringTableMPT::GetString("DiagramPage_GyroControl", params, text);
    mTextPaneRightGyro->TextSupport().SetText(text, "DiagramPage_GyroControl", false,
                                              CGuiTextSupport::kFR_No);
    const bool beams = options.GetIsSwitchVisorBeamControls(CGameOptionsMP1::kCS_Classic);
    set_text(mTextPaneDPadUp, beams ? ITEM_ID("PowerBeam") : ITEM_ID("CombatVisor"));
    set_text(mTextPaneDPadLeft, beams ? ITEM_ID("PlasmaBeam") : ITEM_ID("ScanVisor"));
    set_text(mTextPaneDPadRight, beams ? ITEM_ID("WaveBeam") : ITEM_ID("XRayVisor"));
    set_text(mTextPaneDPadDown, beams ? ITEM_ID("IceBeam") : ITEM_ID("ThermoVisor"));
    set_text(mTextPaneRightStick,
             beams ? "DiagramPage_ClassicQuickSelectVisor" : "DiagramPage_QuickSelectBeam");
    const uint button = options.GetLegacyMapButton(CGameOptionsMP1::kCS_Classic);
    if (button < 3) {
      set_text(mTextPaneZR, skZRTexts[button]);
      set_text(mTextPaneR, skRTexts[button]);
    }
    const bool swap = options.GetIsSwapXY(CGameOptionsMP1::kCS_Classic);
    set_text(mTextPaneX, swap ? "DiagramPage_Morphball" : "DiagramPage_Missile");
    set_text(mTextPaneY, swap ? "DiagramPage_Missile" : "DiagramPage_Morphball");
    break;
  }

  default:
    break;
  }
}

float COptionsScreenMP1::GetOutOfHelmetFactor() const { return mDiagramZoom; }

bool COptionsScreenMP1::GetShowingQuitMenu() const { return mQuitGame.get() != nullptr; }

bool COptionsScreenMP1::GetShowingSubScreenMenu() const {
  return mQuitGame.get() != nullptr || mRestoreDefaults.get() != nullptr;
}
