#include "MetroidPrime/Typedefs/ScaleSplineControl/CUnifiedScaleSplineControl.hpp"

#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CUnifiedScaleSplineControl::CUnifiedScaleSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScaleSplineControl(properties) {}

CUnifiedScaleSplineControl::~CUnifiedScaleSplineControl() {}

TYPEDEF_CLASS_SOURCE(UnifiedScaleSplineControl, 0xef25d664)
TYPEDEF_CLASS_BUILDS(UnifiedScaleSplineControl, ScaleSplineControl)

bool CUnifiedScaleSplineControl::CalculateScale(const CStateManager& mgr, const CSplineMotionGOC& motion,
                                                CVector3f& scale) const {
  const float time = motion.GetTime();
  scale = NSplineMotionUtils::CalculateUnifiedScaleSplineControl(scale, GetData().mSpline, time);
  return true;
}

float CUnifiedScaleSplineControl::CalculateMaxTime() const { return GetData().mSpline.GetMaxTime(); }

bool CUnifiedScaleSplineControl::HasUserDefinedMaxTime() const { return true; }
