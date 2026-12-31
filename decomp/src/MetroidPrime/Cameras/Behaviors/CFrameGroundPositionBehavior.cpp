#include "MetroidPrime/Cameras/Behaviors/CFrameGroundPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/NGameSpline.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameGroundPositionBehaviorData.hpp"

enum EPathCompareObject { kPCO_Camera, kPCO_Target }; // the names are guesses

CFrameGroundPositionBehavior::CFrameGroundPositionBehavior(
    const SLdrFrameGroundPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FrameGroundPosition), mData(data), mTracking(nullptr) {}

CFrameGroundPositionBehavior::~CFrameGroundPositionBehavior() {}

void CFrameGroundPositionBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  mTracking = static_cast< const CSidescrollerTrackingBehavior* >(
      camera.GetCameraBehaviorByType(NCameraData::kCBT_SidescrollerTracking));
}

void CFrameGroundPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                         SCameraState& state) {
  mBottom.clear();
  ComputeDesiredPosition(mgr, camera, state);
}

void CFrameGroundPositionBehavior::ComputeDesiredPosition(CStateManager& mgr,
                                                          const CGameCamera& camera,
                                                          SCameraState& state) {
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject);
  if (target == nullptr) {
    return;
  }
  const NCameraTarget::CTargetMotion& motion = target->GetTargetMotion();
  const CVector3f right = -state.mTransform.GetColumn(0);
  const float height = NCameraData::get_verticalscreensize_at_distance(
      state.mVerticalFov,
      CVector3f::Dot(state.mTransform.GetColumn(2),
                     motion.GetPosition() - state.mTransform.GetColumn(3)));
  const float ground = motion.GetLowestHeight();
  float lowest = ground;
  if (mTracking != nullptr && mTracking->GetMultiplayerInfo().HasOtherTargets()) {
    lowest = CMath::FastMin(mTracking->GetMultiplayerInfo().GetBounds().GetMinPoint().GetY(),
                            ground);
  }
  const CVector3f compare = GetPathComparisonPosition(mgr, state);

  bool hasCeiling = false;
  float ceiling = 0.f;
  if (!mData.mIgnorePathLimits) {
    if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Ceiling)) {
      ceiling =
          NGameSpline::find_nearest_position_on_spline(path->GetSpline(), compare, right).GetY();
      hasCeiling = true;
    }
  }

  float bottom;
  if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_FrameBottom)) {
    const float pathBottom =
        NGameSpline::find_nearest_position_on_spline(path->GetSpline(), compare, right).GetY();
    bottom = CMath::FastMin(pathBottom, ground);
    float frame = height;
    if (const CPathControlGOC* top = camera.GetCameraPath(mgr, NCameraData::kCPT_FrameTop)) {
      float pathTop =
          NGameSpline::find_nearest_position_on_spline(top->GetSpline(), compare, right).GetY();
      if (hasCeiling) {
        pathTop = CMath::FastMin(pathTop, ceiling);
      }
      frame = CMath::FastMax(height, pathTop - pathBottom);
    }
    bottom += CMath::FastMax(mData.mHeightAboveGround - (bottom + frame - ground), 0.f);
    if (mBottom.valid() && bottom < *mBottom) {
      // Not down in midair while there is room above the target.
      float groundHeight = 0.f;
      if (!target->IsConsideredOnGround(mgr, groundHeight)) {
        const float top = height + *mBottom;
        if (mData.mHeightAboveGround > top - target->GetLookAtPosition(mgr, camera).GetY()) {
          bottom = *mBottom;
        }
      }
    }
    const float limit = CMath::Clamp(lowest - mData.mDepthBelowGround,
                                     ground + mData.mHeightAboveGround - frame,
                                     ground - mData.mDepthBelowGround);
    bottom = CMath::FastMin(bottom, limit);
    if (mBottom.valid()) {
      float groundHeight = 0.f;
      if (!target->IsConsideredOnGround(mgr, groundHeight) &&
          target->GetTargetMotion().GetDisplacement(NCameraTarget::kIPM_Yes).GetY() > 0.f &&
          bottom < *mBottom) {
        bottom = *mBottom;
      }
    }
    if (hasCeiling) {
      bottom = CMath::FastMin(bottom, ceiling - frame);
    }
    if (!mData.mIgnorePathLimits) {
      if (const CPathControlGOC* floor = camera.GetCameraPath(mgr, NCameraData::kCPT_Floor)) {
        bottom = CMath::FastMax(
            bottom,
            NGameSpline::find_nearest_position_on_spline(floor->GetSpline(), compare, right)
                .GetY());
      }
    }
  } else {
    bottom = ground - 2.75f;
  }
  mBottom = bottom;
  state.mTransform.SetTranslation(CVector3f(state.mTransform.Get(0, 3), height * 0.5f + bottom,
                                            state.mTransform.Get(2, 3)));
}

void CFrameGroundPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                             const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CFrameGroundPositionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                          SCameraState& state) {
  ComputeDesiredPosition(mgr, camera, state);
}

CVector3f
CFrameGroundPositionBehavior::GetPathComparisonPosition(const CStateManager& mgr,
                                                        const SCameraState& state) const {
  if (EPathCompareObject(mData.mFrameGroundPathCompareObject) == kPCO_Target) {
    if (const ICameraTargetGOC* target =
            CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject)) {
      return target->GetTargetMotion().GetPosition();
    }
  }
  return state.mTransform.GetColumn(3);
}
