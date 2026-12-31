#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrColorModifierOptions final {
  float x0_;
  float x4_;
  bool x8_;
  bool x9_;
  bool xa_;
  bool xb_;
  bool xc_;
  bool xd_;
  bool xe_;
  bool xf_;
  bool x10_;

  SLdrColorModifierOptions();
  SLdrColorModifierOptions(SLdrColorModifierOptions&& other) = default;
  ~SLdrColorModifierOptions();
  SLdrColorModifierOptions& operator=(SLdrColorModifierOptions&& other) = default;

  static void Load(SLdrColorModifierOptions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorModifierOptions& from, SLdrColorModifierOptions& to);
  static SLdrColorModifierOptions MakeCopy(const SLdrColorModifierOptions& from);
};
CHECK_SIZEOF(SLdrColorModifierOptions, 0x14);
