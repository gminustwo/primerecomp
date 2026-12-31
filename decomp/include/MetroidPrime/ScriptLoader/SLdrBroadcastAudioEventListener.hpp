#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrBroadcastAudioEventListener final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x8_;
  CDataEnumBitField x30_;
  rstl::string x98_;
  bool xb0_;

  SLdrBroadcastAudioEventListener();
  SLdrBroadcastAudioEventListener(SLdrBroadcastAudioEventListener&& other) = default;
  ~SLdrBroadcastAudioEventListener() override;
  SLdrBroadcastAudioEventListener& operator=(SLdrBroadcastAudioEventListener&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBroadcastAudioEventListener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBroadcastAudioEventListener& from, SLdrBroadcastAudioEventListener& to);
  static SLdrBroadcastAudioEventListener MakeCopy(const SLdrBroadcastAudioEventListener& from);
};
CHECK_SIZEOF(SLdrBroadcastAudioEventListener, 0xb8);
