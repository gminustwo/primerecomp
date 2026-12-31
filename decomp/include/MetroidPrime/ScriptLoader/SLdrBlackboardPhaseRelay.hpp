#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBlackboardPhaseRelay final : SGOComponentProperties {
  CDataEnumValue x8_;
  uint xc_;

  SLdrBlackboardPhaseRelay();
  SLdrBlackboardPhaseRelay(SLdrBlackboardPhaseRelay&& other) = default;
  ~SLdrBlackboardPhaseRelay() override;
  SLdrBlackboardPhaseRelay& operator=(SLdrBlackboardPhaseRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBlackboardPhaseRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBlackboardPhaseRelay& from, SLdrBlackboardPhaseRelay& to);
  static SLdrBlackboardPhaseRelay MakeCopy(const SLdrBlackboardPhaseRelay& from);
};
CHECK_SIZEOF(SLdrBlackboardPhaseRelay, 0x10);
