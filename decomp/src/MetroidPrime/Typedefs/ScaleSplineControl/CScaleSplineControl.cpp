#include "MetroidPrime/Typedefs/ScaleSplineControl/CScaleSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CScaleSplineControl::CScaleSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScaleSplineControl(properties) {}

CScaleSplineControl::~CScaleSplineControl() {}

TYPEDEF_CLASS_SOURCE(ScaleSplineControl, 0x198cb0a2)
TYPEDEF_CLASS_BUILDS(ScaleSplineControl, ScaleSplineControl)

bool CScaleSplineControl::CalculateScale(const CStateManager& mgr, const CSplineMotionGOC& motion,
                                         CVector3f& scale) const {
  const float time = motion.GetTime();
  scale = NSplineMotionUtils::CalculateScaleSplineControl(scale, GetData().mX, GetData().mY, GetData().mZ, time);
  return true;
}

float CScaleSplineControl::CalculateMaxTime() const {
  const float maxTime = CMath::FastMax(GetData().mX.GetMaxTime(), GetData().mY.GetMaxTime());
  return CMath::FastMax(maxTime, GetData().mZ.GetMaxTime());
}

bool CScaleSplineControl::HasUserDefinedMaxTime() const { return true; }
