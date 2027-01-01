#include "MetroidPrime/Typedefs/ScriptedMotionControl/CScriptedMotionControl_TranslateViaSpline.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionTimestamp.hpp"

CScriptedMotionControl_TranslateViaSpline::CScriptedMotionControl_TranslateViaSpline(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptedMotionControl(properties) {}

CScriptedMotionControl_TranslateViaSpline::~CScriptedMotionControl_TranslateViaSpline() {}

TYPEDEF_CLASS_SOURCE(ScriptedMotionControl_TranslateViaSpline, 0x7f4f6e1e)
TYPEDEF_CLASS_BUILDS(ScriptedMotionControl_TranslateViaSpline, ScriptedMotionControl)

void CScriptedMotionControl_TranslateViaSpline::UpdateAndApplyMotion(NScriptedMotion::IContext& context,
                                                                     NScriptedMotion::CMovedObject& object) {
  const CTransform4f space =
      NScriptedMotion::evaluate_coordinate_space(context, GetData().mScriptedMotionCoordinateSpaceBundle, object);
  const float time = mTiming.mTime;
  const CVector3f x = space.GetColumn(0) * GetData().mXSpline.EvaluateAt(time, nullptr);
  const CVector3f y = space.GetColumn(1) * GetData().mYSpline.EvaluateAt(time, nullptr);
  const CVector3f z = space.GetColumn(2) * GetData().mZSpline.EvaluateAt(time, nullptr);
  object.ApplyTranslation(x + y + z);
}

const CDataEnumValue& CScriptedMotionControl_TranslateViaSpline::GetTag() const {
  return GetData().mScriptedMotionCommonDefiniteData.mTag;
}

bool CScriptedMotionControl_TranslateViaSpline::IsDefiniteMotion() const { return true; }

float CScriptedMotionControl_TranslateViaSpline::GetDuration() const {
  const float x = GetData().mXSpline.GetDuration();
  const float y = GetData().mYSpline.GetDuration();
  const float z = GetData().mZSpline.GetDuration();
  return CMath::FastMax(CMath::FastMax(x, y), z);
}

const SLdrIScriptedMotionTimestamp* CScriptedMotionControl_TranslateViaSpline::GetInitialTimeForOverride() const {
  const SLdrScriptedMotionCommonDefiniteData& data = GetData().mScriptedMotionCommonDefiniteData;
  return data.mOverrideInitialTime ? static_cast< const SLdrIScriptedMotionTimestamp* >(data.mInitialTime.get())
                                   : nullptr;
}

const SLdrScriptedMotionDirectionalityData*
CScriptedMotionControl_TranslateViaSpline::GetDirectionalityDataForOverride() const {
  const SLdrScriptedMotionCommonDefiniteData& data = GetData().mScriptedMotionCommonDefiniteData;
  return data.mOverrideDirectionality ? &data.mScriptedMotionDirectionalityData : nullptr;
}
