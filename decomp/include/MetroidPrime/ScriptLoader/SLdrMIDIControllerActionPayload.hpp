#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIControllerActionPayload final : STypedefInterfaceProperties {
  uint x8_;
  uint xc_;
  uint x10_;
  uint x14_;

  SLdrMIDIControllerActionPayload();
  SLdrMIDIControllerActionPayload(SLdrMIDIControllerActionPayload&& other) = default;
  ~SLdrMIDIControllerActionPayload() override;
  SLdrMIDIControllerActionPayload& operator=(SLdrMIDIControllerActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDIControllerActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIControllerActionPayload& from, SLdrMIDIControllerActionPayload& to);
  static SLdrMIDIControllerActionPayload MakeCopy(const SLdrMIDIControllerActionPayload& from);
};
CHECK_SIZEOF(SLdrMIDIControllerActionPayload, 0x18);
