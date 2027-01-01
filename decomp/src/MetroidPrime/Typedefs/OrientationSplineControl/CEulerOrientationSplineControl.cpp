#include "MetroidPrime/Typedefs/OrientationSplineControl/CEulerOrientationSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CEulerOrientationSplineControl::CEulerOrientationSplineControl(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IOrientationSplineControl(properties) {}

CEulerOrientationSplineControl::~CEulerOrientationSplineControl() {}

TYPEDEF_CLASS_SOURCE(EulerOrientationSplineControl, 0x2c408d6b)
TYPEDEF_CLASS_BUILDS(EulerOrientationSplineControl, OrientationSplineControl)

void CEulerOrientationSplineControl::CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context,
                                                       const CTransform4f& initialXf, const CTransform4f& xf,
                                                       ERequestFinalRotation requestFinal, CAxisAngle& rotation) const {
  const float time = requestFinal == kRFR_Yes ? CalculateActualTime(mgr, context) : context.GetTime();
  rotation = NSplineMotionUtils::CalculateEulerOrientation(
      GetData().mX, GetData().mY, GetData().mZ, CEulerAngles::ERotationOrder(GetData().mRotationOrder), time);
  if (context.ApplyRotationAsAngularVelocity()) {
    rotation = CAxisAngle(rotation * context.GetDeltaTime());
  }
  if (!context.LocalSpaceRotation()) {
    const CTransform4f& area = context.GetEntityGOC()->GetArea()->GetTransform();
    if (context.ApplyRotationAsAngularVelocity()) {
      rotation = CAxisAngle::FromTransform4f(area * CAxisAngle::ToTransform4f(rotation) * area.GetInverse());
    } else {
      rotation = CAxisAngle::FromTransform4f(area * CAxisAngle::ToTransform4f(rotation));
    }
  }
}

float CEulerOrientationSplineControl::CalculateMaxTime(const CStateManager& mgr,
                                                       const ISplineMotionContext& context) const {
  const float maxTime = CMath::FastMax(GetData().mX.GetMaxTime(), GetData().mY.GetMaxTime());
  return CMath::FastMax(maxTime, GetData().mZ.GetMaxTime());
}

bool CEulerOrientationSplineControl::HasUserDefinedMaxTime() const { return true; }

bool CEulerOrientationSplineControl::SupportsRotationAsAngularVelocity() const { return true; }
