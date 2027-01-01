#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelay final : SGOComponentProperties {
  bool x8_;
  bool x9_;

  SLdrRelay();
  SLdrRelay(SLdrRelay&& other) = default;
  ~SLdrRelay() override;
  SLdrRelay& operator=(SLdrRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelay& from, SLdrRelay& to);
  static SLdrRelay MakeCopy(const SLdrRelay& from);
};
CHECK_SIZEOF(SLdrRelay, 0x10);
