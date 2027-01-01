#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSurfaceControl final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > mSurface;

  SLdrSurfaceControl();
  SLdrSurfaceControl(SLdrSurfaceControl&& other) = default;
  ~SLdrSurfaceControl() override;
  SLdrSurfaceControl& operator=(SLdrSurfaceControl&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSurfaceControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSurfaceControl& from, SLdrSurfaceControl& to);
  static SLdrSurfaceControl MakeCopy(const SLdrSurfaceControl& from);
};
CHECK_SIZEOF(SLdrSurfaceControl, 0x18);
