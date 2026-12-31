#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIConvergenceData.hpp"

class CVelocityConvergenceData;

struct SLdrVelocityConvergenceData final : SLdrIConvergenceData {
  float mMaxVelocity;
  float mAcceleration;
  float mMaxDistance;

  SLdrVelocityConvergenceData();
  SLdrVelocityConvergenceData(SLdrVelocityConvergenceData&& other) = default;
  ~SLdrVelocityConvergenceData() override;
  SLdrVelocityConvergenceData& operator=(SLdrVelocityConvergenceData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IConvergenceData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIConvergenceData >& self) const override;
  rstl::auto_ptr< CVelocityConvergenceData > BuildTypedef(const rstl::rc_ptr< SLdrVelocityConvergenceData >& self) const;

  static void Load(SLdrVelocityConvergenceData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVelocityConvergenceData& from, SLdrVelocityConvergenceData& to);
  static SLdrVelocityConvergenceData MakeCopy(const SLdrVelocityConvergenceData& from);
};
CHECK_SIZEOF(SLdrVelocityConvergenceData, 0x18);
