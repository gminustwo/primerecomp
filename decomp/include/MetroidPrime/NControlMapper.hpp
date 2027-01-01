#pragma once

#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataEnumValue;
class CMayaSpline;
class CObjectId;

namespace NControlCommands {
// The names are guesses, or the GameCube game's.
enum ECommand : int {
  kC_None = -1,
  kC_Forward = 0x2,
  kC_Backward = 0x3,
  kC_TurnLeft = 0x4,
  kC_TurnRight = 0x5,
  kC_LookYaw = 0x6,
  kC_StrafeLeft = 0x7,
  kC_StrafeRight = 0x8,
  kC_LookDown = 0x9,
  kC_LookUp = 0xa,
  kC_LookPitch = 0xb,
  kC_DisableFreeLook = 0xc, // guess
  kC_JumpOrBoost = 0xd,
  kC_FireOrBomb = 0xe,
  kC_MissileOrPowerBomb = 0x10,
  kC_NextBeam = 0x11,
  kC_PowerBeam = 0x12,
  kC_IceBeam = 0x13,
  kC_WaveBeam = 0x14,
  kC_PlasmaBeam = 0x15,
  kC_OrbitObject = 0x16,
  kC_SpiderBall = 0x17,
  kC_XrayVisor = 0x19,
  kC_ThermoVisor = 0x1a,
  kC_EnviroVisor = 0x1b,
  kC_NoVisor = 0x1c,
  kC_NextVisor = 0x1d,
  kC_XrayVisor2 = 0x1e, // another control for each
  kC_ThermoVisor2 = 0x1f,
  kC_EnviroVisor2 = 0x20,
  kC_NoVisor2 = 0x21,
  kC_ScanItem = 0x22,
  kC_MorphBall = 0x24,
  kC_BallForward = 0x26,
  kC_BallBackward = 0x27,
  kC_SpringBall = 0x28,
  kC_PowerBeam2 = 0x29, // another control for each
  kC_IceBeam2 = 0x2a,
  kC_WaveBeam2 = 0x2b,
  kC_PlasmaBeam2 = 0x2c,
  kC_CenterPointer = 0x2d, // guesses, up to the next ones
  kC_CenterPointerOnce = 0x2e,
  kC_PointerDown = 0x30,
  kC_PointerUp = 0x31,
  kC_PointerLeft = 0x32,
  kC_PointerRight = 0x33,
  kC_GyroDown = 0x34,
  kC_GyroUp = 0x35,
  kC_GyroLeft = 0x36,
  kC_GyroRight = 0x37,
  kC_FreeLookLeft = 0x3c, // guesses
  kC_FreeLookRight = 0x3d,
  kC_BallRight = 0x3e,
  kC_BallLeft = 0x3f,
  kC_GrappleTurnLeft = 0x40,
  kC_GrappleTurnRight = 0x41,
  kC_PointerIsMoved = 0x42, // guesses
  kC_FreeLook = 0x43,
  kC_PointerCenteringTime = 0x45, // guesses
  kC_PointerFadeSpeed = 0x46,
  kC_AimWithStick = 0x4a, // guesses: while locked on, and else
  kC_AimWithStick2 = 0x4b,
  kC_PointerStickWeight = 0x4c, // a guess
  kC_SlowTurnStart = 0x4d,
  kC_ShowPointerCenter = 0x4e,
  kC_PointerInBox = 0x4f, // guesses
  kC_PointerInEllipse = 0x50,
  kC_PointerRangeX = 0x51,
  kC_PointerRangeY = 0x52,
  kC_PointerInnerRange = 0x5a,
  kC_PointerOuterRange = 0x5b,
  kC_PointerOuterTime = 0x5c, // guesses
  kC_CenterPointerInOrbit = 0x5d,
  kC_PointerCenterDelay = 0x62,
  kC_ExitPauseScreen = 0x6b,
  kC_NextScanPage = 0x70,
  kC_MenuAccept = 0x70, // the same one
  kC_MenuCancel = 0x71,
  kC_MapExit = 0x72, // guess
  kC_MapCircleUp = 0x73,
  kC_MapCircleDown = 0x74,
  kC_MapCircleLeft = 0x75,
  kC_MapCircleRight = 0x76,
  kC_MapMoveForward = 0x77,
  kC_MapMoveBack = 0x78,
  kC_MapMoveLeft = 0x79,
  kC_MapMoveRight = 0x7a,
  kC_MapZoomIn = 0x7b,
  kC_MapZoomOut = 0x7c,
  kC_ShowControls = 0x7d,
  kC_MapSwitchView = 0x7e, // guess
  kC_MapLeave = 0x80,      // guess
  kC_PreviousPauseScreen = 0x88,
  kC_NextPauseScreen = 0x89,
  kC_CameraUp = 0xbe,
  kC_CameraDown = 0xbf,
  kC_CameraLeft = 0xc0,
  kC_CameraRight = 0xc1,
  kC_RecenterCamera = 0xcd
};
enum EControlSpline : int { kCS_TurnLookingUp = 1, kCS_TurnLookingDown }; // guesses
const CDataEnumValue& GetDataEnumValueForCommand(ECommand command);
}

// The commands that the game's data defines, each with a control of its own: what they read in the current scheme of the
// input's player.
namespace NControlMapper {
struct SCommandInput {
  float mAnalog;
  float mPreviousAnalog;
  IDynamicControl::EDigitalInput mDigital;
};

// For one of the commands that GetDefinedCommands has.
void GetCommandInput(rstl::vector< CDataEnumValue >::const_iterator command, const CFinalInput& input,
                     SCommandInput& result);
uint GetDefinedCommandCount(const CFinalInput& input);
const rstl::vector< CDataEnumValue >& GetDefinedCommands(const CFinalInput& input);
const rstl::ncrc_ptr< rstl::vector< CObjectId > >& GetCommandImageVector(const CFinalInput& input);
CObjectId GetCommandIcon(const CDataEnumValue& command, const CFinalInput& input);
float GetAnalogInput(const CDataEnumValue& command, const CFinalInput& input);
float GetAnalogInput(NControlCommands::ECommand command, const CFinalInput& input);
float GetPreviousAnalogInput(const CDataEnumValue& command, const CFinalInput& input);
bool GetDigitalHeldInput(const CDataEnumValue& command, const CFinalInput& input);
bool GetDigitalHeldInput(NControlCommands::ECommand command, const CFinalInput& input);
bool GetDigitalPressedInput(const CDataEnumValue& command, const CFinalInput& input);
bool GetDigitalPressedInput(NControlCommands::ECommand command, const CFinalInput& input);
bool GetDigitalReleasedInput(const CDataEnumValue& command, const CFinalInput& input);
bool GetDigitalReleasedInput(NControlCommands::ECommand command, const CFinalInput& input);
IDynamicControl::EDigitalInput GetDigitalInput(const CDataEnumValue& command, const CFinalInput& input);
const CMayaSpline& GetControlSpline(const CFinalInput& input, NControlCommands::EControlSpline spline);
} // namespace NControlMapper
