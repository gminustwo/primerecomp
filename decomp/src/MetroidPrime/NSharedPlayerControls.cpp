#include "MetroidPrime/NSharedPlayerControls.hpp"

#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Input/CIIRFilter.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CSharedAimingCursor.hpp"

extern "C" float acosf(float);
extern "C" float sinf(float);
extern "C" double asin(double);

namespace NSharedPlayerControls {

using NControlCommands::ECommand;

// Commands without a name of their own; these are guesses, from what is done with them.
static const ECommand skC_LevelLook = ECommand(0x2f);
static const ECommand skC_BeamSelectOn = ECommand(0x38);
static const ECommand skC_BeamSelectOff = ECommand(0x39);
static const ECommand skC_VisorSelectOn = ECommand(0x3a);
static const ECommand skC_VisorSelectOff = ECommand(0x3b);
static const ECommand skC_FreeLookSpeed = ECommand(0x44);
static const ECommand skC_TurnScale = ECommand(0x47);
static const ECommand skC_LookByVelocity = ECommand(0x49);
static const ECommand skC_JumpAutoPitch1 = ECommand(0x56);
static const ECommand skC_JumpAutoPitch2 = ECommand(0x57);
static const ECommand skC_MovementAutoPitch2 = ECommand(0x58);
static const ECommand skC_MovementAutoPitch1 = ECommand(0x59);
static const ECommand skC_LookAcceleration = ECommand(0x5e);
static const ECommand skC_LookSlowAngle = ECommand(0x5f);
static const ECommand skC_LookSpeedScale = ECommand(0x60);
static const ECommand skC_LookScale = ECommand(0x61);
static const ECommand skC_GameCubeFreeLook = ECommand(0x63);
static const ECommand skC_LevelToTerrain = ECommand(0x64);
static const ECommand skC_GyroFreeLook = ECommand(0x65);
static const ECommand skC_NoTriggerPitchHints = ECommand(0x66);
static const ECommand skC_ShortLeftArmDelay = ECommand(0x67);

static const float skDegreesPerRadian = 57.295776f;
static const float skRadiansPerDegree = 0.017453292f;
static const float skDeadZone = 0.1f;

static inline bool IsHeld(const CStateManager& mgr, ECommand command, CCommandFrame::EFilterMode mode) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command),
                                                   mgr.GetFinalInput(), mode);
}

static inline bool IsPressed(const CStateManager& mgr, ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(command),
                                                      mgr.GetFinalInput(), CCommandFrame::kFM_Filtered);
}

static inline float GetAnalog(const CStateManager& mgr, ECommand command, const CFinalInput& input,
                              CCommandFrame::EFilterMode mode) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command), input, mode);
}

// A setting that is off when it is 0.
static inline float GetSetting(const CStateManager& mgr, ECommand command, float whenOff) {
  const float value = GetAnalog(mgr, command, mgr.GetFinalInput(), CCommandFrame::kFM_Unfiltered);
  return value != 0.f ? value : whenOff;
}

void UpdateBeamAndVisorSelectModes(const CStateManager& mgr, bool& beam, bool& visor) {
  if (IsHeld(mgr, skC_BeamSelectOn, CCommandFrame::kFM_Filtered)) {
    beam = true;
  }
  if (IsHeld(mgr, skC_BeamSelectOff, CCommandFrame::kFM_Filtered)) {
    beam = false;
  }
  if (IsHeld(mgr, skC_VisorSelectOn, CCommandFrame::kFM_Filtered)) {
    visor = true;
  }
  if (IsHeld(mgr, skC_VisorSelectOff, CCommandFrame::kFM_Filtered)) {
    visor = false;
  }
}

