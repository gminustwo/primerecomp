#include "MetroidPrime/Typedefs/PositionSplineControl/CXYZPositionSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/NPositionSplineControl.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CXYZPositionSplineControl::CXYZPositionSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPositionSplineControl(properties) {}

CXYZPositionSplineControl::~CXYZPositionSplineControl() {}

TYPEDEF_CLASS_SOURCE(XYZPositionSplineControl, 0x99350c3b)
TYPEDEF_CLASS_BUILDS(XYZPositionSplineControl, PositionSplineControl)

CVector3f CXYZPositionSplineControl::CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                                                       const CTransform4f& initialXf, const CTransform4f& xf,
                                                       ERequestFinalPosition requestFinal) const {
  const float time =
      requestFinal == kRFP_Yes ? NPositionSplineControl::CalculateActualTime(*this, mgr, context) : context.GetTime();
  const CTransform4f* space = &xf;
  if (!GetData().mLocalSpace) {
    space = &context.GetEntityGOC()->GetArea()->GetTransform();
  }
  if (GetData().mSplinesAreVelocity) { // the splines are speeds
    const float x = GetData().mX.EvaluateAt(time, nullptr);
    const float y = GetData().mY.EvaluateAt(time, nullptr);
    const float z = GetData().mZ.EvaluateAt(time, nullptr);
    const CVector3f velocity = space->Rotate(CVector3f(x, y, z));
    return xf.GetColumn(3) + velocity * context.GetDeltaTime();
  }
  return NSplineMotionUtils::CalculateXYZPositionSplineControl(space->BuildMatrix3f(), initialXf.GetColumn(3),
                                                               GetData().mX, GetData().mY, GetData().mZ, time);
}

float CXYZPositionSplineControl::CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const {
  const float maxTime = CMath::FastMax(GetData().mX.GetMaxTime(), GetData().mY.GetMaxTime());
  return CMath::FastMax(maxTime, GetData().mZ.GetMaxTime());
}

bool CXYZPositionSplineControl::HasUserDefinedMaxTime() const { return true; }
