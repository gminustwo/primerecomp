#pragma once

#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMapUtilsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"

// What the map of a world and the map of all worlds do alike with the player's input. The game has it in both.
namespace NMapInputMP1 {

static inline float get_analog(const CStateManager& mgr, const CFinalInput& input, NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                              CCommandFrame::kFM_Filtered);
}

static inline bool get_held(const CStateManager& mgr, const CFinalInput& input, NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                   CCommandFrame::kFM_Filtered);
}

// From 0 to a full turn.
static inline float wrap_degrees(const CRelAngle& angle) {
  const float radians = angle.AsRadians();
  const float rest = radians - float(int(radians * 0.15915494f)) * 6.2831855f;
  return CRelAngle::FromRadians(rest < 0.f ? rest + 6.2831855f : rest).AsDegrees();
}

static inline bool is_near_zero(float value) { return __builtin_fabsf(value) < 1e-5f; }

static inline void rotate_camera(float right, float up, NGuiMapFormat::CMapRenderState& state) {
  const CEulerAngles angles = CEulerAngles::FromQuaternion(state.mCameraOrientation, CEulerAngles::kN_Yes);
  const float yaw = right + wrap_degrees(angles.GetYaw());
  const float pitch = CMath::Clamp(0.f, up + wrap_degrees(angles.GetPitch()), 89.f);
  const CRelAngle roll = CRelAngle::FromRadians(0.f);
  state.mCameraOrientation = CQuaternion::Multiply(
      CQuaternion::Multiply(CQuaternion::RollRotation(roll), CQuaternion::YawRotation(CRelAngle::FromDegrees(yaw))),
      CQuaternion::PitchRotation(CRelAngle::FromDegrees(pitch)));
}

// Whether the distance changes.
static inline bool zoom_camera(const CStateManager& mgr, const CFinalInput& input, const float& nearest,
                               const float& farthest, NGuiMapFormat::CMapRenderState& state) {
  const bool in = get_held(mgr, input, NControlCommands::kC_MapZoomIn);
  const bool out = get_held(mgr, input, NControlCommands::kC_MapZoomOut);
  if (in == out) {
    return false;
  }
  const float distance = (in ? -60.f : 60.f) * input.GetDeltaTime() * gpTweakAutoMapper->mZoomUnitsPerFrame +
                         state.mCameraDistance;
  state.mCameraDistance = CMath::Clamp(nearest, distance, farthest);
  return true;
}

// Gives the way the camera looks.
static inline CMatrix3f move_camera(const CFinalInput& input, float right, float forward,
                                    NGuiMapFormat::CMapRenderState& state) {
  const CMatrix3f camera = state.mCameraOrientation.BuildTransform();
  const float frames = input.GetDeltaTime() * 60.f;
  const float speed = NMapUtilsMP1::get_camera_speed(state);
  state.mAreaPoint += camera * (CVector3f(right, forward, 0.f) * frames * speed);
  return camera;
}

// Whether it gets there.
static inline bool move_camera_to(const CVector3f& target, float speed, NGuiMapFormat::CMapRenderState& state) {
  const CVector3f way = target - state.mAreaPoint;
  const float distance = way.Magnitude();
  if (!(distance < speed)) {
    state.mAreaPoint = way * (speed / distance) + state.mAreaPoint;
    return false;
  }
  state.mAreaPoint = target;
  return true;
}

} // namespace NMapInputMP1
