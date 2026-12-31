#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIChannelActionPayload final : STypedefInterfaceProperties {
  uint x8_;

  SLdrMIDIChannelActionPayload();
  SLdrMIDIChannelActionPayload(SLdrMIDIChannelActionPayload&& other) = default;
  ~SLdrMIDIChannelActionPayload() override;
  SLdrMIDIChannelActionPayload& operator=(SLdrMIDIChannelActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDIChannelActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIChannelActionPayload& from, SLdrMIDIChannelActionPayload& to);
  static SLdrMIDIChannelActionPayload MakeCopy(const SLdrMIDIChannelActionPayload& from);
};
CHECK_SIZEOF(SLdrMIDIChannelActionPayload, 0x10);
