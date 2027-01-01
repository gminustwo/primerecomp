#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScaleSplineControl.hpp"
#include "MetroidPrime/Typedefs/ScaleSplineControl/IScaleSplineControl.hpp"

// A spline for each axis.
class CScaleSplineControl : public IScaleSplineControl {
public:
  CScaleSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScaleSplineControl() override;

  TYPEDEF_CLASS(ScaleSplineControl);

  bool CalculateScale(const CStateManager& mgr, const CSplineMotionGOC& motion, CVector3f& scale) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime() const override;

private:
  const SLdrScaleSplineControl& GetData() const { return static_cast< const SLdrScaleSplineControl& >(*mProperties); }
};
CHECK_SIZEOF(CScaleSplineControl, 0x18);
