#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMusicSystemTransport final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  bool x78_;
  bool x79_;

  SLdrMusicSystemTransport();
  SLdrMusicSystemTransport(SLdrMusicSystemTransport&& other) = default;
  ~SLdrMusicSystemTransport() override;
  SLdrMusicSystemTransport& operator=(SLdrMusicSystemTransport&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMusicSystemTransport& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMusicSystemTransport& from, SLdrMusicSystemTransport& to);
  static SLdrMusicSystemTransport MakeCopy(const SLdrMusicSystemTransport& from);
};
CHECK_SIZEOF(SLdrMusicSystemTransport, 0x80);
