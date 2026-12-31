#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionControl_ScaleViaSpline.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionControl/IScriptedMotionControl.hpp"

class CScriptedMotionControl_ScaleViaSpline : public IScriptedMotionControl {
public:
  CScriptedMotionControl_ScaleViaSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptedMotionControl_ScaleViaSpline() override;

  TYPEDEF_CLASS(ScriptedMotionControl_ScaleViaSpline);

  void UpdateAndApplyMotion(NScriptedMotion::IContext& context, NScriptedMotion::CMovedObject& object) override;
  const CDataEnumValue& GetTag() const override;
  bool IsDefiniteMotion() const override;
  float GetDuration() const override;
  const SLdrIScriptedMotionTimestamp* GetInitialTimeForOverride() const override;
  const SLdrScriptedMotionDirectionalityData* GetDirectionalityDataForOverride() const override;

private:
  const SLdrScriptedMotionControl_ScaleViaSpline& GetData() const {
    return static_cast< const SLdrScriptedMotionControl_ScaleViaSpline& >(*mProperties);
  }
};
CHECK_SIZEOF(CScriptedMotionControl_ScaleViaSpline, 0x28);
