#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderWorldFlags.hpp"

struct SLdrRenderWorld final : SGOComponentProperties {
  CObjectId x8_;
  SLdrModelLightingData mModelLightingData;
  SLdrRenderWorldFlags mRenderWorldFlags;

  SLdrRenderWorld();
  SLdrRenderWorld(SLdrRenderWorld&& other) = default;
  ~SLdrRenderWorld() override;
  SLdrRenderWorld& operator=(SLdrRenderWorld&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRenderWorld& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderWorld& from, SLdrRenderWorld& to);
  static SLdrRenderWorld MakeCopy(const SLdrRenderWorld& from);
};
CHECK_SIZEOF(SLdrRenderWorld, 0x38);
