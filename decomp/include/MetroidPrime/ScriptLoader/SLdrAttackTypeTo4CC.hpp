#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAttackTypeTo4CC final {
  CDataEnumValue mAttackType;
  rstl::string mFourCC;
  rstl::string mName;

  SLdrAttackTypeTo4CC();
  SLdrAttackTypeTo4CC(SLdrAttackTypeTo4CC&& other) = default;
  ~SLdrAttackTypeTo4CC();
  SLdrAttackTypeTo4CC& operator=(SLdrAttackTypeTo4CC&& other) = default;

  static void Load(SLdrAttackTypeTo4CC& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAttackTypeTo4CC& from, SLdrAttackTypeTo4CC& to);
  static SLdrAttackTypeTo4CC MakeCopy(const SLdrAttackTypeTo4CC& from);
};
CHECK_SIZEOF(SLdrAttackTypeTo4CC, 0x38);
