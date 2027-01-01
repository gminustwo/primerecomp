#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSequenceRhythmActionPayload final : STypedefInterfaceProperties {
  ELdrSequenceRhythm mSequenceRhythm;

  SLdrSequenceRhythmActionPayload();
  SLdrSequenceRhythmActionPayload(SLdrSequenceRhythmActionPayload&& other) = default;
  ~SLdrSequenceRhythmActionPayload() override;
  SLdrSequenceRhythmActionPayload& operator=(SLdrSequenceRhythmActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrSequenceRhythmActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSequenceRhythmActionPayload& from, SLdrSequenceRhythmActionPayload& to);
  static SLdrSequenceRhythmActionPayload MakeCopy(const SLdrSequenceRhythmActionPayload& from);
};
CHECK_SIZEOF(SLdrSequenceRhythmActionPayload, 0x10);
