#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorRandomActionChance.hpp"

struct SLdrCreatureActionSelectorRandomAction final {
  CDataEnumValue mAction;
  TSLdrVector< SLdrCreatureActionSelectorRandomActionChance > mChances;

  SLdrCreatureActionSelectorRandomAction();
  SLdrCreatureActionSelectorRandomAction(SLdrCreatureActionSelectorRandomAction&& other) = default;
  ~SLdrCreatureActionSelectorRandomAction();
  SLdrCreatureActionSelectorRandomAction& operator=(SLdrCreatureActionSelectorRandomAction&& other) = default;

  static void Load(SLdrCreatureActionSelectorRandomAction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionSelectorRandomAction& from, SLdrCreatureActionSelectorRandomAction& to);
  static SLdrCreatureActionSelectorRandomAction MakeCopy(const SLdrCreatureActionSelectorRandomAction& from);
};
CHECK_SIZEOF(SLdrCreatureActionSelectorRandomAction, 0x30);
