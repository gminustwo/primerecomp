#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"

class CTargetBoundingBoxSizeCameraDataInput;

struct SLdrTargetBoundingBoxSizeCameraDataInput final : SLdrICameraDataInput {
  bool mUseWidth;
  bool mUseHeight;
  bool mScaleByAspectRatio;

  SLdrTargetBoundingBoxSizeCameraDataInput();
  SLdrTargetBoundingBoxSizeCameraDataInput(SLdrTargetBoundingBoxSizeCameraDataInput&& other) = default;
  ~SLdrTargetBoundingBoxSizeCameraDataInput() override;
  SLdrTargetBoundingBoxSizeCameraDataInput& operator=(SLdrTargetBoundingBoxSizeCameraDataInput&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const override;
  rstl::auto_ptr< CTargetBoundingBoxSizeCameraDataInput > BuildTypedef(const rstl::rc_ptr< SLdrTargetBoundingBoxSizeCameraDataInput >& self) const;

  static void Load(SLdrTargetBoundingBoxSizeCameraDataInput& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetBoundingBoxSizeCameraDataInput& from, SLdrTargetBoundingBoxSizeCameraDataInput& to);
  static SLdrTargetBoundingBoxSizeCameraDataInput MakeCopy(const SLdrTargetBoundingBoxSizeCameraDataInput& from);
};
CHECK_SIZEOF(SLdrTargetBoundingBoxSizeCameraDataInput, 0x10);
