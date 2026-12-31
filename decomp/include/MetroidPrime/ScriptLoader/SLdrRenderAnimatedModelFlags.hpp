#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderAnimatedModelFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;

  SLdrRenderAnimatedModelFlags();
  SLdrRenderAnimatedModelFlags(SLdrRenderAnimatedModelFlags&& other) = default;
  ~SLdrRenderAnimatedModelFlags();
  SLdrRenderAnimatedModelFlags& operator=(SLdrRenderAnimatedModelFlags&& other) = default;

  static void Load(SLdrRenderAnimatedModelFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderAnimatedModelFlags& from, SLdrRenderAnimatedModelFlags& to);
  static SLdrRenderAnimatedModelFlags MakeCopy(const SLdrRenderAnimatedModelFlags& from);
};
CHECK_SIZEOF(SLdrRenderAnimatedModelFlags, 0x7);
