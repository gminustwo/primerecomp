#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"

struct SLdrGenericSplineControl final : SGOComponentProperties {
  CMayaSpline mSpline;
  SLdrConvergence x40_;
  SLdrConvergence x70_;
  uint xa0_;
  float xa4_;
  bool xa8_;
  bool xa9_;
  bool xaa_;

  SLdrGenericSplineControl();
  SLdrGenericSplineControl(SLdrGenericSplineControl&& other) = default;
  ~SLdrGenericSplineControl() override;
  SLdrGenericSplineControl& operator=(SLdrGenericSplineControl&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGenericSplineControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGenericSplineControl& from, SLdrGenericSplineControl& to);
  static SLdrGenericSplineControl MakeCopy(const SLdrGenericSplineControl& from);
};
CHECK_SIZEOF(SLdrGenericSplineControl, 0xb0);
