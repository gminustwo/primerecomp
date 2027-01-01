#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRetronome final : SGOComponentProperties {
  float x8_;
  ELdrMusicDataRetronomeTrack mMusicDataRetronomeTrack;
  bool x10_;
  bool x11_;
  bool x12_;
  bool x13_;

  SLdrRetronome();
  SLdrRetronome(SLdrRetronome&& other) = default;
  ~SLdrRetronome() override;
  SLdrRetronome& operator=(SLdrRetronome&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRetronome& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRetronome& from, SLdrRetronome& to);
  static SLdrRetronome MakeCopy(const SLdrRetronome& from);
};
CHECK_SIZEOF(SLdrRetronome, 0x18);