bool GetVisorSelectCommandPressed(const CStateManager& mgr, ECommand command, bool beam, bool visor) {
  bool pressed = false;
  if (command == NControlCommands::kC_NextVisor || !beam) {
    pressed = IsPressed(mgr, command);
  }
  if (!visor) {
    switch (command) {
    case NControlCommands::kC_XrayVisor:
      return pressed | IsPressed(mgr, NControlCommands::kC_XrayVisor2);
    case NControlCommands::kC_ThermoVisor:
      return pressed | IsPressed(mgr, NControlCommands::kC_ThermoVisor2);
    case NControlCommands::kC_EnviroVisor:
      return pressed | IsPressed(mgr, NControlCommands::kC_EnviroVisor2);
    case NControlCommands::kC_NoVisor:
      return pressed | IsPressed(mgr, NControlCommands::kC_NoVisor2);
    default:
      break;
    }
  }
  return pressed;
}

bool GetBeamSelectCommandPressed(const CStateManager& mgr, ECommand command, bool beam, bool visor) {
  bool pressed = false;
  if (command == NControlCommands::kC_NextBeam || beam) {
    pressed = IsPressed(mgr, command);
  }
  if (visor) {
    switch (command) {
    case NControlCommands::kC_PowerBeam:
      return pressed | IsPressed(mgr, NControlCommands::kC_PowerBeam2);
    case NControlCommands::kC_IceBeam:
      return pressed | IsPressed(mgr, NControlCommands::kC_IceBeam2);
    case NControlCommands::kC_WaveBeam:
      return pressed | IsPressed(mgr, NControlCommands::kC_WaveBeam2);
    case NControlCommands::kC_PlasmaBeam:
      return pressed | IsPressed(mgr, NControlCommands::kC_PlasmaBeam2);
    default:
      break;
    }
  }
  return pressed;
}

// The stick's or button's part, what the pointer adds, and the setting for that direction.
[[gnu::always_inline]] static inline float ComputeAnalogInput(const CStateManager& mgr,
                                                              const CSharedAimingCursor& cursor, ECommand command,
                                                              const CFinalInput& input,
                                                              CCommandFrame::EFilterMode mode) {
  float value = GetAnalog(mgr, command, input, mode);
  if (IsHeld(mgr, NControlCommands::kC_ShowPointerCenter, CCommandFrame::kFM_Unfiltered)) {
    switch (command) {
    case NControlCommands::kC_TurnLeft:
      value += NControlMapper::GetControlSpline(input, NControlCommands::EControlSpline(0))
                   .EvaluateAt(CMath::FastMax(0.f, -cursor.GetSum().GetX()), nullptr);
      break;
    case NControlCommands::kC_TurnRight:
      value += NControlMapper::GetControlSpline(input, NControlCommands::EControlSpline(0))
                   .EvaluateAt(CMath::FastMax(0.f, cursor.GetSum().GetX()), nullptr);
      break;
    case NControlCommands::kC_LookDown:
      value += CMath::FastMax(0.f, -cursor.GetSum().GetY());
      break;
    case NControlCommands::kC_LookUp:
      value += CMath::FastMax(0.f, cursor.GetSum().GetY());
      break;
    default:
      break;
    }
  }
  float scale = 1.f;
  if (command == NControlCommands::kC_TurnLeft || command == NControlCommands::kC_TurnRight) {
    scale = GetSetting(mgr, skC_TurnScale, 1.f);
  }
  if (command == NControlCommands::kC_LookDown || command == NControlCommands::kC_LookUp) {
    scale = GetSetting(mgr, skC_LookScale, 1.f);
  }
  return value * scale;
}

float GetAnalogInput(const CStateManager& mgr, const CSharedAimingCursor& cursor, ECommand command,
                     const CFinalInput& input, CCommandFrame::EFilterMode mode) {
  return ComputeAnalogInput(mgr, cursor, command, input, mode);
}

// How far the camera looks up or down, in radians.
static inline float GetPitch(const CTransform4f& camera) {
  const float angle =
      acosf(CMath::FastMin(CMath::FastMax(-1.f, CVector3f::Dot(camera.GetColumn(1), CVector3f::skUpVector)), 1.f));
  return CVector3f::Dot(camera.GetColumn(2), CVector3f::skUpVector) < 0.f ? -angle : angle;
}

static inline float MovePitch(float pitch, float look, float speed) {
  return CMath::FastMin(CMath::FastMax(-speed, look * speed * 0.125f + pitch), speed);
}

