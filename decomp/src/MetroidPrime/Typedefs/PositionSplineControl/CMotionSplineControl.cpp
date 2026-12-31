#include "MetroidPrime/Typedefs/PositionSplineControl/CMotionSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/ISplineMotionContext.hpp"
#include "MetroidPrime/NPositionSplineControl.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"

CMotionSplineControl::CMotionSplineControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPositionSplineControl(properties) {}

CMotionSplineControl::~CMotionSplineControl() {}

TYPEDEF_CLASS_SOURCE(MotionSplineControl, 0x64e405e8)
TYPEDEF_CLASS_BUILDS(MotionSplineControl, PositionSplineControl)

void CMotionSplineControl::AreaEntitiesLoaded(CStateManager& mgr, const ISplineMotionContext& context) {
  mTimeData.Rebuild(mgr, context, GetData().mSpline);
}

void CMotionSplineControl::Update(CStateManager& mgr, const ISplineMotionContext& context) {
  mTimeData.OnUpdate(mgr, context, GetData().mSpline);
}

CVector3f CMotionSplineControl::CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                                                  const CTransform4f& initialXf, const CTransform4f& xf,
                                                  ERequestFinalPosition requestFinal) const {
  CVector3f position = xf.GetColumn(3);
  if (const CPathControlGOC* pathControl = context.GetPathControl(mgr)) {
    const CMotionSpline& path = pathControl->GetSpline();
    const float time =
        requestFinal == kRFP_Yes ? NPositionSplineControl::CalculateActualTime(*this, mgr, context) : context.GetTime();
    position =
        NSplineMotionUtils::CalculatePositionMotionControl(GetData().mSpline, path, time, NSplineMotionUtils::kCSN_Yes);
    if (GetData().mRelativeToStart) { // from where it started, not where the path does
      const CVector3f start = NSplineMotionUtils::CalculatePositionMotionControl(
          GetData().mSpline, path, context.GetInitialTime(), NSplineMotionUtils::kCSN_Yes);
      const CVector3f origin = initialXf.GetColumn(3);
      const CVector3f offset = path.GetOffset();
      position = (position - start) + (origin + (offset - path.GetOriginalOffset()));
    }
  }
  return position;
}

CVector3f CMotionSplineControl::CalculatePostRotationOffset(const CStateManager& mgr,
                                                            const ISplineMotionContext& context,
                                                            const CTransform4f& xf) const {
  CVector3f offset = GetData().mPostRotationOffset;
  if (GetData().mLocalOffset) {
    offset = xf.Rotate(offset);
  }
  return offset;
}

CGameSplineTimeData* CMotionSplineControl::GameSplineTimeData() { return mTimeData.GameSplineTimeData(); }

float CMotionSplineControl::CalculateMaxTime(const CStateManager& mgr, const ISplineMotionContext& context) const {
  return GetData().mSpline.GetMaxTime();
}

bool CMotionSplineControl::HasUserDefinedMaxTime() const { return true; }
