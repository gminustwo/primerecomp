#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIConvergenceData.hpp"

class CSpringConvergenceData;

struct SLdrSpringConvergenceData final : SLdrIConvergenceData {
  float mSpringConstant;
  float mDampingConstant;
  float x10_;
  float mMaxDistance;
  float mTimeScale;
  bool mCriticalDamping;

  SLdrSpringConvergenceData();
  SLdrSpringConvergenceData(SLdrSpringConvergenceData&& other) = default;
  ~SLdrSpringConvergenceData() override;
  SLdrSpringConvergenceData& operator=(SLdrSpringConvergenceData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IConvergenceData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIConvergenceData >& self) const override;
  rstl::auto_ptr< CSpringConvergenceData > BuildTypedef(const rstl::rc_ptr< SLdrSpringConvergenceData >& self) const;

  static void Load(SLdrSpringConvergenceData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpringConvergenceData& from, SLdrSpringConvergenceData& to);
  static SLdrSpringConvergenceData MakeCopy(const SLdrSpringConvergenceData& from);
};
CHECK_SIZEOF(SLdrSpringConvergenceData, 0x20);
