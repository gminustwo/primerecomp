#include "MetroidPrime/Typedefs/SplineAdvancementControl/CWaypointSpeedControl.hpp"

#include "Kyoto/Math/CMotionSpline.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"

// By ELdrWaypointSpeedInterpolationMode
static const CMayaSplineKnot::ETangentType skTangentTypes[] = {
    CMayaSplineKnot::kTT_Flat,
    CMayaSplineKnot::kTT_Linear,
    CMayaSplineKnot::kTT_Step,
};

CWaypointSpeedControl::CWaypointSpeedControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ISplineAdvancementControl(properties)
, mLength(0.f)
, mPercentage(0.f)
, mDirection(NGameSpline::kD_Forward)
, mClosed(false) {}

CWaypointSpeedControl::~CWaypointSpeedControl() {}

TYPEDEF_CLASS_SOURCE(WaypointSpeedControl, 0xd09b6eae)
TYPEDEF_CLASS_BUILDS(WaypointSpeedControl, SplineAdvancementControl)

void CWaypointSpeedControl::Configure(CStateManager& mgr, const CMotionSpline& path, const TUniqueId& pathControlId) {
  mLength = path.GetLength();
  mClosed = path.IsClosed();
  if (const CPathControlGOC* pathControl =
          CPathControlGOC::CastToPtr(mgr.ObjectManager().ComponentById(pathControlId))) {
    CMayaSpline::KnotVector knots;
    NGameSpline::calculate_speed_knots_from_waypoints(mgr.GetObjectManager(), pathControl->GetWaypointIds(), path,
                                                      knots, skTangentTypes[GetData().mWaypointSpeedInterpolationMode]);
    if (!knots.empty()) {
      mSpeed = CMayaSpline(rstl::move(knots), -3.4028235e38f, 3.4028235e38f, CMayaSpline::kCM_None,
                           CMayaSpline::kIT_Constant, CMayaSpline::kIT_Constant);
    }
  }
}

void CWaypointSpeedControl::Reset(CStateManager& mgr) {
  mPercentage = GetData().mInitialPercentage;
  mDirection = NGameSpline::EDirection(GetData().mSplineAdvancementDirection);
}

void CWaypointSpeedControl::Advance(CStateManager& mgr, float dt) {
  if (mLength > 0.f) {
    mPercentage = CalculateDeltaPercentage(dt) + mPercentage;
    NGameSpline::wrap_motion_percent_direction(mPercentage, mDirection, mClosed);
  }
}

float CWaypointSpeedControl::CalculateDeltaPercentage(float dt) const {
  if (mLength > 0.f) {
    const float speed = mSpeed.EvaluateAt(mLength * mPercentage, nullptr);
    return (mDirection == NGameSpline::kD_Forward ? speed * dt : -(speed * dt)) / mLength;
  }
  return 0.f;
}

float CWaypointSpeedControl::GetCurrentLengthPercentage() const { return mPercentage; }

NGameSpline::EDirection CWaypointSpeedControl::GetCurrentDirection() const { return mDirection; }

void CWaypointSpeedControl::SetCurrentDirection(NGameSpline::EDirection direction) { mDirection = direction; }

void CWaypointSpeedControl::ProcessLegacyScriptData(const CMayaSpline& speed, float a, float b,
                                                    NGameSpline::EDirection direction) {}
