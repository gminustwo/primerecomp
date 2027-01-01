#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIValueOverride final : STypedefInterfaceProperties {
  uint x8_;

  SLdrMIDIValueOverride();
  SLdrMIDIValueOverride(SLdrMIDIValueOverride&& other) = default;
  ~SLdrMIDIValueOverride() override;
  SLdrMIDIValueOverride& operator=(SLdrMIDIValueOverride&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDIValueOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIValueOverride& from, SLdrMIDIValueOverride& to);
  static SLdrMIDIValueOverride MakeCopy(const SLdrMIDIValueOverride& from);
};
CHECK_SIZEOF(SLdrMIDIValueOverride, 0x10);
