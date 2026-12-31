#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderWorldFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;

  SLdrRenderWorldFlags();
  SLdrRenderWorldFlags(SLdrRenderWorldFlags&& other) = default;
  ~SLdrRenderWorldFlags();
  SLdrRenderWorldFlags& operator=(SLdrRenderWorldFlags&& other) = default;

  static void Load(SLdrRenderWorldFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderWorldFlags& from, SLdrRenderWorldFlags& to);
  static SLdrRenderWorldFlags MakeCopy(const SLdrRenderWorldFlags& from);
};
CHECK_SIZEOF(SLdrRenderWorldFlags, 0x4);
