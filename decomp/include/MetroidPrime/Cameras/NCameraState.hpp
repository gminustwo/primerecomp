#pragma once

#include "MetroidPrime/Cameras/SCameraState.hpp"

namespace NCameraState {

// Changes nothing when the camera is right there.
void set_look_at_position(const CVector3f& position, SCameraState& state, const CVector3f& up);
void set_desired_position(const CVector3f& position, SCameraState& state);
// Keeps looking at the desired position, if there is one.
void set_translation_adjust_for_look_at(const CVector3f& position, SCameraState& state,
                                        const CVector3f& up);
CVector3f get_desired_position(const SCameraState& state);
CVector3f get_desired_lookat_position(const SCameraState& state);
// What a frame starts with.
SCameraState setup_next_state(const SCameraState& state);

} // namespace NCameraState
