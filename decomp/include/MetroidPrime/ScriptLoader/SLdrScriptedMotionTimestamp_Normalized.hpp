#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionTimestamp.hpp"

class CScriptedMotionTimestamp_Normalized;

struct SLdrScriptedMotionTimestamp_Normalized final : SLdrIScriptedMotionTimestamp {
  float mFraction;

  SLdrScriptedMotionTimestamp_Normalized();
  SLdrScriptedMotionTimestamp_Normalized(SLdrScriptedMotionTimestamp_Normalized&& other) = default;
  ~SLdrScriptedMotionTimestamp_Normalized() override;
  SLdrScriptedMotionTimestamp_Normalized& operator=(SLdrScriptedMotionTimestamp_Normalized&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptedMotionTimestamp > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptedMotionTimestamp >& self) const override;
  rstl::auto_ptr< CScriptedMotionTimestamp_Normalized > BuildTypedef(const rstl::rc_ptr< SLdrScriptedMotionTimestamp_Normalized >& self) const;

  static void Load(SLdrScriptedMotionTimestamp_Normalized& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionTimestamp_Normalized& from, SLdrScriptedMotionTimestamp_Normalized& to);
  static SLdrScriptedMotionTimestamp_Normalized MakeCopy(const SLdrScriptedMotionTimestamp_Normalized& from);
};
CHECK_SIZEOF(SLdrScriptedMotionTimestamp_Normalized, 0x10);
