#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIBloomEffectInterpolation.hpp"

class CBloomEffectInterpolation_Time;

struct SLdrBloomEffectInterpolation_Time final : SLdrIBloomEffectInterpolation {
  float x8_;

  SLdrBloomEffectInterpolation_Time();
  SLdrBloomEffectInterpolation_Time(SLdrBloomEffectInterpolation_Time&& other) = default;
  ~SLdrBloomEffectInterpolation_Time() override;
  SLdrBloomEffectInterpolation_Time& operator=(SLdrBloomEffectInterpolation_Time&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IBloomEffectInterpolation > BuildTypedefInterface(const rstl::rc_ptr< SLdrIBloomEffectInterpolation >& self) const override;
  rstl::auto_ptr< CBloomEffectInterpolation_Time > BuildTypedef(const rstl::rc_ptr< SLdrBloomEffectInterpolation_Time >& self) const;

  static void Load(SLdrBloomEffectInterpolation_Time& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBloomEffectInterpolation_Time& from, SLdrBloomEffectInterpolation_Time& to);
  static SLdrBloomEffectInterpolation_Time MakeCopy(const SLdrBloomEffectInterpolation_Time& from);
};
CHECK_SIZEOF(SLdrBloomEffectInterpolation_Time, 0x10);
