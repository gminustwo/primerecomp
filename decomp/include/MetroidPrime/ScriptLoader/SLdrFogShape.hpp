#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "Kyoto/Math/CColorGradient.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFogShape final : SGOComponentProperties {
  CColor4f x8_;
  CColorGradient mColorGradient;
  CMayaSpline mSpline;
  ELdrFogShapeMode mFogShapeMode;
  float x13c_;

  SLdrFogShape();
  SLdrFogShape(SLdrFogShape&& other) = default;
  ~SLdrFogShape() override;
  SLdrFogShape& operator=(SLdrFogShape&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFogShape& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogShape& from, SLdrFogShape& to);
  static SLdrFogShape MakeCopy(const SLdrFogShape& from);
};
CHECK_SIZEOF(SLdrFogShape, 0x140);
