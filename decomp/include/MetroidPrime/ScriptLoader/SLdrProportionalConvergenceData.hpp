#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIConvergenceData.hpp"

class CProportionalConvergenceData;

struct SLdrProportionalConvergenceData final : SLdrIConvergenceData {
  CMayaSpline mSpline;
  float mSpeed;

  SLdrProportionalConvergenceData();
  SLdrProportionalConvergenceData(SLdrProportionalConvergenceData&& other) = default;
  ~SLdrProportionalConvergenceData() override;
  SLdrProportionalConvergenceData& operator=(SLdrProportionalConvergenceData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IConvergenceData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIConvergenceData >& self) const override;
  rstl::auto_ptr< CProportionalConvergenceData > BuildTypedef(const rstl::rc_ptr< SLdrProportionalConvergenceData >& self) const;

  static void Load(SLdrProportionalConvergenceData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProportionalConvergenceData& from, SLdrProportionalConvergenceData& to);
  static SLdrProportionalConvergenceData MakeCopy(const SLdrProportionalConvergenceData& from);
};
CHECK_SIZEOF(SLdrProportionalConvergenceData, 0x48);
