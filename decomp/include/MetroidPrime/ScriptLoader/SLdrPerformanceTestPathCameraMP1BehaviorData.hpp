#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CPerformanceTestPathCameraMP1BehaviorData;

struct SLdrPerformanceTestPathCameraMP1BehaviorData final : SLdrICameraBehaviorData {
  SLdrPerformanceTestPathCameraMP1BehaviorData();
  SLdrPerformanceTestPathCameraMP1BehaviorData(SLdrPerformanceTestPathCameraMP1BehaviorData&& other) = default;
  ~SLdrPerformanceTestPathCameraMP1BehaviorData() override;
  SLdrPerformanceTestPathCameraMP1BehaviorData& operator=(SLdrPerformanceTestPathCameraMP1BehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CPerformanceTestPathCameraMP1BehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrPerformanceTestPathCameraMP1BehaviorData >& self) const;

  static void Load(SLdrPerformanceTestPathCameraMP1BehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPerformanceTestPathCameraMP1BehaviorData& from, SLdrPerformanceTestPathCameraMP1BehaviorData& to);
  static SLdrPerformanceTestPathCameraMP1BehaviorData MakeCopy(const SLdrPerformanceTestPathCameraMP1BehaviorData& from);
};
CHECK_SIZEOF(SLdrPerformanceTestPathCameraMP1BehaviorData, 0x8);