void UpdateFreeLookDesiredUp(const CStateManager& mgr, const CSharedAimingCursor& cursor, const CFinalInput& input,
                             CTransform4f camera, CRelAngle& target, float speed, IFilter& filter,
                             const CVector3f& orbitDir, FreeLookState lookState, const SFreeLookGyroState& state,
                             bool& x) {
  if (lookState == kFLS_Grapple) {
    target = CRelAngle::FromRadians(0.f);
    filter.Update(0.f);
    return;
  }
  float look = GetAnalogInput(mgr, cursor, NControlCommands::kC_LookDown, input, CCommandFrame::kFM_Filtered);
  look -= ComputeAnalogInput(mgr, cursor, NControlCommands::kC_LookUp, input, CCommandFrame::kFM_Filtered);
  if (state.x0_ == 1) {
    look += ComputeAnalogInput(mgr, cursor, NControlCommands::kC_LookPitch, input, CCommandFrame::kFM_Filtered);
  }
  const float pitch = GetPitch(camera);
  bool isTakingOver = false;
  if (__builtin_fabsf(look) >= skDeadZone && lookState == kFLS_AutoPitch) {
    isTakingOver = true;
    target = CRelAngle::FromRadians(pitch);
  }
  if (IsHeld(mgr, skC_LookByVelocity, CCommandFrame::kFM_Unfiltered)) {
    if (IsHeld(mgr, skC_LevelLook, CCommandFrame::kFM_Filtered)) {
      target = CRelAngle::FromRadians(0.f);
    } else if (lookState == kFLS_Orbit) {
      target = CRelAngle::FromRadians(float(asin(double(orbitDir.GetY()))));
    } else {
      target = CRelAngle::FromRadians(MovePitch(target.AsRadians(), look, speed));
    }
  } else if (look > 0.f) {
    target = CRelAngle::FromDegrees(
        NControlMapper::GetControlSpline(input, NControlCommands::EControlSpline(5))
            .EvaluateAt(CMath::FastMin(CMath::FastMax(-1.f, look), 1.f), nullptr));
  } else if (look < 0.f) {
    target = CRelAngle::FromDegrees(
        NControlMapper::GetControlSpline(input, NControlCommands::EControlSpline(6))
            .EvaluateAt(CMath::FastMin(CMath::FastMax(-1.f, -look), 1.f), nullptr));
  } else {
    target = CRelAngle::FromRadians(0.f);
  }
  if (lookState == kFLS_Orbit) {
    const float orbit = float(asin(double(orbitDir.GetY())));
    filter.ResetTo(orbit);
    target = CRelAngle::FromRadians(orbit);
  } else if (isTakingOver || lookState != kFLS_AutoPitch) {
    if (IsHeld(mgr, skC_GameCubeFreeLook, CCommandFrame::kFM_Unfiltered) || state.x0_ == 1) {
      filter.UpdateForceOutput(target.AsRadians(), target.AsRadians());
    } else {
      target = CRelAngle::FromRadians(filter.Update(target.AsRadians()));
    }
  } else {
    filter.UpdateForceOutput(pitch, pitch);
    target = CRelAngle::FromRadians(pitch);
  }
  x = isTakingOver;
}

bool GetGameCubeFreelookControl(const CStateManager& mgr) {
  return IsHeld(mgr, skC_GameCubeFreeLook, CCommandFrame::kFM_Unfiltered);
}

