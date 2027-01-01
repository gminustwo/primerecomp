#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffectExternalVariableDefaultInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"

struct SLdrEffect final : SGOComponentProperties {
  CObjectId x8_;
  SLdrModelLightingData mModelLightingData;
  TSLdrVector< SLdrEffectExternalVariableDefaultInfo > x30_;
  int x58_;
  float mUpdateTimeOffset;
  ELdrRenderTargetScene mRenderTargetScene;
  bool x64_;
  bool x65_;
  bool x66_;
  bool x67_;
  bool x68_;
  bool x69_;
  bool x6a_;
  bool x6b_;

  SLdrEffect();
  SLdrEffect(SLdrEffect&& other) = default;
  ~SLdrEffect() override;
  SLdrEffect& operator=(SLdrEffect&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEffect& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEffect& from, SLdrEffect& to);
  static SLdrEffect MakeCopy(const SLdrEffect& from);
};
CHECK_SIZEOF(SLdrEffect, 0x70);
