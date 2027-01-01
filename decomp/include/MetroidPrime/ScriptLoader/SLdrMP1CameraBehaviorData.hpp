#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CMP1CameraBehaviorData;

struct SLdrMP1CameraBehaviorData final : SLdrICameraBehaviorData {
  SLdrMP1CameraBehaviorData();
  SLdrMP1CameraBehaviorData(SLdrMP1CameraBehaviorData&& other) = default;
  ~SLdrMP1CameraBehaviorData() override;
  SLdrMP1CameraBehaviorData& operator=(SLdrMP1CameraBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CMP1CameraBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrMP1CameraBehaviorData >& self) const;

  static void Load(SLdrMP1CameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMP1CameraBehaviorData& from, SLdrMP1CameraBehaviorData& to);
  static SLdrMP1CameraBehaviorData MakeCopy(const SLdrMP1CameraBehaviorData& from);
};
CHECK_SIZEOF(SLdrMP1CameraBehaviorData, 0x8);
