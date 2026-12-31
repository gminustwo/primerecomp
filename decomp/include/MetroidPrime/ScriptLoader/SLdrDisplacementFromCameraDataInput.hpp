#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"

class CDisplacementFromCameraDataInput;

struct SLdrDisplacementFromCameraDataInput final : SLdrICameraDataInput {
  ELdrCameraDataInputPositionType mFrom;
  ELdrCameraDataInputPositionType mTo;
  ELdrCameraDataInputDisplacementType mCameraDataInputDisplacementType;

  SLdrDisplacementFromCameraDataInput();
  SLdrDisplacementFromCameraDataInput(SLdrDisplacementFromCameraDataInput&& other) = default;
  ~SLdrDisplacementFromCameraDataInput() override;
  SLdrDisplacementFromCameraDataInput& operator=(SLdrDisplacementFromCameraDataInput&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const override;
  rstl::auto_ptr< CDisplacementFromCameraDataInput > BuildTypedef(const rstl::rc_ptr< SLdrDisplacementFromCameraDataInput >& self) const;

  static void Load(SLdrDisplacementFromCameraDataInput& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDisplacementFromCameraDataInput& from, SLdrDisplacementFromCameraDataInput& to);
  static SLdrDisplacementFromCameraDataInput MakeCopy(const SLdrDisplacementFromCameraDataInput& from);
};
CHECK_SIZEOF(SLdrDisplacementFromCameraDataInput, 0x18);
