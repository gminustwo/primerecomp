#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderStaticModelSort final {
  ELdrWaterSortType mWaterSortType;
  uint x4_;

  SLdrRenderStaticModelSort();
  SLdrRenderStaticModelSort(SLdrRenderStaticModelSort&& other) = default;
  ~SLdrRenderStaticModelSort();
  SLdrRenderStaticModelSort& operator=(SLdrRenderStaticModelSort&& other) = default;

  static void Load(SLdrRenderStaticModelSort& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderStaticModelSort& from, SLdrRenderStaticModelSort& to);
  static SLdrRenderStaticModelSort MakeCopy(const SLdrRenderStaticModelSort& from);
};
CHECK_SIZEOF(SLdrRenderStaticModelSort, 0x8);
