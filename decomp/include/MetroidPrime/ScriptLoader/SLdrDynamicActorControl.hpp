#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDynamicActorControl final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;

  SLdrDynamicActorControl();
  SLdrDynamicActorControl(SLdrDynamicActorControl&& other) = default;
  ~SLdrDynamicActorControl() override;
  SLdrDynamicActorControl& operator=(SLdrDynamicActorControl&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDynamicActorControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicActorControl& from, SLdrDynamicActorControl& to);
  static SLdrDynamicActorControl MakeCopy(const SLdrDynamicActorControl& from);
};
CHECK_SIZEOF(SLdrDynamicActorControl, 0x18);
