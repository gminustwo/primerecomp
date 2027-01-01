#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIChannelDoubleActionPayload final : STypedefInterfaceProperties {
  int x8_;
  uint xc_;
  bool x10_;

  SLdrMIDIChannelDoubleActionPayload();
  SLdrMIDIChannelDoubleActionPayload(SLdrMIDIChannelDoubleActionPayload&& other) = default;
  ~SLdrMIDIChannelDoubleActionPayload() override;
  SLdrMIDIChannelDoubleActionPayload& operator=(SLdrMIDIChannelDoubleActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDIChannelDoubleActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIChannelDoubleActionPayload& from, SLdrMIDIChannelDoubleActionPayload& to);
  static SLdrMIDIChannelDoubleActionPayload MakeCopy(const SLdrMIDIChannelDoubleActionPayload& from);
};
CHECK_SIZEOF(SLdrMIDIChannelDoubleActionPayload, 0x18);
