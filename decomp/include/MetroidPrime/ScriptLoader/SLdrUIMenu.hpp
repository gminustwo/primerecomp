#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUIMenu final : SGOComponentProperties {
  int x8_;
  int xc_;
  ELdrUIMenuScrollType mUIMenuScrollType;
  bool x14_;

  SLdrUIMenu();
  SLdrUIMenu(SLdrUIMenu&& other) = default;
  ~SLdrUIMenu() override;
  SLdrUIMenu& operator=(SLdrUIMenu&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUIMenu& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUIMenu& from, SLdrUIMenu& to);
  static SLdrUIMenu MakeCopy(const SLdrUIMenu& from);
};
CHECK_SIZEOF(SLdrUIMenu, 0x18);
