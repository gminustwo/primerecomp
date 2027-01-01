#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionTokenSet.hpp"

struct SLdrCreatureActionTokenSetArray final {
  CDataEnumValue x0_;
  TSLdrVector< SLdrCreatureActionTokenSet > x8_;

  SLdrCreatureActionTokenSetArray();
  SLdrCreatureActionTokenSetArray(SLdrCreatureActionTokenSetArray&& other) = default;
  ~SLdrCreatureActionTokenSetArray();
  SLdrCreatureActionTokenSetArray& operator=(SLdrCreatureActionTokenSetArray&& other) = default;

  static void Load(SLdrCreatureActionTokenSetArray& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionTokenSetArray& from, SLdrCreatureActionTokenSetArray& to);
  static SLdrCreatureActionTokenSetArray MakeCopy(const SLdrCreatureActionTokenSetArray& from);
};
CHECK_SIZEOF(SLdrCreatureActionTokenSetArray, 0x30);
