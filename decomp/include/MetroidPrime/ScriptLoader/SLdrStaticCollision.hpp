#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrStaticCollision final : SGOComponentProperties {
  CObjectId x8_;

  SLdrStaticCollision();
  SLdrStaticCollision(SLdrStaticCollision&& other) = default;
  ~SLdrStaticCollision() override;
  SLdrStaticCollision& operator=(SLdrStaticCollision&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrStaticCollision& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrStaticCollision& from, SLdrStaticCollision& to);
  static SLdrStaticCollision MakeCopy(const SLdrStaticCollision& from);
};
CHECK_SIZEOF(SLdrStaticCollision, 0x18);
