#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_PickRandomPercent.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionTimestamp/IScriptedMotionTimestamp.hpp"

class CScriptedMotionTimestamp_PickRandomPercent : public IScriptedMotionTimestamp {
public:
  CScriptedMotionTimestamp_PickRandomPercent(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptedMotionTimestamp_PickRandomPercent() override;

  TYPEDEF_CLASS(ScriptedMotionTimestamp_PickRandomPercent);
};
CHECK_SIZEOF(CScriptedMotionTimestamp_PickRandomPercent, 0x18);
