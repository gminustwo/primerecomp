#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLavaFlowSurface final : SGOComponentProperties {
  CObjectId x8_;
  CObjectId x18_;
  CObjectId x28_;
  CObjectId x38_;
  CMayaSpline x48_;
  CMayaSpline x80_;
  CObjectId xb8_;
  float xc8_;
  float xcc_;
  float xd0_;
  float xd4_;
  float xd8_;
  float xdc_;

  SLdrLavaFlowSurface();
  SLdrLavaFlowSurface(SLdrLavaFlowSurface&& other) = default;
  ~SLdrLavaFlowSurface() override;
  SLdrLavaFlowSurface& operator=(SLdrLavaFlowSurface&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLavaFlowSurface& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLavaFlowSurface& from, SLdrLavaFlowSurface& to);
  static SLdrLavaFlowSurface MakeCopy(const SLdrLavaFlowSurface& from);
};
CHECK_SIZEOF(SLdrLavaFlowSurface, 0xe0);
