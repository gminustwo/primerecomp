#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBlackboardPhaseRelayWriter final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrBlackboardPhaseRelayWriter();
  SLdrBlackboardPhaseRelayWriter(SLdrBlackboardPhaseRelayWriter&& other) = default;
  ~SLdrBlackboardPhaseRelayWriter() override;
  SLdrBlackboardPhaseRelayWriter& operator=(SLdrBlackboardPhaseRelayWriter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBlackboardPhaseRelayWriter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBlackboardPhaseRelayWriter& from, SLdrBlackboardPhaseRelayWriter& to);
  static SLdrBlackboardPhaseRelayWriter MakeCopy(const SLdrBlackboardPhaseRelayWriter& from);
};
CHECK_SIZEOF(SLdrBlackboardPhaseRelayWriter, 0x10);
