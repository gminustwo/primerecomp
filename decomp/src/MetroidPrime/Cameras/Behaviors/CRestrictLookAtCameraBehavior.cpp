#include "MetroidPrime/Cameras/Behaviors/CRestrictLookAtCameraBehavior.hpp"

#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRestrictLookAtBehaviorData.hpp"

CRestrictLookAtCameraBehavior::CRestrictLookAtCameraBehavior(
    const SLdrRestrictLookAtBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_RestrictLookAt), mData(data) {}

CRestrictLookAtCameraBehavior::~CRestrictLookAtCameraBehavior() {}

void CRestrictLookAtCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  NCameraBehaviorHelpers::BuildBehaviors(mData.mBehavior, mBehaviors);
  NCameraBehaviorHelpers::InitializeBehaviors(mBehaviors, mgr, camera);
}

void CRestrictLookAtCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                          SCameraState& state) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    const CVector3f from = NCameraState::get_desired_lookat_position(state);
    (*it)->Reset(mgr, camera, state);
    RestrictLookAt(from, state);
  }
}

// Takes back what moved in the directions that are not allowed.
void CRestrictLookAtCameraBehavior::RestrictLookAt(const CVector3f& from, SCameraState& state) {
  NCameraState::set_look_at_position(
      NCameraBehaviorHelpers::RestrictMotion(mData, state, from,
                                             NCameraState::get_desired_lookat_position(state)),
      state, CVector3f::skUpVector);
}

void CRestrictLookAtCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                              const CGameCamera& camera, SCameraState& state) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    const CVector3f before = NCameraState::get_desired_lookat_position(state);
    (*it)->ResetFrom(mgr, from, camera, state);
    RestrictLookAt(before, state);
  }
}

void CRestrictLookAtCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                           SCameraState& state) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    const CVector3f from = NCameraState::get_desired_lookat_position(state);
    (*it)->Update(mgr, dt, camera, state);
    RestrictLookAt(from, state);
  }
}

void CRestrictLookAtCameraBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                                 const CGameCamera& camera) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    (*it)->ProcessInput(mgr, input, camera);
  }
}
