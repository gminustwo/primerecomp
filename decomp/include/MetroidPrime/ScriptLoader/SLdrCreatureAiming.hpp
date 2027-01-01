#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAimTargeting.hpp"

struct SLdrCreatureAiming final : SGOComponentProperties {
  rstl::string x8_;
  CVector3f x20_;
  rstl::string x30_;
  rstl::string x48_;
  rstl::string x60_;
  rstl::string x78_;
  TSLdrVector< rstl::rc_ptr< SLdrIAimTargeting > > x90_;
  float xb8_;
  float xbc_;
  float xc0_;
  float mAimLeadTime;

  SLdrCreatureAiming();
  SLdrCreatureAiming(SLdrCreatureAiming&& other) = default;
  ~SLdrCreatureAiming() override;
  SLdrCreatureAiming& operator=(SLdrCreatureAiming&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureAiming& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureAiming& from, SLdrCreatureAiming& to);
  static SLdrCreatureAiming MakeCopy(const SLdrCreatureAiming& from);
};
CHECK_SIZEOF(SLdrCreatureAiming, 0xc8);
