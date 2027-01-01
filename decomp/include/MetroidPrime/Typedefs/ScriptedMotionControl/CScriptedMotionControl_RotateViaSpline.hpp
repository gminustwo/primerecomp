#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionControl_RotateViaSpline.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionControl/IScriptedMotionControl.hpp"

// Turns around an axis.
class CScriptedMotionControl_RotateViaSpline : public IScriptedMotionControl {
public:
  CScriptedMotionControl_RotateViaSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptedMotionControl_RotateViaSpline() override;

  TYPEDEF_CLASS(ScriptedMotionControl_RotateViaSpline);

  void UpdateAndApplyMotion(NScriptedMotion::IContext& context, NScriptedMotion::CMovedObject& object) override;
  const CDataEnumValue& GetTag() const override;
  bool IsDefiniteMotion() const override;
  float GetDuration() const override;
  const SLdrIScriptedMotionTimestamp* GetInitialTimeForOverride() const override;
  const SLdrScriptedMotionDirectionalityData* GetDirectionalityDataForOverride() const override;

private:
  const SLdrScriptedMotionControl_RotateViaSpline& GetData() const {
    return static_cast< const SLdrScriptedMotionControl_RotateViaSpline& >(*mProperties);
  }
};
CHECK_SIZEOF(CScriptedMotionControl_RotateViaSpline, 0x28);
