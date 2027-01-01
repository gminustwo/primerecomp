#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBoolean final : SGOComponentProperties {
  bool x8_;
  bool x9_;
  bool xa_;
  bool xb_;
  bool xc_;

  SLdrBoolean();
  SLdrBoolean(SLdrBoolean&& other) = default;
  ~SLdrBoolean() override;
  SLdrBoolean& operator=(SLdrBoolean&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBoolean& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBoolean& from, SLdrBoolean& to);
  static SLdrBoolean MakeCopy(const SLdrBoolean& from);
};
CHECK_SIZEOF(SLdrBoolean, 0x10);
