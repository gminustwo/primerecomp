#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioObstruction final : SGOComponentProperties {
  ELdrAudioObstructionType mAudioObstructionType;

  SLdrAudioObstruction();
  SLdrAudioObstruction(SLdrAudioObstruction&& other) = default;
  ~SLdrAudioObstruction() override;
  SLdrAudioObstruction& operator=(SLdrAudioObstruction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioObstruction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioObstruction& from, SLdrAudioObstruction& to);
  static SLdrAudioObstruction MakeCopy(const SLdrAudioObstruction& from);
};
CHECK_SIZEOF(SLdrAudioObstruction, 0x10);
