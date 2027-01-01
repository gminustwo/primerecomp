#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCharacterPrimitivesCollision final : SGOComponentProperties {
  SLdrCharacterPrimitivesCollision();
  SLdrCharacterPrimitivesCollision(SLdrCharacterPrimitivesCollision&& other) = default;
  ~SLdrCharacterPrimitivesCollision() override;
  SLdrCharacterPrimitivesCollision& operator=(SLdrCharacterPrimitivesCollision&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCharacterPrimitivesCollision& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCharacterPrimitivesCollision& from, SLdrCharacterPrimitivesCollision& to);
  static SLdrCharacterPrimitivesCollision MakeCopy(const SLdrCharacterPrimitivesCollision& from);
};
CHECK_SIZEOF(SLdrCharacterPrimitivesCollision, 0x8);
