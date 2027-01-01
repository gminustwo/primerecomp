#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWorldTransition final : SGOComponentProperties {
  SLdrWorldTransition();
  SLdrWorldTransition(SLdrWorldTransition&& other) = default;
  ~SLdrWorldTransition() override;
  SLdrWorldTransition& operator=(SLdrWorldTransition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWorldTransition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWorldTransition& from, SLdrWorldTransition& to);
  static SLdrWorldTransition MakeCopy(const SLdrWorldTransition& from);
};
CHECK_SIZEOF(SLdrWorldTransition, 0x8);
