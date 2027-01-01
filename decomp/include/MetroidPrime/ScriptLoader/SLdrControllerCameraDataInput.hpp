#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"

class CControllerCameraDataInput;

struct SLdrControllerCameraDataInput final : SLdrICameraDataInput {
  CObjectId mIncreaseSound;
  CObjectId mDecreaseSound;
  CDataEnumValue mCommand;
  float mInitialValue;
  float mSpeed;
  bool mWrap;

  SLdrControllerCameraDataInput();
  SLdrControllerCameraDataInput(SLdrControllerCameraDataInput&& other) = default;
  ~SLdrControllerCameraDataInput() override;
  SLdrControllerCameraDataInput& operator=(SLdrControllerCameraDataInput&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const override;
  rstl::auto_ptr< CControllerCameraDataInput > BuildTypedef(const rstl::rc_ptr< SLdrControllerCameraDataInput >& self) const;

  static void Load(SLdrControllerCameraDataInput& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControllerCameraDataInput& from, SLdrControllerCameraDataInput& to);
  static SLdrControllerCameraDataInput MakeCopy(const SLdrControllerCameraDataInput& from);
};
CHECK_SIZEOF(SLdrControllerCameraDataInput, 0x38);
