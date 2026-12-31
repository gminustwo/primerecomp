#include "MetroidPrime/Cameras/Behaviors/CSidescrollPositionBehavior.hpp"

#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/NGameSpline.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSidescrollPositionBehaviorData.hpp"

using namespace NCameraBehaviorHelpers;

// Of what moved since then only the part along an axis stays.
static inline void KeepMotionAlong(const CVector3f& axis, const CVector3f& from,
                                   SCameraState& state) {
  state.mTransform.SetTranslation(from + axis * CVector3f::Dot(axis, GetPosition(state) - from));
}

CSidescrollPositionBehavior::CSidescrollPositionBehavior(
    const SLdrSidescrollPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_SidescrollPosition)
, mData(data)
, x18_(0)
, mVerticalType(kVBT_Default)
, mTimeSinceSwitch(0.f)
, mVertical(1) {}

CSidescrollPositionBehavior::~CSidescrollPositionBehavior() {}

void CSidescrollPositionBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  CCameraBehavior::Initialize(mgr, camera);
  BuildBehaviors(mData.mHorizontalBehavior, mHorizontal);
  BuildBehaviors(mData.mVerticalBehavior, mVertical[kVBT_Default]);
  InitializeBehaviors(mHorizontal, mgr, camera);
  for (TBehaviors& behaviors : mVertical) {
    InitializeBehaviors(behaviors, mgr, camera);
  }
}

void CSidescrollPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                        SCameraState& state) {
  x18_ = 0;
  CTransform4f xf = state.mTransform;
  if (const ICameraTargetGOC* target =
          CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
    xf = target->GetTransform(mgr);
  }
  SnapToCameraPath(mgr, camera, xf, state);
  const CVector3f before = GetPosition(state);
  for (TBehaviors::iterator it = mHorizontal.begin(); it != mHorizontal.end(); ++it) {
    (*it)->Reset(mgr, camera, state);
  }
  KeepMotionAlong(GetRight(state), before, state);
  SnapToCameraPath(mgr, camera, state.mTransform, state);
  mVerticalType = kVBT_Default;
  mTimeSinceSwitch = 0.f;
  const CVector3f start = GetPosition(state);
  for (TBehaviors::iterator it = mVertical[mVerticalType].begin();
       it != mVertical[mVerticalType].end(); ++it) {
    (*it)->Reset(mgr, camera, state);
  }
  KeepMotionAlong(GetUp(state), start, state);
}

// Onto the path, but not up or down.
void CSidescrollPositionBehavior::SnapToCameraPath(const CStateManager& mgr,
                                                   const CGameCamera& camera,
                                                   const CTransform4f& from, SCameraState& state) {
  if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Position)) {
    const CVector3f position = NGameSpline::find_nearest_position_on_spline(
        path->GetSpline(), from.GetColumn(3), GetRight(state));
    state.mTransform.SetTranslation(
        CVector3f(position.GetX(), state.mTransform.Get(1, 3), position.GetZ()));
  }
}

void CSidescrollPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                            const CGameCamera& camera, SCameraState& state) {
  x18_ = 0;
  SnapToCameraPath(mgr, camera, from.GetState().mTransform, state);
  const CVector3f before = GetPosition(state);
  for (TBehaviors::iterator it = mHorizontal.begin(); it != mHorizontal.end(); ++it) {
    (*it)->ResetFrom(mgr, from, camera, state);
  }
  KeepMotionAlong(GetRight(state), before, state);
  SnapToCameraPath(mgr, camera, state.mTransform, state);
  mVerticalType = kVBT_Default;
  mTimeSinceSwitch = 0.f;
  const CVector3f start = GetPosition(state);
  for (TBehaviors::iterator it = mVertical[mVerticalType].begin();
       it != mVertical[mVerticalType].end(); ++it) {
    (*it)->ResetFrom(mgr, from, camera, state);
  }
  KeepMotionAlong(GetUp(state), start, state);
}

void CSidescrollPositionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                         SCameraState& state) {
  const CVector3f before = GetPosition(state);
  for (TBehaviors::iterator it = mHorizontal.begin(); it != mHorizontal.end(); ++it) {
    (*it)->Update(mgr, dt, camera, state);
  }
  KeepMotionAlong(GetRight(state), before, state);
  SnapToCameraPath(mgr, camera, state.mTransform, state);
  SwitchToBehavior(mgr, camera, DetermineBestBehavior(mgr, state, dt), state);
  const CVector3f start = GetPosition(state);
  for (TBehaviors::iterator it = mVertical[mVerticalType].begin();
       it != mVertical[mVerticalType].end(); ++it) {
    (*it)->Update(mgr, dt, camera, state);
  }
  KeepMotionAlong(GetUp(state), start, state);
}

CSidescrollPositionBehavior::EVerticalBehaviorType
CSidescrollPositionBehavior::DetermineBestBehavior(const CStateManager& mgr,
                                                   const SCameraState& state, float dt) {
  mTimeSinceSwitch += dt;
  EVerticalBehaviorType type = mVerticalType;
  if (CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject) != nullptr) {
    if (mVerticalType != kVBT_Default) {
      type = kVBT_Default;
    }
  }
  return type;
}

// Not more often than twice a second.
void CSidescrollPositionBehavior::SwitchToBehavior(CStateManager& mgr, const CGameCamera& camera,
                                                   EVerticalBehaviorType type,
                                                   SCameraState& state) {
  if (mVerticalType == type || !(mTimeSinceSwitch >= 0.5f) || mVertical[type].empty()) {
    return;
  }
  mVerticalType = type;
  mTimeSinceSwitch = 0.f;
  for (TBehaviors::iterator it = mVertical[mVerticalType].begin();
       it != mVertical[mVerticalType].end(); ++it) {
    (*it)->ResetFrom(mgr, camera, camera, state);
  }
}
