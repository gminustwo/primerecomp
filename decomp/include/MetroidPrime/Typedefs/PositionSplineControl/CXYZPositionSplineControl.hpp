#pragma once

#include "MetroidPrime/ScriptLoader/SLdrXYZPositionSplineControl.hpp"
#include "MetroidPrime/Typedefs/PositionSplineControl/IPositionSplineControl.hpp"

// A spline for each axis.
class CXYZPositionSplineControl : public IPositionSplineControl {
public:
  CXYZPositionSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CXYZPositionSplineControl() override;

  TYPEDEF_CLASS(XYZPositionSplineControl);

  CVector3f CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                              const CTransform4f& initialXf, const CTransform4f& xf,
                              ERequestFinalPosition requestFinal) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const override;

private:
  const SLdrXYZPositionSplineControl& GetData() const {
    return static_cast< const SLdrXYZPositionSplineControl& >(*mProperties);
  }
};
CHECK_SIZEOF(CXYZPositionSplineControl, 0x18);
