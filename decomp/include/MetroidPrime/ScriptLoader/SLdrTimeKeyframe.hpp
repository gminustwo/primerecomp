#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimeKeyframe final : SGOComponentProperties {
  uint x8_;

  SLdrTimeKeyframe();
  SLdrTimeKeyframe(SLdrTimeKeyframe&& other) = default;
  ~SLdrTimeKeyframe() override;
  SLdrTimeKeyframe& operator=(SLdrTimeKeyframe&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimeKeyframe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimeKeyframe& from, SLdrTimeKeyframe& to);
  static SLdrTimeKeyframe MakeCopy(const SLdrTimeKeyframe& from);
};
CHECK_SIZEOF(SLdrTimeKeyframe, 0x10);
