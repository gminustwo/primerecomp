#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"

class CTargetSpeedCameraDataInput;

struct SLdrTargetSpeedCameraDataInput final : SLdrICameraDataInput {
  bool mHorizontal;
  bool mVertical;
  bool mAlongCamera;

  SLdrTargetSpeedCameraDataInput();
  SLdrTargetSpeedCameraDataInput(SLdrTargetSpeedCameraDataInput&& other) = default;
  ~SLdrTargetSpeedCameraDataInput() override;
  SLdrTargetSpeedCameraDataInput& operator=(SLdrTargetSpeedCameraDataInput&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const override;
  rstl::auto_ptr< CTargetSpeedCameraDataInput > BuildTypedef(const rstl::rc_ptr< SLdrTargetSpeedCameraDataInput >& self) const;

  static void Load(SLdrTargetSpeedCameraDataInput& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSpeedCameraDataInput& from, SLdrTargetSpeedCameraDataInput& to);
  static SLdrTargetSpeedCameraDataInput MakeCopy(const SLdrTargetSpeedCameraDataInput& from);
};
CHECK_SIZEOF(SLdrTargetSpeedCameraDataInput, 0x10);
