#include "MetroidPrime/Typedefs/OrientationSplineControl/CAdoptSplineOrientationSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CAdoptSplineOrientationSplineControl::CAdoptSplineOrientationSplineControl(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IOrientationSplineControl(properties), x18_(0.f) {}

CAdoptSplineOrientationSplineControl::~CAdoptSplineOrientationSplineControl() {}

TYPEDEF_CLASS_SOURCE(AdoptSplineOrientationSplineControl, 0xffc90130)
TYPEDEF_CLASS_BUILDS(AdoptSplineOrientationSplineControl, OrientationSplineControl)

void CAdoptSplineOrientationSplineControl::CalculateRotation(const CStateManager& mgr,
                                                             const ISplineMotionContext& context,
                                                             const CTransform4f& initialXf, const CTransform4f& xf,
                                                             ERequestFinalRotation requestFinal,
                                                             CAxisAngle& rotation) const {
  if (const CPathControlGOC* path = context.GetPathControl(mgr)) {
    const float time = requestFinal == kRFR_Yes ? CalculateActualTime(mgr, context) : context.GetTime();
    const SLdrAdoptSplineOrientationSplineControl& data = GetData();
    rotation = NSplineMotionUtils::CalculateAdoptSplineOrientation(data.x8_, data.x40_, path->GetSpline(), xf,
                                                                   initialXf, data.x78_, data.x85_, data.x86_,
                                                                   data.mUsePathTime, time, x18_);
  }
}

float CAdoptSplineOrientationSplineControl::CalculateMaxTime(const CStateManager& mgr,
                                                             const ISplineMotionContext& context) const {
  if (GetData().mUsePathTime) {
    const CPathControlGOC* path = context.GetPathControl(mgr);
    return path != nullptr ? path->GetSpline().GetMaxTime() : 0.f;
  }
  return CMath::FastMax(GetData().x8_.GetMaxTime(), GetData().x40_.GetMaxTime());
}

bool CAdoptSplineOrientationSplineControl::HasUserDefinedMaxTime() const { return !GetData().mUsePathTime; }

bool CAdoptSplineOrientationSplineControl::SupportsRotationAsAngularVelocity() const { return false; }
