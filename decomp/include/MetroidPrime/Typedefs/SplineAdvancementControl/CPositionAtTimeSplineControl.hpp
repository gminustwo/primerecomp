#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPositionAtTimeSplineControl.hpp"
#include "MetroidPrime/Typedefs/SplineAdvancementControl/ISplineAdvancementControl.hpp"

// A spline says where it is at every time.
class CPositionAtTimeSplineControl : public ISplineAdvancementControl {
public:
  CPositionAtTimeSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPositionAtTimeSplineControl() override;

  TYPEDEF_CLASS(PositionAtTimeSplineControl);

  void Configure(CStateManager& mgr, const CMotionSpline& path, const TUniqueId& pathControlId) override;
  void Reset(CStateManager& mgr) override;
  void Advance(CStateManager& mgr, float dt) override;
  float CalculateDeltaPercentage(float dt) const override;
  float GetCurrentLengthPercentage() const override;
  NGameSpline::EDirection GetCurrentDirection() const override;
  void SetCurrentDirection(NGameSpline::EDirection direction) override;

private:
  const SLdrPositionAtTimeSplineControl& GetData() const {
    return static_cast< const SLdrPositionAtTimeSplineControl& >(*mProperties);
  }

  float mTimeScale; // turns seconds into parts of the whole time
  float mPercentage;
  NGameSpline::EDirection mDirection;
  bool mClosed;
};
CHECK_SIZEOF(CPositionAtTimeSplineControl, 0x28);
