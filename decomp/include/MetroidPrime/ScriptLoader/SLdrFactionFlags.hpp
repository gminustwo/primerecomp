#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFactionFlags final {
  CDataEnumBitField mFactions;

  SLdrFactionFlags();
  SLdrFactionFlags(SLdrFactionFlags&& other) = default;
  ~SLdrFactionFlags();
  SLdrFactionFlags& operator=(SLdrFactionFlags&& other) = default;

  static void Load(SLdrFactionFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFactionFlags& from, SLdrFactionFlags& to);
  static SLdrFactionFlags MakeCopy(const SLdrFactionFlags& from);
};
CHECK_SIZEOF(SLdrFactionFlags, 0x68);
