#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"

struct SLdrMIDIReceiver final : SGOComponentProperties {
  CDataEnumValue x8_;
  TSLdrVector< rstl::rc_ptr< SLdrMIDINoteEventCriteria > > x10_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x38_;
  bool x60_;

  SLdrMIDIReceiver();
  SLdrMIDIReceiver(SLdrMIDIReceiver&& other) = default;
  ~SLdrMIDIReceiver() override;
  SLdrMIDIReceiver& operator=(SLdrMIDIReceiver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIReceiver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIReceiver& from, SLdrMIDIReceiver& to);
  static SLdrMIDIReceiver MakeCopy(const SLdrMIDIReceiver& from);
};
CHECK_SIZEOF(SLdrMIDIReceiver, 0x68);
