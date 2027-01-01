#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderAnimatedModelSort final {
  ELdrWaterSortType mWaterSortType;
  uint x4_;
  bool x8_;

  SLdrRenderAnimatedModelSort();
  SLdrRenderAnimatedModelSort(SLdrRenderAnimatedModelSort&& other) = default;
  ~SLdrRenderAnimatedModelSort();
  SLdrRenderAnimatedModelSort& operator=(SLdrRenderAnimatedModelSort&& other) = default;

  static void Load(SLdrRenderAnimatedModelSort& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderAnimatedModelSort& from, SLdrRenderAnimatedModelSort& to);
  static SLdrRenderAnimatedModelSort MakeCopy(const SLdrRenderAnimatedModelSort& from);
};
CHECK_SIZEOF(SLdrRenderAnimatedModelSort, 0xc);
