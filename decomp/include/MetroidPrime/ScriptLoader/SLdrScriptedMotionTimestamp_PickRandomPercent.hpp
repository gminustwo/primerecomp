#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionTimestamp.hpp"

class CScriptedMotionTimestamp_PickRandomPercent;

struct SLdrScriptedMotionTimestamp_PickRandomPercent final : SLdrIScriptedMotionTimestamp {
  float mMinFraction;
  float mMaxFraction;

  SLdrScriptedMotionTimestamp_PickRandomPercent();
  SLdrScriptedMotionTimestamp_PickRandomPercent(SLdrScriptedMotionTimestamp_PickRandomPercent&& other) = default;
  ~SLdrScriptedMotionTimestamp_PickRandomPercent() override;
  SLdrScriptedMotionTimestamp_PickRandomPercent& operator=(SLdrScriptedMotionTimestamp_PickRandomPercent&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptedMotionTimestamp > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptedMotionTimestamp >& self) const override;
  rstl::auto_ptr< CScriptedMotionTimestamp_PickRandomPercent > BuildTypedef(const rstl::rc_ptr< SLdrScriptedMotionTimestamp_PickRandomPercent >& self) const;

  static void Load(SLdrScriptedMotionTimestamp_PickRandomPercent& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionTimestamp_PickRandomPercent& from, SLdrScriptedMotionTimestamp_PickRandomPercent& to);
  static SLdrScriptedMotionTimestamp_PickRandomPercent MakeCopy(const SLdrScriptedMotionTimestamp_PickRandomPercent& from);
};
CHECK_SIZEOF(SLdrScriptedMotionTimestamp_PickRandomPercent, 0x10);
