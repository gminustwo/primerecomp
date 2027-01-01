#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameOptionsAccessor final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrGameOptionsAccessor();
  SLdrGameOptionsAccessor(SLdrGameOptionsAccessor&& other) = default;
  ~SLdrGameOptionsAccessor() override;
  SLdrGameOptionsAccessor& operator=(SLdrGameOptionsAccessor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGameOptionsAccessor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionsAccessor& from, SLdrGameOptionsAccessor& to);
  static SLdrGameOptionsAccessor MakeCopy(const SLdrGameOptionsAccessor& from);
};
CHECK_SIZEOF(SLdrGameOptionsAccessor, 0x10);
