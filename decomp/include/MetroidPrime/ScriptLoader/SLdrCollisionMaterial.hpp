#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"

struct SLdrCollisionMaterial final {
  SLdrCollisionBehaviors mCollisionBehaviors;
  SLdrCollisionFilters mCollisionFilters;
  ELdrMaterialTypeEnum mMaterialTypeEnum;
  ELdrWorldTypeEnum mWorldTypeEnum;

  SLdrCollisionMaterial();
  SLdrCollisionMaterial(SLdrCollisionMaterial&& other) = default;
  ~SLdrCollisionMaterial();
  SLdrCollisionMaterial& operator=(SLdrCollisionMaterial&& other) = default;

  static void Load(SLdrCollisionMaterial& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionMaterial& from, SLdrCollisionMaterial& to);
  static SLdrCollisionMaterial MakeCopy(const SLdrCollisionMaterial& from);
};
CHECK_SIZEOF(SLdrCollisionMaterial, 0x2c);
