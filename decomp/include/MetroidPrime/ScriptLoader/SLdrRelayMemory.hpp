#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayMemory final : SGOComponentProperties {
  TSLdrVector< int > x8_;
  uint x30_;
  uint x34_;
  uint x38_;
  bool x3c_;

  SLdrRelayMemory();
  SLdrRelayMemory(SLdrRelayMemory&& other) = default;
  ~SLdrRelayMemory() override;
  SLdrRelayMemory& operator=(SLdrRelayMemory&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayMemory& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayMemory& from, SLdrRelayMemory& to);
  static SLdrRelayMemory MakeCopy(const SLdrRelayMemory& from);
};
CHECK_SIZEOF(SLdrRelayMemory, 0x40);
