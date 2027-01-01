#include "MetroidPrime/ScriptObjects/CScriptControllerActionMP1.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

// Remastered's command for each of the GameCube game's; 0 where there is none.
static const int sCommands[] = {
    2,   3,   4,   5,   7,   8,   0,   0,   9,   10,  13,  14, 16, 36, 0,  0,  0,  0,   0,
    18,  19,  20,  21,  0,   0,   0,   22,  0,   0,   0,   0,  0,  0,  0,  0,  0,  0,   0,
    115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 23,  24, 25, 26, 27, 28, 104, 0,  0,
    0,   0,   0,
};

CScriptControllerActionMP1::CScriptControllerActionMP1(const CEntityInfoMP1& info, ECommands command,
                                                       bool mapScreenResponse,
                                                       ESecondaryCommands mapScreenSubaction,
                                                       bool deactivateOnClose)
: CEntityMP1(info)
, mCommand(RemapCommand(command))
, mMapScreenSubaction(mapScreenSubaction)
, mMapScreenResponse(mapScreenResponse)
, mDeactivateOnClose(deactivateOnClose)
, mPressed(false) {}

NControlCommands::ECommand CScriptControllerActionMP1::RemapCommand(ECommands command) {
  return static_cast< NControlCommands::ECommand >(sCommands[command]);
}

static inline bool IsHeld(CStateManager& mgr, NControlCommands::ECommand command) {
  return mgr.CommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command),
                                                mgr.GetFinalInput(), CCommandFrame::kFM_Filtered);
}

void CScriptControllerActionMP1::Think(float dt, CStateManager& mgr) {
  const bool wasPressed = mPressed;

  if (mMapScreenResponse) {
    switch (mMapScreenSubaction) {
    case kSC_MapScreen:
      mPressed = GameLogicMP1(mgr).IsInMapScreen();
      break;
    default:
      break;
    }
  } else {
    // Beams and visors have two controls each: which of them count depends on how the player chooses them.
    const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
    mPressed = false;
    switch (mCommand) {
    case NControlCommands::kC_PowerBeam:
      if (player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_PowerBeam);
      }
      if (player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_PowerBeam2);
      }
      break;
    case NControlCommands::kC_IceBeam:
      if (player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_IceBeam);
      }
      if (player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_IceBeam2);
      }
      break;
    case NControlCommands::kC_WaveBeam:
      if (player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_WaveBeam);
      }
      if (player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_WaveBeam2);
      }
      break;
    case NControlCommands::kC_PlasmaBeam:
      if (player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_PlasmaBeam);
      }
      if (player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_PlasmaBeam2);
      }
      break;
    case NControlCommands::kC_XrayVisor:
      if (!player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_XrayVisor);
      }
      if (!player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_XrayVisor2);
      }
      break;
    case NControlCommands::kC_ThermoVisor:
      if (!player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_ThermoVisor);
      }
      if (!player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_ThermoVisor2);
      }
      break;
    case NControlCommands::kC_EnviroVisor:
      if (!player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_EnviroVisor);
      }
      if (!player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_EnviroVisor2);
      }
      break;
    case NControlCommands::kC_NoVisor:
      if (!player.GetX115c()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_NoVisor);
      }
      if (!player.GetX115d()) {
        mPressed |= IsHeld(mgr, NControlCommands::kC_NoVisor2);
      }
      break;
    default:
      mPressed = IsHeld(mgr, mCommand);
      break;
    }
  }

  if (GetActive() && mPressed != wasPressed) {
    if (mPressed) {
      SendScriptMsgs(kSS_Open, mgr, kSM_None);
    } else {
      SendScriptMsgs(kSS_Closed, mgr, kSM_None);
      if (mDeactivateOnClose) {
        SetActive(false);
        SendScriptMsgs(kSS_Inactive, mgr, kSM_None);
      }
    }
  }
}
