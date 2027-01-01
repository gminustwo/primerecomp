#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerMiscOptions.hpp"

struct SLdrTriggerLogic final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  SLdrTriggerMiscOptions mTriggerMiscOptions;
  bool x1b_;
  bool x1c_;

  SLdrTriggerLogic();
  SLdrTriggerLogic(SLdrTriggerLogic&& other) = default;
  ~SLdrTriggerLogic() override;
  SLdrTriggerLogic& operator=(SLdrTriggerLogic&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerLogic& from, SLdrTriggerLogic& to);
  static SLdrTriggerLogic MakeCopy(const SLdrTriggerLogic& from);
};
CHECK_SIZEOF(SLdrTriggerLogic, 0x20);
