#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDINoteEmitter final : SGOComponentProperties {
  int x8_;
  int xc_;
  int x10_;

  SLdrMIDINoteEmitter();
  SLdrMIDINoteEmitter(SLdrMIDINoteEmitter&& other) = default;
  ~SLdrMIDINoteEmitter() override;
  SLdrMIDINoteEmitter& operator=(SLdrMIDINoteEmitter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDINoteEmitter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDINoteEmitter& from, SLdrMIDINoteEmitter& to);
  static SLdrMIDINoteEmitter MakeCopy(const SLdrMIDINoteEmitter& from);
};
CHECK_SIZEOF(SLdrMIDINoteEmitter, 0x18);