void UpdateFreeLookDesiredUp_Gyro(const CStateManager& mgr, const CSharedAimingCursor& cursor,
                                  const CFinalInput& input, CTransform4f camera, CRelAngle& target, float speed,
                                  IFilter& filter, const CVector3f& orbitDir, FreeLookState lookState) {
  if (lookState == kFLS_Grapple) {
    target = CRelAngle::FromRadians(0.f);
    filter.Update(0.f);
    return;
  }
  const float look =
      ComputeAnalogInput(mgr, cursor, NControlCommands::kC_LookPitch, input, CCommandFrame::kFM_Filtered);
  const float pitch = GetPitch(camera);
  if (lookState == kFLS_Orbit) {
    target = CRelAngle::FromRadians(float(asin(double(orbitDir.GetY()))));
    filter.UpdateForceOutput(target.AsRadians(), target.AsRadians());
    return;
  }
  bool isTakingOver = false;
  if (lookState == kFLS_AutoPitch && __builtin_fabsf(look) >= skDeadZone) {
    isTakingOver = true;
    target = CRelAngle::FromRadians(pitch);
  }
  target = CRelAngle::FromRadians(MovePitch(target.AsRadians(), look, speed));
  if (isTakingOver || lookState != kFLS_AutoPitch) {
    filter.UpdateForceOutput(target.AsRadians(), target.AsRadians());
  } else {
    filter.UpdateForceOutput(pitch, pitch);
    target = CRelAngle::FromRadians(pitch);
  }
}

// After a minute without looking up or down it goes back to level.
void UpdateFreeLookDesiredUp_AutoLevel(const CStateManager& mgr, const CSharedAimingCursor& cursor,
                                       const CFinalInput& input, CRelAngle& target, float& time, bool level) {
  if (!level ||
      ComputeAnalogInput(mgr, cursor, NControlCommands::kC_LookUp, input, CCommandFrame::kFM_Filtered) >=
          skDeadZone ||
      GetAnalogInput(mgr, cursor, NControlCommands::kC_LookDown, input, CCommandFrame::kFM_Filtered) >= skDeadZone) {
    time = 0.f;
    return;
  }
  const float dt = input.GetDeltaTime();
  time += dt;
  if (!(time >= 60.f)) {
    return;
  }
  const float angle = target.AsRadians() * skDegreesPerRadian;
  const float part = CMath::FastMin(CMath::FastMin(time - 60.f, 1.f), CMath::FastMin(angle / 5.f, 1.f));
  const float step = dt * 90.f * (part * (part * (3.f - (part + part))));
  const float up = CMath::FastMin(0.f, angle + step);
  const float down = CMath::FastMax(0.f, angle - step);
  target = CRelAngle::FromRadians((angle > 0.f ? down : up) * skRadiansPerDegree);
}

void UpdateLookUp(const CStateManager& mgr, CRelAngle& angle, CRelAngle& velocity, CRelAngle& target, float speed,
                  float dt) {
  if (IsHeld(mgr, skC_LookByVelocity, CCommandFrame::kFM_Unfiltered)) {
    angle = target;
    return;
  }
  const float speedScale = GetSetting(mgr, skC_LookSpeedScale, 1.25f);
  const float left = target.AsRadians() - angle.AsRadians();
  // Slower in the last 30 degrees.
  const float near = CMath::FastMin(CMath::FastMax(0.f, __builtin_fabsf(left / 0.5235988f)), 1.f);
  const float ease =
      CMath::FastMin(CMath::FastMax(0.f, (sinf(near * 3.1415927f + 4.712389f) + 1.f) * 0.5f), 1.f);
  const float slowAngle = GetSetting(mgr, skC_LookSlowAngle, 60.f);
  const float slow =
      CMath::FastMin(CMath::FastMax(0.3f, __builtin_fabsf(left * skDegreesPerRadian) / slowAngle), 1.f);
  const float most = speedScale * speed * ease;
  const float setting = GetAnalog(mgr, skC_LookAcceleration, mgr.GetFinalInput(), CCommandFrame::kFM_Unfiltered);
  const float acceleration = setting != 0.f ? setting * skRadiansPerDegree : 6.981317f;
  const float now = velocity.AsRadians() * skDegreesPerRadian;
  const float change = acceleration * slow * skDegreesPerRadian * dt;
  const float slower = CMath::FastMin(CMath::FastMax(most * -skDegreesPerRadian, now - change), most * skDegreesPerRadian);
  const float faster = CMath::FastMin(CMath::FastMax(most * -skDegreesPerRadian, now + change), most * skDegreesPerRadian);
  velocity = CRelAngle::FromRadians(((most - velocity.AsRadians()) * skDegreesPerRadian > 0.f ? faster : slower) *
                                    skRadiansPerDegree);
  const float step = velocity.AsRadians() * dt;
  angle = CRelAngle::FromRadians(left >= 0.f ? step + angle.AsRadians() : angle.AsRadians() - step);
}

