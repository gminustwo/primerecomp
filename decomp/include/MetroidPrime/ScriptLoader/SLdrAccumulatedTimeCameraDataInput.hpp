#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"

class CAccumulatedTimeCameraDataInput;

struct SLdrAccumulatedTimeCameraDataInput final : SLdrICameraDataInput {
  float mMaxTime;
  bool mLoop;

  SLdrAccumulatedTimeCameraDataInput();
  SLdrAccumulatedTimeCameraDataInput(SLdrAccumulatedTimeCameraDataInput&& other) = default;
  ~SLdrAccumulatedTimeCameraDataInput() override;
  SLdrAccumulatedTimeCameraDataInput& operator=(SLdrAccumulatedTimeCameraDataInput&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const override;
  rstl::auto_ptr< CAccumulatedTimeCameraDataInput > BuildTypedef(const rstl::rc_ptr< SLdrAccumulatedTimeCameraDataInput >& self) const;

  static void Load(SLdrAccumulatedTimeCameraDataInput& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAccumulatedTimeCameraDataInput& from, SLdrAccumulatedTimeCameraDataInput& to);
  static SLdrAccumulatedTimeCameraDataInput MakeCopy(const SLdrAccumulatedTimeCameraDataInput& from);
};
CHECK_SIZEOF(SLdrAccumulatedTimeCameraDataInput, 0x10);
