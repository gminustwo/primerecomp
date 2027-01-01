#include "MetroidPrime/Cameras/Behaviors/CRestrictPositionCameraBehavior.hpp"

#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRestrictPositionCameraBehaviorData.hpp"

CRestrictPositionCameraBehavior::CRestrictPositionCameraBehavior(
    const SLdrRestrictPositionCameraBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_RestrictPosition), mData(data) {}

CRestrictPositionCameraBehavior::~CRestrictPositionCameraBehavior() {}

void CRestrictPositionCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  NCameraBehaviorHelpers::BuildBehaviors(mData.mBehavior, mBehaviors);
  NCameraBehaviorHelpers::InitializeBehaviors(mBehaviors, mgr, camera);
}

void CRestrictPositionCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                            SCameraState& state) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    const CVector3f from = state.mTransform.GetColumn(3);
    (*it)->Reset(mgr, camera, state);
    RestrictMovement(from, state);
  }
}

// Takes back what moved in the directions that are not allowed.
void CRestrictPositionCameraBehavior::RestrictMovement(const CVector3f& from, SCameraState& state) {
  state.mTransform.SetTranslation(NCameraBehaviorHelpers::RestrictMotion(
      mData, state, from, state.mTransform.GetColumn(3)));
}

void CRestrictPositionCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                const CGameCamera& camera, SCameraState& state) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    const CVector3f before = state.mTransform.GetColumn(3);
    (*it)->ResetFrom(mgr, from, camera, state);
    RestrictMovement(before, state);
  }
}

void CRestrictPositionCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                             SCameraState& state) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    const CVector3f from = state.mTransform.GetColumn(3);
    (*it)->Update(mgr, dt, camera, state);
    RestrictMovement(from, state);
  }
}

void CRestrictPositionCameraBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                                   const CGameCamera& camera) {
  for (TBehaviors::iterator it = mBehaviors.begin(); it != mBehaviors.end(); ++it) {
    (*it)->ProcessInput(mgr, input, camera);
  }
}
