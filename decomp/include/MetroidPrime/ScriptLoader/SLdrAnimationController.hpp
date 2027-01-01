#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderCharacterModel.hpp"

struct SLdrAnimationController final : SGOComponentProperties {
  rstl::rc_ptr< SLdrRenderCharacterModel > x8_;
  SLdrModelLightingData mModelLightingData;
  float x30_;
  float x34_;
  float x38_;
  bool x3c_;

  SLdrAnimationController();
  SLdrAnimationController(SLdrAnimationController&& other) = default;
  ~SLdrAnimationController() override;
  SLdrAnimationController& operator=(SLdrAnimationController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationController& from, SLdrAnimationController& to);
  static SLdrAnimationController MakeCopy(const SLdrAnimationController& from);
};
CHECK_SIZEOF(SLdrAnimationController, 0x40);
