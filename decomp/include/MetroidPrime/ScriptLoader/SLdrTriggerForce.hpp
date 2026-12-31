#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerForce final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  uint x18_;
  uint x1c_;
  uint x20_;
  float x24_;
  bool x28_;

  SLdrTriggerForce();
  SLdrTriggerForce(SLdrTriggerForce&& other) = default;
  ~SLdrTriggerForce() override;
  SLdrTriggerForce& operator=(SLdrTriggerForce&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTriggerForce& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerForce& from, SLdrTriggerForce& to);
  static SLdrTriggerForce MakeCopy(const SLdrTriggerForce& from);
};
CHECK_SIZEOF(SLdrTriggerForce, 0x30);
