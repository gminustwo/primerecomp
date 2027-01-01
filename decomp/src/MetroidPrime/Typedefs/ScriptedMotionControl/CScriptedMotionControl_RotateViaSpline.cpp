#include "MetroidPrime/Typedefs/ScriptedMotionControl/CScriptedMotionControl_RotateViaSpline.hpp"

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionTimestamp.hpp"

CScriptedMotionControl_RotateViaSpline::CScriptedMotionControl_RotateViaSpline(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptedMotionControl(properties) {}

CScriptedMotionControl_RotateViaSpline::~CScriptedMotionControl_RotateViaSpline() {}

TYPEDEF_CLASS_SOURCE(ScriptedMotionControl_RotateViaSpline, 0x91adf011)
TYPEDEF_CLASS_BUILDS(ScriptedMotionControl_RotateViaSpline, ScriptedMotionControl)

void CScriptedMotionControl_RotateViaSpline::UpdateAndApplyMotion(NScriptedMotion::IContext& context,
                                                                  NScriptedMotion::CMovedObject& object) {
  const CTransform4f space =
      NScriptedMotion::evaluate_coordinate_space(context, GetData().mScriptedMotionCoordinateSpaceBundle, object);
  CUnitVector3f axis = CUnitVector3f(0.f, 1.f, 0.f); // up
  switch (GetData().mScriptedMotionRelativeAxis) {   // names of the values aren't known
  case 0:
    axis = CUnitVector3f(space.GetColumn(0));
    break;
  case 1:
    axis = CUnitVector3f(space.GetColumn(1));
    break;
  case 2:
    axis = CUnitVector3f(space.GetColumn(2));
    break;
  default:
    return;
  }
  const float degrees = GetData().mSpline.EvaluateAt(mTiming.mTime, nullptr);
  object.ApplyRotation(CQuaternion::AxisAngle(axis, CRelAngle::FromRadians(degrees * 0.017453292f)));
}

const CDataEnumValue& CScriptedMotionControl_RotateViaSpline::GetTag() const {
  return GetData().mScriptedMotionCommonDefiniteData.mTag;
}

bool CScriptedMotionControl_RotateViaSpline::IsDefiniteMotion() const { return true; }

float CScriptedMotionControl_RotateViaSpline::GetDuration() const { return GetData().mSpline.GetDuration(); }

const SLdrIScriptedMotionTimestamp* CScriptedMotionControl_RotateViaSpline::GetInitialTimeForOverride() const {
  const SLdrScriptedMotionCommonDefiniteData& data = GetData().mScriptedMotionCommonDefiniteData;
  return data.mOverrideInitialTime ? static_cast< const SLdrIScriptedMotionTimestamp* >(data.mInitialTime.get())
                                   : nullptr;
}

const SLdrScriptedMotionDirectionalityData*
CScriptedMotionControl_RotateViaSpline::GetDirectionalityDataForOverride() const {
  const SLdrScriptedMotionCommonDefiniteData& data = GetData().mScriptedMotionCommonDefiniteData;
  return data.mOverrideDirectionality ? &data.mScriptedMotionDirectionalityData : nullptr;
}
