#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"

class CDelayDecreaseCameraDataInput;

struct SLdrDelayDecreaseCameraDataInput final : SLdrICameraDataInput {
  rstl::rc_ptr< STypedefInterfaceProperties > mInput;
  SLdrConvergence mConvergence;
  float mDelay;
  bool mResetDelayOnIncrease;

  SLdrDelayDecreaseCameraDataInput();
  SLdrDelayDecreaseCameraDataInput(SLdrDelayDecreaseCameraDataInput&& other) = default;
  ~SLdrDelayDecreaseCameraDataInput() override;
  SLdrDelayDecreaseCameraDataInput& operator=(SLdrDelayDecreaseCameraDataInput&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraDataInput > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraDataInput >& self) const override;
  rstl::auto_ptr< CDelayDecreaseCameraDataInput > BuildTypedef(const rstl::rc_ptr< SLdrDelayDecreaseCameraDataInput >& self) const;

  static void Load(SLdrDelayDecreaseCameraDataInput& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDelayDecreaseCameraDataInput& from, SLdrDelayDecreaseCameraDataInput& to);
  static SLdrDelayDecreaseCameraDataInput MakeCopy(const SLdrDelayDecreaseCameraDataInput& from);
};
CHECK_SIZEOF(SLdrDelayDecreaseCameraDataInput, 0x50);
