#include "MetroidPrime/Typedefs/OrientationSplineControl/CWaypointOrientationSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGameSplineTimeData.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CWaypointOrientationSplineControl::CWaypointOrientationSplineControl(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IOrientationSplineControl(properties) {}

CWaypointOrientationSplineControl::~CWaypointOrientationSplineControl() {}

TYPEDEF_CLASS_SOURCE(WaypointOrientationSplineControl, 0x5402f59b)
TYPEDEF_CLASS_BUILDS(WaypointOrientationSplineControl, OrientationSplineControl)

void CWaypointOrientationSplineControl::CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context,
                                                          const CTransform4f& initialXf, const CTransform4f& xf,
                                                          ERequestFinalRotation requestFinal,
                                                          CAxisAngle& rotation) const {
  if (const CGameSplineTimeData* timeData = context.GetGameSplineTimeData()) {
    if (requestFinal == kRFR_Yes) {
      const float time = CalculateActualTime(mgr, context);
      rotation = CAxisAngle::FromMatrix3f(timeData->GetOrientationBetweenWaypointsAtTime(mgr, time));
    } else {
      rotation = CAxisAngle::FromMatrix3f(timeData->GetOrientationBetweenWaypoints(mgr));
    }
  }
}

float CWaypointOrientationSplineControl::CalculateMaxTime(const CStateManager& mgr,
                                                          const ISplineMotionContext& context) const {
  const CPathControlGOC* path = context.GetPathControl(mgr);
  return path != nullptr ? path->GetSpline().GetMaxTime() : 0.f;
}

bool CWaypointOrientationSplineControl::HasUserDefinedMaxTime() const { return false; }

bool CWaypointOrientationSplineControl::SupportsRotationAsAngularVelocity() const { return false; }
