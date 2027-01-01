#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayAttackTypePayload final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrRelayAttackTypePayload();
  SLdrRelayAttackTypePayload(SLdrRelayAttackTypePayload&& other) = default;
  ~SLdrRelayAttackTypePayload() override;
  SLdrRelayAttackTypePayload& operator=(SLdrRelayAttackTypePayload&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayAttackTypePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayAttackTypePayload& from, SLdrRelayAttackTypePayload& to);
  static SLdrRelayAttackTypePayload MakeCopy(const SLdrRelayAttackTypePayload& from);
};
CHECK_SIZEOF(SLdrRelayAttackTypePayload, 0x10);
