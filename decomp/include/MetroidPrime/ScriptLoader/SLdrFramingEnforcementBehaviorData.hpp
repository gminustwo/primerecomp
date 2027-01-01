#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFramingEnforcementBehaviorData;

struct SLdrFramingEnforcementBehaviorData final : SLdrICameraBehaviorData {
  float x8_;
  bool mEnforceSides;
  bool mEnforceHeight;

  SLdrFramingEnforcementBehaviorData();
  SLdrFramingEnforcementBehaviorData(SLdrFramingEnforcementBehaviorData&& other) = default;
  ~SLdrFramingEnforcementBehaviorData() override;
  SLdrFramingEnforcementBehaviorData& operator=(SLdrFramingEnforcementBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFramingEnforcementBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFramingEnforcementBehaviorData >& self) const;

  static void Load(SLdrFramingEnforcementBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFramingEnforcementBehaviorData& from, SLdrFramingEnforcementBehaviorData& to);
  static SLdrFramingEnforcementBehaviorData MakeCopy(const SLdrFramingEnforcementBehaviorData& from);
};
CHECK_SIZEOF(SLdrFramingEnforcementBehaviorData, 0x10);
