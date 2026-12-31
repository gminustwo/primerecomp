#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_Normalized.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionTimestamp/IScriptedMotionTimestamp.hpp"

class CScriptedMotionTimestamp_Normalized : public IScriptedMotionTimestamp {
public:
  CScriptedMotionTimestamp_Normalized(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptedMotionTimestamp_Normalized() override;

  TYPEDEF_CLASS(ScriptedMotionTimestamp_Normalized);
};
CHECK_SIZEOF(CScriptedMotionTimestamp_Normalized, 0x18);
