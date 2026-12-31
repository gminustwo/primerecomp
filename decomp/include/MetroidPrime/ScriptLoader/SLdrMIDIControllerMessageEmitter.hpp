#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIControllerMessageEmitter final : SGOComponentProperties {
  int x8_;
  ELdrMIDIControllerMessage mMIDIControllerMessage;
  uint x10_;

  SLdrMIDIControllerMessageEmitter();
  SLdrMIDIControllerMessageEmitter(SLdrMIDIControllerMessageEmitter&& other) = default;
  ~SLdrMIDIControllerMessageEmitter() override;
  SLdrMIDIControllerMessageEmitter& operator=(SLdrMIDIControllerMessageEmitter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIControllerMessageEmitter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIControllerMessageEmitter& from, SLdrMIDIControllerMessageEmitter& to);
  static SLdrMIDIControllerMessageEmitter MakeCopy(const SLdrMIDIControllerMessageEmitter& from);
};
CHECK_SIZEOF(SLdrMIDIControllerMessageEmitter, 0x18);
