#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderGroup final : SGOComponentProperties {
  ELdrRenderGroupType mRenderGroupType;

  SLdrRenderGroup();
  SLdrRenderGroup(SLdrRenderGroup&& other) = default;
  ~SLdrRenderGroup() override;
  SLdrRenderGroup& operator=(SLdrRenderGroup&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRenderGroup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderGroup& from, SLdrRenderGroup& to);
  static SLdrRenderGroup MakeCopy(const SLdrRenderGroup& from);
};
CHECK_SIZEOF(SLdrRenderGroup, 0x10);
