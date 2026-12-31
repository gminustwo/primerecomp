#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRoomOcclusionOverrideMP1 final : SGOComponentProperties {
  SLdrRoomOcclusionOverrideMP1();
  SLdrRoomOcclusionOverrideMP1(SLdrRoomOcclusionOverrideMP1&& other) = default;
  ~SLdrRoomOcclusionOverrideMP1() override;
  SLdrRoomOcclusionOverrideMP1& operator=(SLdrRoomOcclusionOverrideMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRoomOcclusionOverrideMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRoomOcclusionOverrideMP1& from, SLdrRoomOcclusionOverrideMP1& to);
  static SLdrRoomOcclusionOverrideMP1 MakeCopy(const SLdrRoomOcclusionOverrideMP1& from);
};
CHECK_SIZEOF(SLdrRoomOcclusionOverrideMP1, 0x8);
