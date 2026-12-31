#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIConvergenceData.hpp"

class CPIDConvergenceData;

struct SLdrPIDConvergenceData final : SLdrIConvergenceData {
  ELdrPIDType mPIDType;
  float mProportional;
  float mIntegral;
  float mDerivative;
  float mTolerance;

  SLdrPIDConvergenceData();
  SLdrPIDConvergenceData(SLdrPIDConvergenceData&& other) = default;
  ~SLdrPIDConvergenceData() override;
  SLdrPIDConvergenceData& operator=(SLdrPIDConvergenceData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IConvergenceData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIConvergenceData >& self) const override;
  rstl::auto_ptr< CPIDConvergenceData > BuildTypedef(const rstl::rc_ptr< SLdrPIDConvergenceData >& self) const;

  static void Load(SLdrPIDConvergenceData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPIDConvergenceData& from, SLdrPIDConvergenceData& to);
  static SLdrPIDConvergenceData MakeCopy(const SLdrPIDConvergenceData& from);
};
CHECK_SIZEOF(SLdrPIDConvergenceData, 0x20);
