#include "MetroidPrime/Cameras/NCameraState.hpp"

static const float skLookAtTolerance = 1.9073486e-6f;

void NCameraState::set_look_at_position(const CVector3f& position, SCameraState& state,
                                        const CVector3f& up) {
  const CVector3f eye = state.mTransform.GetTranslation();
  if ((position - eye).IsNormalizable()) {
    state.mDesiredLookAtPosition = position;
    state.mTransform = CTransform4f::LookAt(eye, position, up, skLookAtTolerance);
  }
}

void NCameraState::set_desired_position(const CVector3f& position, SCameraState& state) {
  state.mDesiredPosition = position;
}

void NCameraState::set_translation_adjust_for_look_at(const CVector3f& position,
                                                      SCameraState& state, const CVector3f& up) {
  if (state.mDesiredLookAtPosition.valid()) {
    state.mTransform =
        CTransform4f::LookAt(position, *state.mDesiredLookAtPosition, up, skLookAtTolerance);
  } else {
    state.mTransform.SetTranslation(position);
  }
}

CVector3f NCameraState::get_desired_position(const SCameraState& state) {
  return state.mDesiredPosition.valid() ? *state.mDesiredPosition
                                        : state.mTransform.GetTranslation();
}

CVector3f NCameraState::get_desired_lookat_position(const SCameraState& state) {
  if (state.mDesiredLookAtPosition.valid()) {
    return *state.mDesiredLookAtPosition;
  }
  return state.mTransform.GetTranslation() + state.mTransform.GetColumn(2) * 10.f;
}

SCameraState NCameraState::setup_next_state(const SCameraState& state) {
  SCameraState result(state);
  result.mFreelookAngles.clear();
  result.mDesiredPosition.clear();
  result.mDesiredLookAtPosition.clear();
  result.mNeedsReset = false;
  result.mFreelookDone = false;
  result.mFreelook = false;
  result.mFinished = false;
  result.mTargetInCombat = false;
  return result;
}
