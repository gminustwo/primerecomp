#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CSimpleMotionBehaviorData;

struct SLdrSimpleMotionBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mMotionConvergence;
  SLdrConvergence mVerticalConvergence;
  SLdrConvergence mVerticalFactorConvergence;
  float mVerticalFactorSpeed;
  float mMinVerticalFactor;
  float mMaxVerticalFactor;
  float mFallingVerticalFactor;
  bool mSeparateVertical;

  SLdrSimpleMotionBehaviorData();
  SLdrSimpleMotionBehaviorData(SLdrSimpleMotionBehaviorData&& other) = default;
  ~SLdrSimpleMotionBehaviorData() override;
  SLdrSimpleMotionBehaviorData& operator=(SLdrSimpleMotionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CSimpleMotionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrSimpleMotionBehaviorData >& self) const;

  static void Load(SLdrSimpleMotionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSimpleMotionBehaviorData& from, SLdrSimpleMotionBehaviorData& to);
  static SLdrSimpleMotionBehaviorData MakeCopy(const SLdrSimpleMotionBehaviorData& from);
};
CHECK_SIZEOF(SLdrSimpleMotionBehaviorData, 0xb0);
