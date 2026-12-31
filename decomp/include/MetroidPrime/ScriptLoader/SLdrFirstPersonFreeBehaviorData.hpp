#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFirstPersonFreeBehaviorData;

struct SLdrFirstPersonFreeBehaviorData final : SLdrICameraBehaviorData {
  CDataEnumValue mForwardCommand;
  CDataEnumValue mSideCommand;
  CDataEnumValue mYawCommand;
  CDataEnumValue mPitchCommand;
  CDataEnumValue mUpModifierCommand;
  CDataEnumValue mFastCommand;
  float mSpeed;
  float mFastSpeed;
  float mYawSpeed;
  float mPitchSpeed;

  SLdrFirstPersonFreeBehaviorData();
  SLdrFirstPersonFreeBehaviorData(SLdrFirstPersonFreeBehaviorData&& other) = default;
  ~SLdrFirstPersonFreeBehaviorData() override;
  SLdrFirstPersonFreeBehaviorData& operator=(SLdrFirstPersonFreeBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFirstPersonFreeBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFirstPersonFreeBehaviorData >& self) const;

  static void Load(SLdrFirstPersonFreeBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFirstPersonFreeBehaviorData& from, SLdrFirstPersonFreeBehaviorData& to);
  static SLdrFirstPersonFreeBehaviorData MakeCopy(const SLdrFirstPersonFreeBehaviorData& from);
};
CHECK_SIZEOF(SLdrFirstPersonFreeBehaviorData, 0x30);
