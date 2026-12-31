#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"

class CGameCamera;
class CStateManager;
struct SCameraState;

// What ICameraDataInput's classes measure with.
namespace NCameraDataInput {

// The names are guesses. All but the first count along one axis, back as a negative number.
enum EDisplacementType : int {
  kDT_Distance,
  kDT_WorldUp,
  kDT_WorldRight,
  kDT_WorldForward,
  kDT_CameraUp,
  kDT_CameraRight,
  kDT_CameraForward,
};

enum EPositionType : int {
  kPT_Origin,
  kPT_CameraHint,
  kPT_LinkedObject,
  kPT_LookAtTarget,
};

float get_displacement(const CStateManager& mgr, const SCameraState& state,
                       const CVector3f& offset, EDisplacementType type);
rstl::optional_object< CVector3f > get_position(const CStateManager& mgr,
                                                const CGameCamera& camera,
                                                const SCameraState& state, EPositionType type);

} // namespace NCameraDataInput
