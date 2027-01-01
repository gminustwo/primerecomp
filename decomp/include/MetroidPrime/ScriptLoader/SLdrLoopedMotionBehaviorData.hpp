#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CLoopedMotionBehaviorData;

struct SLdrLoopedMotionBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mSpeedScale;
  CMayaSpline mSideMotion;
  CMayaSpline mUpMotion;
  CMayaSpline mForwardMotion;

  SLdrLoopedMotionBehaviorData();
  SLdrLoopedMotionBehaviorData(SLdrLoopedMotionBehaviorData&& other) = default;
  ~SLdrLoopedMotionBehaviorData() override;
  SLdrLoopedMotionBehaviorData& operator=(SLdrLoopedMotionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CLoopedMotionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrLoopedMotionBehaviorData >& self) const;

  static void Load(SLdrLoopedMotionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLoopedMotionBehaviorData& from, SLdrLoopedMotionBehaviorData& to);
  static SLdrLoopedMotionBehaviorData MakeCopy(const SLdrLoopedMotionBehaviorData& from);
};
CHECK_SIZEOF(SLdrLoopedMotionBehaviorData, 0xe8);
