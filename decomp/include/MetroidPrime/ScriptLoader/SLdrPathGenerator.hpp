#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathGenerator final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  CMayaSpline x18_;
  CMayaSpline x50_;
  CMayaSpline x88_;
  CMayaSpline xc0_;
  CVector3f xf8_;
  int x104_;
  float x108_;
  uint x10c_;
  uint x110_;
  float x114_;
  float x118_;
  uint x11c_;
  float x120_;
  ELdrSplineAdvancementDirection mSplineAdvancementDirection;
  bool x128_;
  bool x129_;
  bool x12a_;
  bool x12b_;
  bool x12c_;
  bool x12d_;
  bool x12e_;
  bool x12f_;
  bool x130_;
  bool x131_;

  SLdrPathGenerator();
  SLdrPathGenerator(SLdrPathGenerator&& other) = default;
  ~SLdrPathGenerator() override;
  SLdrPathGenerator& operator=(SLdrPathGenerator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPathGenerator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathGenerator& from, SLdrPathGenerator& to);
  static SLdrPathGenerator MakeCopy(const SLdrPathGenerator& from);
};
CHECK_SIZEOF(SLdrPathGenerator, 0x138);
