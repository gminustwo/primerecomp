#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CTargetWhiskersBehaviorData;

struct SLdrTargetWhiskersBehaviorData final : SLdrICameraBehaviorData {
  float mMinLength;
  float mFramesPerTurn;
  float mAngleBetweenWhiskers;
  float mRadius;
  float mMaxLengthChange;

  SLdrTargetWhiskersBehaviorData();
  SLdrTargetWhiskersBehaviorData(SLdrTargetWhiskersBehaviorData&& other) = default;
  ~SLdrTargetWhiskersBehaviorData() override;
  SLdrTargetWhiskersBehaviorData& operator=(SLdrTargetWhiskersBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CTargetWhiskersBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrTargetWhiskersBehaviorData >& self) const;

  static void Load(SLdrTargetWhiskersBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetWhiskersBehaviorData& from, SLdrTargetWhiskersBehaviorData& to);
  static SLdrTargetWhiskersBehaviorData MakeCopy(const SLdrTargetWhiskersBehaviorData& from);
};
CHECK_SIZEOF(SLdrTargetWhiskersBehaviorData, 0x20);
