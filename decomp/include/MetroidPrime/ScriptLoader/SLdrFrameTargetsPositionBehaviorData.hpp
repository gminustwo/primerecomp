#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameTargetsData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFrameTargetsPositionBehaviorData;

struct SLdrFrameTargetsPositionBehaviorData final : SLdrICameraBehaviorData {
  SLdrFrameTargetsData mFrameTargetsData;
  bool mHorizontal;
  bool mVertical;

  SLdrFrameTargetsPositionBehaviorData();
  SLdrFrameTargetsPositionBehaviorData(SLdrFrameTargetsPositionBehaviorData&& other) = default;
  ~SLdrFrameTargetsPositionBehaviorData() override;
  SLdrFrameTargetsPositionBehaviorData& operator=(SLdrFrameTargetsPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFrameTargetsPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFrameTargetsPositionBehaviorData >& self) const;

  static void Load(SLdrFrameTargetsPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFrameTargetsPositionBehaviorData& from, SLdrFrameTargetsPositionBehaviorData& to);
  static SLdrFrameTargetsPositionBehaviorData MakeCopy(const SLdrFrameTargetsPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrFrameTargetsPositionBehaviorData, 0x18);
