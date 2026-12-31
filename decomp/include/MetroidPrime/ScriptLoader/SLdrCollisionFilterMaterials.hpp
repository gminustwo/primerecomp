#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviors.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"

struct SLdrCollisionFilterMaterials final {
  SLdrCollisionFilters mCollisionFilters;
  SLdrCollisionBehaviors mCollisionBehaviors;

  SLdrCollisionFilterMaterials();
  SLdrCollisionFilterMaterials(SLdrCollisionFilterMaterials&& other) = default;
  ~SLdrCollisionFilterMaterials();
  SLdrCollisionFilterMaterials& operator=(SLdrCollisionFilterMaterials&& other) = default;

  static void Load(SLdrCollisionFilterMaterials& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilterMaterials& from, SLdrCollisionFilterMaterials& to);
  static SLdrCollisionFilterMaterials MakeCopy(const SLdrCollisionFilterMaterials& from);
};
CHECK_SIZEOF(SLdrCollisionFilterMaterials, 0x24);
