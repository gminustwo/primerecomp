#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayConditionalTest.hpp"

struct SLdrRelayConditional final : SGOComponentProperties {
  SLdrRelayConditionalTest x8_;
  SLdrRelayConditionalTest x44_;
  SLdrRelayConditionalTest x80_;
  SLdrRelayConditionalTest xbc_;
  bool xf8_;

  SLdrRelayConditional();
  SLdrRelayConditional(SLdrRelayConditional&& other) = default;
  ~SLdrRelayConditional() override;
  SLdrRelayConditional& operator=(SLdrRelayConditional&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayConditional& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayConditional& from, SLdrRelayConditional& to);
  static SLdrRelayConditional MakeCopy(const SLdrRelayConditional& from);
};
CHECK_SIZEOF(SLdrRelayConditional, 0x100);
