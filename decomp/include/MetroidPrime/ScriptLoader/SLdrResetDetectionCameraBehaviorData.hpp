#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CResetDetectionCameraBehaviorData;

struct SLdrResetDetectionCameraBehaviorData final : SLdrICameraBehaviorData {
  float mDistance;
  bool mDetectNewTarget;
  bool mCheckOnScreen;

  SLdrResetDetectionCameraBehaviorData();
  SLdrResetDetectionCameraBehaviorData(SLdrResetDetectionCameraBehaviorData&& other) = default;
  ~SLdrResetDetectionCameraBehaviorData() override;
  SLdrResetDetectionCameraBehaviorData& operator=(SLdrResetDetectionCameraBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CResetDetectionCameraBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrResetDetectionCameraBehaviorData >& self) const;

  static void Load(SLdrResetDetectionCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrResetDetectionCameraBehaviorData& from, SLdrResetDetectionCameraBehaviorData& to);
  static SLdrResetDetectionCameraBehaviorData MakeCopy(const SLdrResetDetectionCameraBehaviorData& from);
};
CHECK_SIZEOF(SLdrResetDetectionCameraBehaviorData, 0x10);
