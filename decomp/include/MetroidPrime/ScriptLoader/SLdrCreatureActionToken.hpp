#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureActionToken final {
  CDataEnumValue x0_;
  float x4_;
  uint x8_;
  bool xc_;
  bool xd_;
  bool xe_;

  SLdrCreatureActionToken();
  SLdrCreatureActionToken(SLdrCreatureActionToken&& other) = default;
  ~SLdrCreatureActionToken();
  SLdrCreatureActionToken& operator=(SLdrCreatureActionToken&& other) = default;

  static void Load(SLdrCreatureActionToken& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionToken& from, SLdrCreatureActionToken& to);
  static SLdrCreatureActionToken MakeCopy(const SLdrCreatureActionToken& from);
};
CHECK_SIZEOF(SLdrCreatureActionToken, 0x10);
