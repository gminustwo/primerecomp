#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBoostPad final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  float x18_;
  float x1c_;
  bool x20_;
  bool x21_;

  SLdrBoostPad();
  SLdrBoostPad(SLdrBoostPad&& other) = default;
  ~SLdrBoostPad() override;
  SLdrBoostPad& operator=(SLdrBoostPad&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBoostPad& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBoostPad& from, SLdrBoostPad& to);
  static SLdrBoostPad MakeCopy(const SLdrBoostPad& from);
};
CHECK_SIZEOF(SLdrBoostPad, 0x28);
