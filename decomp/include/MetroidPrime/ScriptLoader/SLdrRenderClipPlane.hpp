#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderClipPlane final : SGOComponentProperties {
  SLdrRenderClipPlane();
  SLdrRenderClipPlane(SLdrRenderClipPlane&& other) = default;
  ~SLdrRenderClipPlane() override;
  SLdrRenderClipPlane& operator=(SLdrRenderClipPlane&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRenderClipPlane& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);

  static SLdrRenderClipPlane MakeCopy(const SLdrRenderClipPlane& from);
};
CHECK_SIZEOF(SLdrRenderClipPlane, 0x8);
