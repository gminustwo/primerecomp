#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrStaticVisorLooseData final {
  CObjectId mBarTexture;
  CObjectId mCloudTexture;

  SLdrStaticVisorLooseData();
  SLdrStaticVisorLooseData(SLdrStaticVisorLooseData&& other) = default;
  ~SLdrStaticVisorLooseData();
  SLdrStaticVisorLooseData& operator=(SLdrStaticVisorLooseData&& other) = default;

  static void Load(SLdrStaticVisorLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrStaticVisorLooseData& from, SLdrStaticVisorLooseData& to);
  static SLdrStaticVisorLooseData MakeCopy(const SLdrStaticVisorLooseData& from);
};
CHECK_SIZEOF(SLdrStaticVisorLooseData, 0x20);
