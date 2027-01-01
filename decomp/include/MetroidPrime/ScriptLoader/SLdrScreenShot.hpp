#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScreenShot final : SGOComponentProperties {
  ELdrScreenShotType mScreenShotType;
  int xc_;
  int x10_;

  SLdrScreenShot();
  SLdrScreenShot(SLdrScreenShot&& other) = default;
  ~SLdrScreenShot() override;
  SLdrScreenShot& operator=(SLdrScreenShot&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScreenShot& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScreenShot& from, SLdrScreenShot& to);
  static SLdrScreenShot MakeCopy(const SLdrScreenShot& from);
};
CHECK_SIZEOF(SLdrScreenShot, 0x18);
