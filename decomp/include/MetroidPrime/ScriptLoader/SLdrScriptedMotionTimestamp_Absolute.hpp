#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionTimestamp.hpp"

class CScriptedMotionTimestamp_Absolute;

struct SLdrScriptedMotionTimestamp_Absolute final : SLdrIScriptedMotionTimestamp {
  float mTime;

  SLdrScriptedMotionTimestamp_Absolute();
  SLdrScriptedMotionTimestamp_Absolute(SLdrScriptedMotionTimestamp_Absolute&& other) = default;
  ~SLdrScriptedMotionTimestamp_Absolute() override;
  SLdrScriptedMotionTimestamp_Absolute& operator=(SLdrScriptedMotionTimestamp_Absolute&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptedMotionTimestamp > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptedMotionTimestamp >& self) const override;
  rstl::auto_ptr< CScriptedMotionTimestamp_Absolute > BuildTypedef(const rstl::rc_ptr< SLdrScriptedMotionTimestamp_Absolute >& self) const;

  static void Load(SLdrScriptedMotionTimestamp_Absolute& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionTimestamp_Absolute& from, SLdrScriptedMotionTimestamp_Absolute& to);
  static SLdrScriptedMotionTimestamp_Absolute MakeCopy(const SLdrScriptedMotionTimestamp_Absolute& from);
};
CHECK_SIZEOF(SLdrScriptedMotionTimestamp_Absolute, 0x10);
