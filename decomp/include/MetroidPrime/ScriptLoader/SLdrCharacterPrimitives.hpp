#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitive.hpp"

struct SLdrCharacterPrimitives final : SGOComponentProperties {
  TSLdrVector< SLdrCharacterPrimitive > x8_;

  SLdrCharacterPrimitives();
  SLdrCharacterPrimitives(SLdrCharacterPrimitives&& other) = default;
  ~SLdrCharacterPrimitives() override;
  SLdrCharacterPrimitives& operator=(SLdrCharacterPrimitives&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCharacterPrimitives& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCharacterPrimitives& from, SLdrCharacterPrimitives& to);
  static SLdrCharacterPrimitives MakeCopy(const SLdrCharacterPrimitives& from);
};
CHECK_SIZEOF(SLdrCharacterPrimitives, 0x30);
