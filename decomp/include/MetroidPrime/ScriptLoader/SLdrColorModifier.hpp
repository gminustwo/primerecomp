#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "Kyoto/Math/CColorGradient.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorModifierOptions.hpp"

struct SLdrColorModifier final : SGOComponentProperties {
  CColor4f x8_;
  CColor4f x18_;
  CColorGradient mColorGradient;
  CMayaSpline mSpline;
  SLdrColorModifierOptions mColorModifierOptions;
  ELdrColorModifierMode mColorModifierMode;
  float x160_;
  float x164_;

  SLdrColorModifier();
  SLdrColorModifier(SLdrColorModifier&& other) = default;
  ~SLdrColorModifier() override;
  SLdrColorModifier& operator=(SLdrColorModifier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrColorModifier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorModifier& from, SLdrColorModifier& to);
  static SLdrColorModifier MakeCopy(const SLdrColorModifier& from);
};
CHECK_SIZEOF(SLdrColorModifier, 0x168);
