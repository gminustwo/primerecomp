#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayFrameDelay final : SGOComponentProperties {
  bool x8_;

  SLdrRelayFrameDelay();
  SLdrRelayFrameDelay(SLdrRelayFrameDelay&& other) = default;
  ~SLdrRelayFrameDelay() override;
  SLdrRelayFrameDelay& operator=(SLdrRelayFrameDelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRelayFrameDelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayFrameDelay& from, SLdrRelayFrameDelay& to);
  static SLdrRelayFrameDelay MakeCopy(const SLdrRelayFrameDelay& from);
};
CHECK_SIZEOF(SLdrRelayFrameDelay, 0x10);
