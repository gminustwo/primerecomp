#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDINamedControllerActionPayload final : STypedefInterfaceProperties {
  ELdrMIDIControllerMessage mMIDIControllerMessage;
  uint xc_;

  SLdrMIDINamedControllerActionPayload();
  SLdrMIDINamedControllerActionPayload(SLdrMIDINamedControllerActionPayload&& other) = default;
  ~SLdrMIDINamedControllerActionPayload() override;
  SLdrMIDINamedControllerActionPayload& operator=(SLdrMIDINamedControllerActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDINamedControllerActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDINamedControllerActionPayload& from, SLdrMIDINamedControllerActionPayload& to);
  static SLdrMIDINamedControllerActionPayload MakeCopy(const SLdrMIDINamedControllerActionPayload& from);
};
CHECK_SIZEOF(SLdrMIDINamedControllerActionPayload, 0x10);
