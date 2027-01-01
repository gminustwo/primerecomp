#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrBloomEffectHint final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  rstl::rc_ptr< STypedefInterfaceProperties > x10_;
  rstl::rc_ptr< STypedefInterfaceProperties > x20_;
  bool x30_;

  SLdrBloomEffectHint();
  SLdrBloomEffectHint(SLdrBloomEffectHint&& other) = default;
  ~SLdrBloomEffectHint() override;
  SLdrBloomEffectHint& operator=(SLdrBloomEffectHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBloomEffectHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBloomEffectHint& from, SLdrBloomEffectHint& to);
  static SLdrBloomEffectHint MakeCopy(const SLdrBloomEffectHint& from);
};
CHECK_SIZEOF(SLdrBloomEffectHint, 0x38);
