#include "MetroidPrime/Typedefs/PositionSplineControl/CConstantSpeedSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/NPositionSplineControl.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CConstantSpeedSplineControl::CConstantSpeedSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPositionSplineControl(properties), mLength(0.f) {}

CConstantSpeedSplineControl::~CConstantSpeedSplineControl() {}

TYPEDEF_CLASS_SOURCE(ConstantSpeedSplineControl, 0x1c8a8b6c)
TYPEDEF_CLASS_BUILDS(ConstantSpeedSplineControl, PositionSplineControl)

void CConstantSpeedSplineControl::AreaEntitiesLoaded(CStateManager& mgr, const ISplineMotionContext& context) {
  Rebuild(mgr, context);
}

void CConstantSpeedSplineControl::Rebuild(CStateManager& mgr, const ISplineMotionContext& context) {
  const float speed = GetData().mSpeed;
  if (speed > 1.1920929e-7f) {
    if (const CPathControlGOC* path = context.GetPathControl(mgr)) {
      CMayaSpline::KnotVector knots;
      knots.reserve(2);
      const float length = path->GetSpline().GetLength();
      const float time = length / speed;
      knots.push_back(CMayaSplineKnot(0.f, 0.f, CMayaSplineKnot::kTT_Smooth, CMayaSplineKnot::kTT_Smooth));
      knots.push_back(CMayaSplineKnot(time, 1.f, CMayaSplineKnot::kTT_Smooth, CMayaSplineKnot::kTT_Smooth));
      mControl = CMayaSpline(rstl::move(knots), -3.4028235e38f, 3.4028235e38f, CMayaSpline::kCM_None,
                             CMayaSpline::kIT_Constant, CMayaSpline::kIT_Constant);
      mLength = length;
    }
  }
  mTimeData.Rebuild(mgr, context, mControl);
}

void CConstantSpeedSplineControl::Update(CStateManager& mgr, const ISplineMotionContext& context) {
  if (GetData().mSpeed > 1.1920929e-7f) {
    const CPathControlGOC* path = context.GetPathControl(mgr);
    if (path != nullptr && path->GetSpline().GetLength() != mLength) {
      Rebuild(mgr, context);
    }
  }
  mTimeData.OnUpdate(mgr, context, mControl);
}

CVector3f CConstantSpeedSplineControl::CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                                                         const CTransform4f& initialXf, const CTransform4f& xf,
                                                         ERequestFinalPosition requestFinal) const {
  CVector3f position = xf.GetColumn(3);
  if (const CPathControlGOC* path = context.GetPathControl(mgr)) {
    const float time =
        requestFinal == kRFP_Yes ? NPositionSplineControl::CalculateActualTime(*this, mgr, context) : context.GetTime();
    position =
        NSplineMotionUtils::CalculatePositionConstantSpeedSplineControl(GetData().mSpeed, path->GetSpline(), time);
  }
  return position;
}

CVector3f CConstantSpeedSplineControl::CalculatePostRotationOffset(const CStateManager& mgr,
                                                                   const ISplineMotionContext& context,
                                                                   const CTransform4f& xf) const {
  return CVector3f::skZeroVector;
}

CGameSplineTimeData* CConstantSpeedSplineControl::GameSplineTimeData() { return mTimeData.GameSplineTimeData(); }

float CConstantSpeedSplineControl::CalculateMaxTime(const CStateManager& mgr,
                                                    const ISplineMotionContext& context) const {
  const float speed = GetData().mSpeed;
  if (speed > 1.1920929e-7f) {
    if (const CPathControlGOC* path = context.GetPathControl(mgr)) {
      return path->GetSpline().GetLength() / GetData().mSpeed;
    }
  }
  return 0.f;
}

bool CConstantSpeedSplineControl::HasUserDefinedMaxTime() const { return true; }
