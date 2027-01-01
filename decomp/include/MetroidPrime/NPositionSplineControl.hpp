#pragma once

class CStateManager;
class IPositionSplineControl;
class ISplineMotionContext;

namespace NPositionSplineControl {
// When the motion ends, or the spline if that is sooner.
float CalculateActualTime(const IPositionSplineControl& control, const CStateManager& mgr,
                          const ISplineMotionContext& context);
} // namespace NPositionSplineControl
