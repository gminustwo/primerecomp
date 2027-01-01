#pragma once

#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaypointSpeedControl.hpp"
#include "MetroidPrime/Typedefs/SplineAdvancementControl/ISplineAdvancementControl.hpp"

// The waypoints of the path say how fast it goes.
class CWaypointSpeedControl : public ISplineAdvancementControl {
public:
  CWaypointSpeedControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CWaypointSpeedControl() override;

  TYPEDEF_CLASS(WaypointSpeedControl);

  void Configure(CStateManager& mgr, const CMotionSpline& path, const TUniqueId& pathControlId) override;
  void Reset(CStateManager& mgr) override;
  void Advance(CStateManager& mgr, float dt) override;
  float CalculateDeltaPercentage(float dt) const override;
  float GetCurrentLengthPercentage() const override;
  NGameSpline::EDirection GetCurrentDirection() const override;
  void SetCurrentDirection(NGameSpline::EDirection direction) override;
  // Does nothing any more.
  virtual void ProcessLegacyScriptData(const CMayaSpline& speed, float a, float b, NGameSpline::EDirection direction);

private:
  const SLdrWaypointSpeedControl& GetData() const {
    return static_cast< const SLdrWaypointSpeedControl& >(*mProperties);
  }

  CMayaSpline mSpeed; // by length
  float mLength;
  float mPercentage;
  NGameSpline::EDirection mDirection;
  bool mClosed;
};
CHECK_SIZEOF(CWaypointSpeedControl, 0x60);
