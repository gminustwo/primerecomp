#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CRotationBehaviorData;

struct SLdrRotationBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mConvergence;

  SLdrRotationBehaviorData();
  SLdrRotationBehaviorData(SLdrRotationBehaviorData&& other) = default;
  ~SLdrRotationBehaviorData() override;
  SLdrRotationBehaviorData& operator=(SLdrRotationBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CRotationBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrRotationBehaviorData >& self) const;

  static void Load(SLdrRotationBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRotationBehaviorData& from, SLdrRotationBehaviorData& to);
  static SLdrRotationBehaviorData MakeCopy(const SLdrRotationBehaviorData& from);
};
CHECK_SIZEOF(SLdrRotationBehaviorData, 0x38);
