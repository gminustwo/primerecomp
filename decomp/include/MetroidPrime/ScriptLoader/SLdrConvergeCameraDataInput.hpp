#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"

class CConvergeCameraDataInput;

struct SLdrConvergeCameraDataInput final : SLdrICameraDataInput {
  rstl::rc_ptr< STypedefInterfaceProperties > mInput;
  SLdrConvergence mConvergence;

  SLdrConvergeCameraDataInput();
  SLdrConvergeCameraDataInput(SLdrConvergeCameraDataInput&& other) = default;
  ~SLdrConvergeCameraDataInput() override;
  SLdrConvergeCameraDataInput& operator=(SLdrConvergeCameraDataInput&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const override;
  rstl::auto_ptr< CConvergeCameraDataInput > BuildTypedef(const rstl::rc_ptr< SLdrConvergeCameraDataInput >& self) const;

  static void Load(SLdrConvergeCameraDataInput& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrConvergeCameraDataInput& from, SLdrConvergeCameraDataInput& to);
  static SLdrConvergeCameraDataInput MakeCopy(const SLdrConvergeCameraDataInput& from);
};
CHECK_SIZEOF(SLdrConvergeCameraDataInput, 0x48);
