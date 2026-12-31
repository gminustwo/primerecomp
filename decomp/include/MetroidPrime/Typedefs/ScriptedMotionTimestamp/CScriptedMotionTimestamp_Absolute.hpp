#pragma once

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_Absolute.hpp"
#include "MetroidPrime/Typedefs/ScriptedMotionTimestamp/IScriptedMotionTimestamp.hpp"

class CScriptedMotionTimestamp_Absolute : public IScriptedMotionTimestamp {
public:
  CScriptedMotionTimestamp_Absolute(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CScriptedMotionTimestamp_Absolute() override;

  TYPEDEF_CLASS(ScriptedMotionTimestamp_Absolute);
};
CHECK_SIZEOF(CScriptedMotionTimestamp_Absolute, 0x18);
