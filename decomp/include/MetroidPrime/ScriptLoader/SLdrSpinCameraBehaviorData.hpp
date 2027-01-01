#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CSpinCameraBehaviorData;

struct SLdrSpinCameraBehaviorData final : SLdrICameraBehaviorData {
  float mRotationSpeed;

  SLdrSpinCameraBehaviorData();
  SLdrSpinCameraBehaviorData(SLdrSpinCameraBehaviorData&& other) = default;
  ~SLdrSpinCameraBehaviorData() override;
  SLdrSpinCameraBehaviorData& operator=(SLdrSpinCameraBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CSpinCameraBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrSpinCameraBehaviorData >& self) const;

  static void Load(SLdrSpinCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpinCameraBehaviorData& from, SLdrSpinCameraBehaviorData& to);
  static SLdrSpinCameraBehaviorData MakeCopy(const SLdrSpinCameraBehaviorData& from);
};
CHECK_SIZEOF(SLdrSpinCameraBehaviorData, 0x10);
