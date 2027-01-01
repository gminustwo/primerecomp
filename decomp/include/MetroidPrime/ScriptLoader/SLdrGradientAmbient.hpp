#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGradientAmbient final : SGOComponentProperties {
  CColor4f x8_;
  CColor4f x18_;
  float x28_;
  ELdrRenderTargetScene mRenderTargetScene;

  SLdrGradientAmbient();
  SLdrGradientAmbient(SLdrGradientAmbient&& other) = default;
  ~SLdrGradientAmbient() override;
  SLdrGradientAmbient& operator=(SLdrGradientAmbient&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGradientAmbient& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGradientAmbient& from, SLdrGradientAmbient& to);
  static SLdrGradientAmbient MakeCopy(const SLdrGradientAmbient& from);
};
CHECK_SIZEOF(SLdrGradientAmbient, 0x30);
