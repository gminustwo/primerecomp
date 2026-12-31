#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionControl_TranslateViaSpline.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionControl/IScriptedMotionControl.hpp"

class CScriptedMotionControl_TranslateViaSpline : public IScriptedMotionControl {
public:
  CScriptedMotionControl_TranslateViaSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptedMotionControl_TranslateViaSpline() override;

  TYPEDEF_CLASS(ScriptedMotionControl_TranslateViaSpline);

  void UpdateAndApplyMotion(NScriptedMotion::IContext& context, NScriptedMotion::CMovedObject& object) override;
  const CDataEnumValue& GetTag() const override;
  bool IsDefiniteMotion() const override;
  float GetDuration() const override;
  const SLdrIScriptedMotionTimestamp* GetInitialTimeForOverride() const override;
  const SLdrScriptedMotionDirectionalityData* GetDirectionalityDataForOverride() const override;

private:
  const SLdrScriptedMotionControl_TranslateViaSpline& GetData() const {
    return static_cast< const SLdrScriptedMotionControl_TranslateViaSpline& >(*mProperties);
  }
};
CHECK_SIZEOF(CScriptedMotionControl_TranslateViaSpline, 0x28);
