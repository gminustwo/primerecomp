#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBroadcastGlobalListener final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrBroadcastGlobalListener();
  SLdrBroadcastGlobalListener(SLdrBroadcastGlobalListener&& other) = default;
  ~SLdrBroadcastGlobalListener() override;
  SLdrBroadcastGlobalListener& operator=(SLdrBroadcastGlobalListener&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBroadcastGlobalListener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBroadcastGlobalListener& from, SLdrBroadcastGlobalListener& to);
  static SLdrBroadcastGlobalListener MakeCopy(const SLdrBroadcastGlobalListener& from);
};
CHECK_SIZEOF(SLdrBroadcastGlobalListener, 0x10);
