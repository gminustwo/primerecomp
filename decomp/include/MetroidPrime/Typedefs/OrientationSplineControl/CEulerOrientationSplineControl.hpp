#pragma once

#include "MetroidPrime/ScriptLoader/SLdrEulerOrientationSplineControl.hpp"
#include "MetroidPrime/Typedefs/OrientationSplineControl/IOrientationSplineControl.hpp"

// A spline for the turn around each axis.
class CEulerOrientationSplineControl : public IOrientationSplineControl {
public:
  CEulerOrientationSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CEulerOrientationSplineControl() override;

  TYPEDEF_CLASS(EulerOrientationSplineControl);

  void CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context, const CTransform4f& initialXf,
                         const CTransform4f& xf, ERequestFinalRotation requestFinal,
                         CAxisAngle& rotation) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const override;
  bool SupportsRotationAsAngularVelocity() const override;

private:
  const SLdrEulerOrientationSplineControl& GetData() const {
    return static_cast< const SLdrEulerOrientationSplineControl& >(*mProperties);
  }
};
CHECK_SIZEOF(CEulerOrientationSplineControl, 0x18);
