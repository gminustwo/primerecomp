#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIConvergenceData.hpp"

class CGaussianConvergenceData;

struct SLdrGaussianConvergenceData final : SLdrIConvergenceData {
  float mSigma;

  SLdrGaussianConvergenceData();
  SLdrGaussianConvergenceData(SLdrGaussianConvergenceData&& other) = default;
  ~SLdrGaussianConvergenceData() override;
  SLdrGaussianConvergenceData& operator=(SLdrGaussianConvergenceData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IConvergenceData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIConvergenceData >& self) const override;
  rstl::auto_ptr< CGaussianConvergenceData > BuildTypedef(const rstl::rc_ptr< SLdrGaussianConvergenceData >& self) const;

  static void Load(SLdrGaussianConvergenceData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGaussianConvergenceData& from, SLdrGaussianConvergenceData& to);
  static SLdrGaussianConvergenceData MakeCopy(const SLdrGaussianConvergenceData& from);
};
CHECK_SIZEOF(SLdrGaussianConvergenceData, 0x10);
