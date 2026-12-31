#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrBroadcastAudioEvent final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x18_;
  bool x40_;
  bool x41_;
  bool x42_;

  SLdrBroadcastAudioEvent();
  SLdrBroadcastAudioEvent(SLdrBroadcastAudioEvent&& other) = default;
  ~SLdrBroadcastAudioEvent() override;
  SLdrBroadcastAudioEvent& operator=(SLdrBroadcastAudioEvent&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBroadcastAudioEvent& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBroadcastAudioEvent& from, SLdrBroadcastAudioEvent& to);
  static SLdrBroadcastAudioEvent MakeCopy(const SLdrBroadcastAudioEvent& from);
};
CHECK_SIZEOF(SLdrBroadcastAudioEvent, 0x48);
