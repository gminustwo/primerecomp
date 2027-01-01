#include "MetroidPrime/Typedefs/SplineAdvancementControl/CPositionAtTimeSplineControl.hpp"

#include "Kyoto/Math/CMotionSpline.hpp"

CPositionAtTimeSplineControl::CPositionAtTimeSplineControl(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ISplineAdvancementControl(properties)
, mTimeScale(1.f)
, mPercentage(0.f)
, mDirection(NGameSpline::kD_Forward)
, mClosed(false) {}

CPositionAtTimeSplineControl::~CPositionAtTimeSplineControl() {}

TYPEDEF_CLASS_SOURCE(PositionAtTimeSplineControl, 0xba393d16)
TYPEDEF_CLASS_BUILDS(PositionAtTimeSplineControl, SplineAdvancementControl)

void CPositionAtTimeSplineControl::Configure(CStateManager& mgr, const CMotionSpline& path,
                                             const TUniqueId& pathControlId) {
  mClosed = path.IsClosed();
  mTimeScale = 1.f / GetData().mDuration;
}

void CPositionAtTimeSplineControl::Reset(CStateManager& mgr) {
  mPercentage = GetData().mInitialTime * mTimeScale;
  mDirection = NGameSpline::EDirection(GetData().mSplineAdvancementDirection);
}

void CPositionAtTimeSplineControl::Advance(CStateManager& mgr, float dt) {
  mPercentage = CalculateDeltaPercentage(dt) + mPercentage;
  NGameSpline::wrap_motion_percent_direction(mPercentage, mDirection, mClosed);
}

float CPositionAtTimeSplineControl::CalculateDeltaPercentage(float dt) const {
  return (mDirection == NGameSpline::kD_Forward ? mTimeScale : -mTimeScale) * dt;
}

float CPositionAtTimeSplineControl::GetCurrentLengthPercentage() const {
  return GetData().mSpline.EvaluateAt(mPercentage, nullptr);
}

NGameSpline::EDirection CPositionAtTimeSplineControl::GetCurrentDirection() const { return mDirection; }

void CPositionAtTimeSplineControl::SetCurrentDirection(NGameSpline::EDirection direction) { mDirection = direction; }
