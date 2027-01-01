#pragma once

#include "MetroidPrime/NScriptedMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionTimestamp.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

// A time within a motion.
class IScriptedMotionTimestamp : public ITypedefInterface {
public:
  IScriptedMotionTimestamp(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IScriptedMotionTimestamp() override;

  TYPEDEF_INTERFACE(ScriptedMotionTimestamp);

  static float EvaluateTimestamp(NScriptedMotion::IContext& context, float duration,
                                 const SLdrIScriptedMotionTimestamp& timestamp);
};
CHECK_SIZEOF(IScriptedMotionTimestamp, 0x18);
