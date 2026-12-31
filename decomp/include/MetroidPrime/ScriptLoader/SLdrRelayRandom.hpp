#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayRandom final : SGOComponentProperties {
  int x8_;
  int xc_;
  int x10_;
  int x14_;
  int x18_;
  bool x1c_;
  bool x1d_;
  bool x1e_;
  bool x1f_;
  bool x20_;

  SLdrRelayRandom();
  SLdrRelayRandom(SLdrRelayRandom&& other) = default;
  ~SLdrRelayRandom() override;
  SLdrRelayRandom& operator=(SLdrRelayRandom&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayRandom& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayRandom& from, SLdrRelayRandom& to);
  static SLdrRelayRandom MakeCopy(const SLdrRelayRandom& from);
};
CHECK_SIZEOF(SLdrRelayRandom, 0x28);
