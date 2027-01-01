#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrVolumetricFogHint final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  rstl::rc_ptr< STypedefInterfaceProperties > x10_;
  rstl::rc_ptr< STypedefInterfaceProperties > x20_;
  bool x30_;

  SLdrVolumetricFogHint();
  SLdrVolumetricFogHint(SLdrVolumetricFogHint&& other) = default;
  ~SLdrVolumetricFogHint() override;
  SLdrVolumetricFogHint& operator=(SLdrVolumetricFogHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVolumetricFogHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogHint& from, SLdrVolumetricFogHint& to);
  static SLdrVolumetricFogHint MakeCopy(const SLdrVolumetricFogHint& from);
};
CHECK_SIZEOF(SLdrVolumetricFogHint, 0x38);
