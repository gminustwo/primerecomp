#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBroadcastGlobal final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrBroadcastGlobal();
  SLdrBroadcastGlobal(SLdrBroadcastGlobal&& other) = default;
  ~SLdrBroadcastGlobal() override;
  SLdrBroadcastGlobal& operator=(SLdrBroadcastGlobal&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBroadcastGlobal& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBroadcastGlobal& from, SLdrBroadcastGlobal& to);
  static SLdrBroadcastGlobal MakeCopy(const SLdrBroadcastGlobal& from);
};
CHECK_SIZEOF(SLdrBroadcastGlobal, 0x10);
