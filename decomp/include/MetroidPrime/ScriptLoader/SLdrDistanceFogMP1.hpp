#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNearFarPlane_MP1Typedef.hpp"

struct SLdrDistanceFogMP1 final : SGOComponentProperties {
  SLdrColor_MP1Typedef mColor;
  SLdrNearFarPlane_MP1Typedef mRange;
  SLdrNearFarPlane_MP1Typedef mRangeDelta;
  int mFogMode;
  float mColorDelta;
  bool mExplicit;

  SLdrDistanceFogMP1();
  SLdrDistanceFogMP1(SLdrDistanceFogMP1&& other) = default;
  ~SLdrDistanceFogMP1() override;
  SLdrDistanceFogMP1& operator=(SLdrDistanceFogMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDistanceFogMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDistanceFogMP1& from, SLdrDistanceFogMP1& to);
  static SLdrDistanceFogMP1 MakeCopy(const SLdrDistanceFogMP1& from);
};
CHECK_SIZEOF(SLdrDistanceFogMP1, 0x38);
