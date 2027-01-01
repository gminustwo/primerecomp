#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrMIDITransmitter final : SGOComponentProperties {
  CDataEnumValue x8_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x10_;
  ELdrMIDITransmitterMode mMIDITransmitterMode;
  uint x3c_;
  uint x40_;
  bool x44_;

  SLdrMIDITransmitter();
  SLdrMIDITransmitter(SLdrMIDITransmitter&& other) = default;
  ~SLdrMIDITransmitter() override;
  SLdrMIDITransmitter& operator=(SLdrMIDITransmitter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDITransmitter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDITransmitter& from, SLdrMIDITransmitter& to);
  static SLdrMIDITransmitter MakeCopy(const SLdrMIDITransmitter& from);
};
CHECK_SIZEOF(SLdrMIDITransmitter, 0x48);
