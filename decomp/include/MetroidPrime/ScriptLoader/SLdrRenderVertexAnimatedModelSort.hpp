#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderVertexAnimatedModelSort final {
  ELdrWaterSortType mWaterSortType;
  uint x4_;
  bool x8_;

  SLdrRenderVertexAnimatedModelSort();
  SLdrRenderVertexAnimatedModelSort(SLdrRenderVertexAnimatedModelSort&& other) = default;
  ~SLdrRenderVertexAnimatedModelSort();
  SLdrRenderVertexAnimatedModelSort& operator=(SLdrRenderVertexAnimatedModelSort&& other) = default;

  static void Load(SLdrRenderVertexAnimatedModelSort& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderVertexAnimatedModelSort& from, SLdrRenderVertexAnimatedModelSort& to);
  static SLdrRenderVertexAnimatedModelSort MakeCopy(const SLdrRenderVertexAnimatedModelSort& from);
};
CHECK_SIZEOF(SLdrRenderVertexAnimatedModelSort, 0xc);
