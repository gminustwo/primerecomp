#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrReactivator final : SGOComponentProperties {
  int x8_;
  bool xc_;
  bool xd_;
  bool xe_;

  SLdrReactivator();
  SLdrReactivator(SLdrReactivator&& other) = default;
  ~SLdrReactivator() override;
  SLdrReactivator& operator=(SLdrReactivator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrReactivator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrReactivator& from, SLdrReactivator& to);
  static SLdrReactivator MakeCopy(const SLdrReactivator& from);
};
CHECK_SIZEOF(SLdrReactivator, 0x10);
