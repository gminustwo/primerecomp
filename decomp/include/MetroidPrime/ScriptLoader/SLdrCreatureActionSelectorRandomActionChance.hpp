#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureActionSelectorRandomActionChance final {
  rstl::rc_ptr< STypedefInterfaceProperties > mCondition;
  float mWeight;

  SLdrCreatureActionSelectorRandomActionChance();
  SLdrCreatureActionSelectorRandomActionChance(SLdrCreatureActionSelectorRandomActionChance&& other) = default;
  ~SLdrCreatureActionSelectorRandomActionChance();
  SLdrCreatureActionSelectorRandomActionChance& operator=(SLdrCreatureActionSelectorRandomActionChance&& other) = default;

  static void Load(SLdrCreatureActionSelectorRandomActionChance& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionSelectorRandomActionChance& from, SLdrCreatureActionSelectorRandomActionChance& to);
  static SLdrCreatureActionSelectorRandomActionChance MakeCopy(const SLdrCreatureActionSelectorRandomActionChance& from);
};
CHECK_SIZEOF(SLdrCreatureActionSelectorRandomActionChance, 0x18);
