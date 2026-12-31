#include "MetroidPrime/NPositionSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/Typedefs/PositionSplineControl/IPositionSplineControl.hpp"

float NPositionSplineControl::CalculateActualTime(const IPositionSplineControl& control, const CStateManager& mgr,
                                                  const ISplineMotionContext& context) {
  const float duration = context.GetDuration();
  return CMath::FastMin(duration, control.CalculateMaxTime(mgr, context));
}
