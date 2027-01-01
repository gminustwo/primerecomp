#include "MetroidPrime/Cameras/Behaviors/CFramingEnforcementBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/NCameraBehaviorHelpers.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/NGameSpline.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFramingEnforcementBehaviorData.hpp"
#include "libm.h"

using namespace NCameraBehaviorHelpers;

CFramingEnforcementBehavior::CFramingEnforcementBehavior(
    const SLdrFramingEnforcementBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FramingEnforcement), mData(data) {}

CFramingEnforcementBehavior::~CFramingEnforcementBehavior() {}

void CFramingEnforcementBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                        SCameraState& state) {
  EnforceScreenspaceRules(mgr, camera, state);
}

void CFramingEnforcementBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                            const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CFramingEnforcementBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                         SCameraState& state) {
  Reset(mgr, camera, state);
}

// How far the camera has to go one way: all of it, or to the middle when the other side needs more
// room than there is.
static inline float GetCorrection(float excess, float otherExcess) {
  return CMath::FastFSel(excess + otherExcess, (excess - otherExcess) * 0.5f, excess);
}

// Moves the camera so that the frame doesn't go over the paths that stand for the edges of the
// level.
void CFramingEnforcementBehavior::EnforceScreenspaceRules(const CStateManager& mgr,
                                                          const CGameCamera& camera,
                                                          SCameraState& state) {
  CVector3f position = GetPosition(state);
  const CVector3f right = GetRight(state);
  const CVector3f up = GetUp(state);
  const float aspect = mgr.GetDisplayManager()->GetAspectRatio();
  const float tangent = tanf(
      NCameraData::convert_verticalFOV_to_horizontalFOV(camera.GetVerticalFOV(), aspect)
          .AsRadians() *
      0.5f);

  if (mData.mEnforceSides) {
    float left = -3.4028235e38f;
    float rightExcess = -3.4028235e38f;
    if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Sides)) {
      const CMotionSpline& spline = path->GetSpline();
      const CVector3f nearest =
          NGameSpline::find_nearest_position_on_spline(spline, position, GetRight(state));
      const CVector3f local = state.mTransform.TransposeRotate(nearest - position);
      const float halfWidth = tangent * local.GetZ();
      const CVector3f start = NGameSpline::calculate_position_at_length(spline, 0.f);
      const CVector3f end = NGameSpline::calculate_position_at_length(spline, spline.GetLength());
      left = halfWidth - (CVector3f::Dot(nearest - start, right) - local.GetX());
      rightExcess = halfWidth - (local.GetX() + CVector3f::Dot(right, end - nearest));
    } else {
      if (const CPathControlGOC* wall = camera.GetCameraPath(mgr, NCameraData::kCPT_LeftWall)) {
        const CVector3f local = state.mTransform.TransposeRotate(
            NGameSpline::find_nearest_position_on_spline(wall->GetSpline(), position, up) -
            position);
        left = tangent * local.GetZ() - local.GetX();
      }
      if (const CPathControlGOC* wall = camera.GetCameraPath(mgr, NCameraData::kCPT_RightWall)) {
        const CVector3f local = state.mTransform.TransposeRotate(
            NGameSpline::find_nearest_position_on_spline(wall->GetSpline(), position, up) -
            position);
        rightExcess = local.GetX() + tangent * local.GetZ();
      }
    }
    if (rightExcess > 0.f) {
      position = position - right * GetCorrection(rightExcess, left);
    } else if (left > 0.f) {
      position = right * GetCorrection(left, rightExcess) + position;
    }
  }

  if (mData.mEnforceHeight) {
    const float heightPerWidth = FastReciprocalF(aspect);
    if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Ceiling)) {
      const CVector3f offset =
          NGameSpline::find_nearest_position_on_spline(path->GetSpline(), position, right) -
          position;
      const float excess =
          heightPerWidth *
              (tangent * __builtin_fabsf(CVector3f::Dot(offset, GetForward(state)))) -
          CVector3f::Dot(offset, up);
      if (excess > 0.f) {
        position = position - up * excess;
      }
    }
    if (const CPathControlGOC* path = camera.GetCameraPath(mgr, NCameraData::kCPT_Floor)) {
      const CVector3f offset =
          NGameSpline::find_nearest_position_on_spline(path->GetSpline(), position, right) -
          position;
      const float excess =
          heightPerWidth *
              (tangent * __builtin_fabsf(CVector3f::Dot(offset, GetForward(state)))) -
          CVector3f::Dot(offset, -up);
      if (excess > 0.f) {
        position = position + up * excess;
      }
    }
  }
  state.mTransform.SetTranslation(position);
}