void UpdateLookUp_Gyro(CRelAngle& angle, const CRelAngle& target) { angle = target; }

void UpdateDisabledFreeLookDesiredUp(CTransform4f camera, float pitch, CRelAngle& target, IFilter& filter) {
  const float angle = 1.5707964f - acosf(camera.Get(1, 2)) - pitch;
  filter.UpdateForceOutput(angle, angle);
  target = CRelAngle::FromRadians(angle);
}

void UpdateDisabledLookUp(CRelAngle& velocity, CRelAngle& angle, CRelAngle& target) {
  velocity = CRelAngle::FromRadians(0.f);
  angle = target;
}

void UpdateFreeLookGyroState(const CStateManager& mgr, const CSharedAimingCursor& cursor, const CFinalInput& input,
                             float dt, SFreeLookGyroState& state) {
  state.x4_ += dt;
  const int now = IsHeld(mgr, skC_GyroFreeLook, CCommandFrame::kFM_Unfiltered) ? 1 : 0;
  if (state.x0_ != now) {
    state.x0_ = now;
    state.x4_ = 0.f;
  }
}

bool GetGyroFreelookControl(const CStateManager& mgr) {
  return IsHeld(mgr, skC_GyroFreeLook, CCommandFrame::kFM_Unfiltered);
}

float GetTurnInput(const CStateManager& mgr, const CSharedAimingCursor& cursor, const CFinalInput& input,
                   const SFreeLookGyroState& state) {
  float turn = GetAnalogInput(mgr, cursor, NControlCommands::kC_TurnLeft, input, CCommandFrame::kFM_Filtered);
  turn -= GetAnalogInput(mgr, cursor, NControlCommands::kC_TurnRight, input, CCommandFrame::kFM_Filtered);
  if (state.x0_ == 1) {
    turn -= ComputeAnalogInput(mgr, cursor, NControlCommands::kC_LookYaw, input, CCommandFrame::kFM_Filtered);
  }
  return turn;
}

EAutoPitch GetDoJumpAutoPitch(const CStateManager& mgr) {
  if (IsHeld(mgr, skC_JumpAutoPitch2, CCommandFrame::kFM_Unfiltered)) {
    return kAP_Second;
  }
  return IsHeld(mgr, skC_JumpAutoPitch1, CCommandFrame::kFM_Unfiltered) ? kAP_First : kAP_Off;
}

EAutoPitch GetDoMovementAutoPitch(const CStateManager& mgr) {
  if (IsHeld(mgr, skC_MovementAutoPitch2, CCommandFrame::kFM_Unfiltered)) {
    return kAP_Second;
  }
  return IsHeld(mgr, skC_MovementAutoPitch1, CCommandFrame::kFM_Unfiltered) ? kAP_First : kAP_Off;
}

bool GetGunFollowsPointer(const CStateManager& mgr) {
  return IsHeld(mgr, NControlCommands::kC_ShowPointerCenter, CCommandFrame::kFM_Unfiltered);
}

float GetFreeLookSpeed(const CStateManager& mgr, float speed) {
  return GetAnalog(mgr, skC_FreeLookSpeed, mgr.GetFinalInput(), CCommandFrame::kFM_Unfiltered) * speed;
}

bool ShouldLevelToTerrain(const CStateManager& mgr) {
  return IsHeld(mgr, skC_LevelToTerrain, CCommandFrame::kFM_Unfiltered);
}

bool DisableTriggerPitchHints(const CStateManager& mgr) {
  return IsHeld(mgr, skC_NoTriggerPitchHints, CCommandFrame::kFM_Unfiltered);
}

bool GetUseShortFreeLookLeftArmDelay(const CStateManager& mgr) {
  return IsHeld(mgr, skC_ShortLeftArmDelay, CCommandFrame::kFM_Unfiltered);
}

} // namespace NSharedPlayerControls
