#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFOVInputBehaviorData;

struct SLdrFOVInputBehaviorData final : SLdrICameraBehaviorData {
  rstl::rc_ptr< STypedefInterfaceProperties > mInput;
  CMayaSpline mSpline;

  SLdrFOVInputBehaviorData();
  SLdrFOVInputBehaviorData(SLdrFOVInputBehaviorData&& other) = default;
  ~SLdrFOVInputBehaviorData() override;
  SLdrFOVInputBehaviorData& operator=(SLdrFOVInputBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFOVInputBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFOVInputBehaviorData >& self) const;

  static void Load(SLdrFOVInputBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFOVInputBehaviorData& from, SLdrFOVInputBehaviorData& to);
  static SLdrFOVInputBehaviorData MakeCopy(const SLdrFOVInputBehaviorData& from);
};
CHECK_SIZEOF(SLdrFOVInputBehaviorData, 0x50);
