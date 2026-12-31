#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMixStateTransitionData.hpp"

struct SLdrMusicStateController final : SGOComponentProperties {
  TSLdrVector< SLdrMixStateTransitionData > x8_;
  ELdrMixStateType mMixStateType;
  ELdrMixStateSynchronization mMixStateSynchronization;
  uint x38_;

  SLdrMusicStateController();
  SLdrMusicStateController(SLdrMusicStateController&& other) = default;
  ~SLdrMusicStateController() override;
  SLdrMusicStateController& operator=(SLdrMusicStateController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMusicStateController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMusicStateController& from, SLdrMusicStateController& to);
  static SLdrMusicStateController MakeCopy(const SLdrMusicStateController& from);
};
CHECK_SIZEOF(SLdrMusicStateController, 0x40);
