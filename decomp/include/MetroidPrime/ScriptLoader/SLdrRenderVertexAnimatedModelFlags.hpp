#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderVertexAnimatedModelFlags final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrRenderVertexAnimatedModelFlags();
  SLdrRenderVertexAnimatedModelFlags(SLdrRenderVertexAnimatedModelFlags&& other) = default;
  ~SLdrRenderVertexAnimatedModelFlags();
  SLdrRenderVertexAnimatedModelFlags& operator=(SLdrRenderVertexAnimatedModelFlags&& other) = default;

  static void Load(SLdrRenderVertexAnimatedModelFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderVertexAnimatedModelFlags& from, SLdrRenderVertexAnimatedModelFlags& to);
  static SLdrRenderVertexAnimatedModelFlags MakeCopy(const SLdrRenderVertexAnimatedModelFlags& from);
};
CHECK_SIZEOF(SLdrRenderVertexAnimatedModelFlags, 0x3);
