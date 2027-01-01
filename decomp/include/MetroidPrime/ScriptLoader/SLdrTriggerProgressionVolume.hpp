#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerProgressionPhase.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerProgressionRadialData.hpp"

struct SLdrTriggerProgressionVolume final : SGOComponentProperties {
  SLdrTriggerProgressionRadialData mTriggerProgressionRadialData;
  SLdrTriggerProgressionPhase mTriggerProgressionPhase;
  ELdrTriggerProgressionType mTriggerProgressionType;

  SLdrTriggerProgressionVolume();
  SLdrTriggerProgressionVolume(SLdrTriggerProgressionVolume&& other) = default;
  ~SLdrTriggerProgressionVolume() override;
  SLdrTriggerProgressionVolume& operator=(SLdrTriggerProgressionVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTriggerProgressionVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerProgressionVolume& from, SLdrTriggerProgressionVolume& to);
  static SLdrTriggerProgressionVolume MakeCopy(const SLdrTriggerProgressionVolume& from);
};
CHECK_SIZEOF(SLdrTriggerProgressionVolume, 0x88);
