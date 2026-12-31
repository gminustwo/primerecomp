#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAdoptSplineOrientationSplineControl.hpp"
#include "MetroidPrime/Typedefs/OrientationSplineControl/IOrientationSplineControl.hpp"

// Turned as the path of the motion is.
class CAdoptSplineOrientationSplineControl : public IOrientationSplineControl {
public:
  CAdoptSplineOrientationSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAdoptSplineOrientationSplineControl() override;

  TYPEDEF_CLASS(AdoptSplineOrientationSplineControl);

  void CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context, const CTransform4f& initialXf,
                         const CTransform4f& xf, ERequestFinalRotation requestFinal,
                         CAxisAngle& rotation) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const override;
  bool SupportsRotationAsAngularVelocity() const override;

private:
  const SLdrAdoptSplineOrientationSplineControl& GetData() const {
    return static_cast< const SLdrAdoptSplineOrientationSplineControl& >(*mProperties);
  }

  mutable float x18_;
};
CHECK_SIZEOF(CAdoptSplineOrientationSplineControl, 0x20);
