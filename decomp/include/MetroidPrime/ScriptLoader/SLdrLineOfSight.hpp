#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLineOfSight final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  rstl::string x18_;
  CVector3f x30_;
  float x3c_;

  SLdrLineOfSight();
  SLdrLineOfSight(SLdrLineOfSight&& other) = default;
  ~SLdrLineOfSight() override;
  SLdrLineOfSight& operator=(SLdrLineOfSight&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLineOfSight& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLineOfSight& from, SLdrLineOfSight& to);
  static SLdrLineOfSight MakeCopy(const SLdrLineOfSight& from);
};
CHECK_SIZEOF(SLdrLineOfSight, 0x40);
