#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseCombinatorWeights final {
  TSLdrVector< CDataEnumValue > mTags;
  float mWeight;

  SLdrPhaseCombinatorWeights();
  SLdrPhaseCombinatorWeights(SLdrPhaseCombinatorWeights&& other) = default;
  ~SLdrPhaseCombinatorWeights();
  SLdrPhaseCombinatorWeights& operator=(SLdrPhaseCombinatorWeights&& other) = default;

  static void Load(SLdrPhaseCombinatorWeights& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseCombinatorWeights& from, SLdrPhaseCombinatorWeights& to);
  static SLdrPhaseCombinatorWeights MakeCopy(const SLdrPhaseCombinatorWeights& from);
};
CHECK_SIZEOF(SLdrPhaseCombinatorWeights, 0x30);
