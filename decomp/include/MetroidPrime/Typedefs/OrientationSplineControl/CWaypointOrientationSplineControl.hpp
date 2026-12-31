#pragma once

#include "MetroidPrime/ScriptLoader/SLdrWaypointOrientationSplineControl.hpp"
#include "MetroidPrime/Typedefs/OrientationSplineControl/IOrientationSplineControl.hpp"

// Turned as the waypoints of the path are.
class CWaypointOrientationSplineControl : public IOrientationSplineControl {
public:
  CWaypointOrientationSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CWaypointOrientationSplineControl() override;

  TYPEDEF_CLASS(WaypointOrientationSplineControl);

  void CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context, const CTransform4f& initialXf,
                         const CTransform4f& xf, ERequestFinalRotation requestFinal,
                         CAxisAngle& rotation) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const override;
  bool SupportsRotationAsAngularVelocity() const override;
};
CHECK_SIZEOF(CWaypointOrientationSplineControl, 0x18);
