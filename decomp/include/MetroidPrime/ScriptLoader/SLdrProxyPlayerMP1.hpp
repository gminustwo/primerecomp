#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProxyPlayerMP1 final : SGOComponentProperties {
  SLdrProxyPlayerMP1();
  SLdrProxyPlayerMP1(SLdrProxyPlayerMP1&& other) = default;
  ~SLdrProxyPlayerMP1() override;
  SLdrProxyPlayerMP1& operator=(SLdrProxyPlayerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrProxyPlayerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProxyPlayerMP1& from, SLdrProxyPlayerMP1& to);
  static SLdrProxyPlayerMP1 MakeCopy(const SLdrProxyPlayerMP1& from);
};
CHECK_SIZEOF(SLdrProxyPlayerMP1, 0x8);
