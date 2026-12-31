#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBeam final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  CMayaSpline x78_;
  rstl::rc_ptr< STypedefInterfaceProperties > xb0_;
  CObjectId xc0_;
  float xd0_;
  bool xd4_;
  bool xd5_;

  SLdrBeam();
  SLdrBeam(SLdrBeam&& other) = default;
  ~SLdrBeam() override;
  SLdrBeam& operator=(SLdrBeam&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBeam& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBeam& from, SLdrBeam& to);
  static SLdrBeam MakeCopy(const SLdrBeam& from);
};
CHECK_SIZEOF(SLdrBeam, 0xd8);
