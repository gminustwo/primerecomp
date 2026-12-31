#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CLookAtRotationBehaviorData;

struct SLdrLookAtRotationBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mConvergence;

  SLdrLookAtRotationBehaviorData();
  SLdrLookAtRotationBehaviorData(SLdrLookAtRotationBehaviorData&& other) = default;
  ~SLdrLookAtRotationBehaviorData() override;
  SLdrLookAtRotationBehaviorData& operator=(SLdrLookAtRotationBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CLookAtRotationBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrLookAtRotationBehaviorData >& self) const;

  static void Load(SLdrLookAtRotationBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLookAtRotationBehaviorData& from, SLdrLookAtRotationBehaviorData& to);
  static SLdrLookAtRotationBehaviorData MakeCopy(const SLdrLookAtRotationBehaviorData& from);
};
CHECK_SIZEOF(SLdrLookAtRotationBehaviorData, 0x38);
