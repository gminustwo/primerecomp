#include "MetroidPrime/Typedefs/OrientationSplineControl/IOrientationSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"

IOrientationSplineControl::IOrientationSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IOrientationSplineControl::~IOrientationSplineControl() {}

TYPEDEF_INTERFACE_SOURCE(OrientationSplineControl)

void IOrientationSplineControl::Update(CStateManager& mgr, const ISplineMotionContext& context) {}

float IOrientationSplineControl::CalculateActualTime(const CStateManager& mgr,
                                                     const ISplineMotionContext& context) const {
  const float duration = context.GetDuration();
  return CMath::FastMin(duration, CalculateMaxTime(mgr, context));
}
