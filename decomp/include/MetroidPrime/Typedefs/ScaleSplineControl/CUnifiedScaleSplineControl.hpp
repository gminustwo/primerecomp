#pragma once

#include "MetroidPrime/ScriptLoader/SLdrUnifiedScaleSplineControl.hpp"
#include "MetroidPrime/Typedefs/ScaleSplineControl/IScaleSplineControl.hpp"

// The same scale for all axes.
class CUnifiedScaleSplineControl : public IScaleSplineControl {
public:
  CUnifiedScaleSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CUnifiedScaleSplineControl() override;

  TYPEDEF_CLASS(UnifiedScaleSplineControl);

  bool CalculateScale(const CStateManager& mgr, const CSplineMotionGOC& motion, CVector3f& scale) const override;
  bool HasUserDefinedMaxTime() const override;
  float CalculateMaxTime() const override;

private:
  const SLdrUnifiedScaleSplineControl& GetData() const {
    return static_cast< const SLdrUnifiedScaleSplineControl& >(*mProperties);
  }
};
CHECK_SIZEOF(CUnifiedScaleSplineControl, 0x18);
