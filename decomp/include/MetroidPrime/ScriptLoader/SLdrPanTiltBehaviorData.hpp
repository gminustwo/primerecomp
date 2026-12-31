#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CPanTiltBehaviorData;

struct SLdrPanTiltBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mPanConvergence;
  SLdrConvergence mTiltConvergence;
  CDataEnumValue mPanCommand;
  CDataEnumValue mTiltCommand;
  float mNegativePan;
  float mPositivePan;
  float mNegativeTilt;
  float mPositiveTilt;
  float mPanRecenterDelay;
  float mTiltRecenterDelay;
  bool mRotateLookAt;
  bool mRecenterPan;
  bool mRecenterPanWhenMoving;
  bool mRecenterTilt;
  bool mRecenterTiltWhenMoving;
  bool mUseInput;

  SLdrPanTiltBehaviorData();
  SLdrPanTiltBehaviorData(SLdrPanTiltBehaviorData&& other) = default;
  ~SLdrPanTiltBehaviorData() override;
  SLdrPanTiltBehaviorData& operator=(SLdrPanTiltBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CPanTiltBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrPanTiltBehaviorData >& self) const;

  static void Load(SLdrPanTiltBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPanTiltBehaviorData& from, SLdrPanTiltBehaviorData& to);
  static SLdrPanTiltBehaviorData MakeCopy(const SLdrPanTiltBehaviorData& from);
};
CHECK_SIZEOF(SLdrPanTiltBehaviorData, 0x90);
