#include "MetroidPrime/Typedefs/ScriptedMotionControl/CScriptedMotionControl_ScaleViaSpline.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionTimestamp.hpp"

CScriptedMotionControl_ScaleViaSpline::CScriptedMotionControl_ScaleViaSpline(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptedMotionControl(properties) {}

CScriptedMotionControl_ScaleViaSpline::~CScriptedMotionControl_ScaleViaSpline() {}

TYPEDEF_CLASS_SOURCE(ScriptedMotionControl_ScaleViaSpline, 0x87a0ea3c)
TYPEDEF_CLASS_BUILDS(ScriptedMotionControl_ScaleViaSpline, ScriptedMotionControl)

void CScriptedMotionControl_ScaleViaSpline::UpdateAndApplyMotion(NScriptedMotion::IContext& context,
                                                                 NScriptedMotion::CMovedObject& object) {
  const float time = mTiming.mTime;
  if (GetData().mUniform) {
    const float scale = GetData().mUniformSpline.EvaluateAt(time, nullptr);
    object.ApplyScale(CVector3f(scale, scale, scale));
  } else if (GetData().mScriptedMotionCoordinateSpaceBundle.mScriptedMotionCoordinateSpace == 1) { // the object's own
    const float x = GetData().mXSpline.EvaluateAt(time, nullptr);
    const float y = GetData().mYSpline.EvaluateAt(time, nullptr);
    const float z = GetData().mZSpline.EvaluateAt(time, nullptr);
    object.ApplyScale(CVector3f(x, y, z));
  } else {
    const CTransform4f space =
        NScriptedMotion::evaluate_coordinate_space(context, GetData().mScriptedMotionCoordinateSpaceBundle, object);
    const float x = GetData().mXSpline.EvaluateAt(time, nullptr);
    const float y = GetData().mYSpline.EvaluateAt(time, nullptr);
    const float z = GetData().mZSpline.EvaluateAt(time, nullptr);
    const CQuaternion& own = object.GetRotation();
    const CQuaternion inverse(own.GetScalar(), -own.GetVector());
    const CQuaternion rotation = CQuaternion::Multiply(CQuaternion::FromMatrix(space.GetRotation()), inverse);
    const CVector3f left = rotation.GetLeftVector();
    const CVector3f up = rotation.GetUpVector();
    const CVector3f forward = rotation.GetForwardVector();
    const auto along = [=](float left, float up, float forward) {
      return x * __builtin_fabsf(left) + y * __builtin_fabsf(up) + z * __builtin_fabsf(forward);
    };
    object.ApplyScale(CVector3f(along(left.GetX(), up.GetX(), forward.GetX()),
                                along(left.GetY(), up.GetY(), forward.GetY()),
                                along(left.GetZ(), up.GetZ(), forward.GetZ())));
  }
}

const CDataEnumValue& CScriptedMotionControl_ScaleViaSpline::GetTag() const {
  return GetData().mScriptedMotionCommonDefiniteData.mTag;
}

bool CScriptedMotionControl_ScaleViaSpline::IsDefiniteMotion() const { return true; }

float CScriptedMotionControl_ScaleViaSpline::GetDuration() const {
  if (GetData().mUniform) {
    return GetData().mUniformSpline.GetDuration();
  }
  const float x = GetData().mXSpline.GetDuration();
  const float y = GetData().mYSpline.GetDuration();
  const float z = GetData().mZSpline.GetDuration();
  return CMath::FastMax(CMath::FastMax(x, y), z);
}

const SLdrIScriptedMotionTimestamp* CScriptedMotionControl_ScaleViaSpline::GetInitialTimeForOverride() const {
  const SLdrScriptedMotionCommonDefiniteData& data = GetData().mScriptedMotionCommonDefiniteData;
  return data.mOverrideInitialTime ? static_cast< const SLdrIScriptedMotionTimestamp* >(data.mInitialTime.get())
                                   : nullptr;
}

const SLdrScriptedMotionDirectionalityData*
CScriptedMotionControl_ScaleViaSpline::GetDirectionalityDataForOverride() const {
  const SLdrScriptedMotionCommonDefiniteData& data = GetData().mScriptedMotionCommonDefiniteData;
  return data.mOverrideDirectionality ? &data.mScriptedMotionDirectionalityData : nullptr;
}
