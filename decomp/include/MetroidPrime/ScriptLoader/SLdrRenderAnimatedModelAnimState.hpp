#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderAnimatedModelAnimState final {
  rstl::string x0_;
  bool x18_;

  SLdrRenderAnimatedModelAnimState();
  SLdrRenderAnimatedModelAnimState(SLdrRenderAnimatedModelAnimState&& other) = default;
  ~SLdrRenderAnimatedModelAnimState();
  SLdrRenderAnimatedModelAnimState& operator=(SLdrRenderAnimatedModelAnimState&& other) = default;

  static void Load(SLdrRenderAnimatedModelAnimState& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderAnimatedModelAnimState& from, SLdrRenderAnimatedModelAnimState& to);
  static SLdrRenderAnimatedModelAnimState MakeCopy(const SLdrRenderAnimatedModelAnimState& from);
};
CHECK_SIZEOF(SLdrRenderAnimatedModelAnimState, 0x20);
