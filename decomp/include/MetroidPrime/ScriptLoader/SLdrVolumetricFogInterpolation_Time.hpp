#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIVolumetricFogInterpolation.hpp"

class CVolumetricFogInterpolation_Time;

struct SLdrVolumetricFogInterpolation_Time final : SLdrIVolumetricFogInterpolation {
  rstl::rc_ptr< STypedefInterfaceProperties > mDeltaTimeModifier;
  CMayaSpline mSpline;

  SLdrVolumetricFogInterpolation_Time();
  SLdrVolumetricFogInterpolation_Time(SLdrVolumetricFogInterpolation_Time&& other) = default;
  ~SLdrVolumetricFogInterpolation_Time() override;
  SLdrVolumetricFogInterpolation_Time& operator=(SLdrVolumetricFogInterpolation_Time&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IVolumetricFogInterpolation > BuildTypedefInterface(const rstl::rc_ptr< SLdrIVolumetricFogInterpolation >& self) const override;
  rstl::auto_ptr< CVolumetricFogInterpolation_Time > BuildTypedef(const rstl::rc_ptr< SLdrVolumetricFogInterpolation_Time >& self) const;

  static void Load(SLdrVolumetricFogInterpolation_Time& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogInterpolation_Time& from, SLdrVolumetricFogInterpolation_Time& to);
  static SLdrVolumetricFogInterpolation_Time MakeCopy(const SLdrVolumetricFogInterpolation_Time& from);
};
CHECK_SIZEOF(SLdrVolumetricFogInterpolation_Time, 0x50);
