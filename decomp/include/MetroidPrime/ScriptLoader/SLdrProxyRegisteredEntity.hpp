#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProxyRegisteredEntity final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrProxyRegisteredEntity();
  SLdrProxyRegisteredEntity(SLdrProxyRegisteredEntity&& other) = default;
  ~SLdrProxyRegisteredEntity() override;
  SLdrProxyRegisteredEntity& operator=(SLdrProxyRegisteredEntity&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrProxyRegisteredEntity& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProxyRegisteredEntity& from, SLdrProxyRegisteredEntity& to);
  static SLdrProxyRegisteredEntity MakeCopy(const SLdrProxyRegisteredEntity& from);
};
CHECK_SIZEOF(SLdrProxyRegisteredEntity, 0x10);
