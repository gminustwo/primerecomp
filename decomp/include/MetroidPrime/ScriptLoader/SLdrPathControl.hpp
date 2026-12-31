#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathControl final : SGOComponentProperties {
  CColor4f x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x18_;
  CColor4f x28_;
  ELdrSplineType mSplineType;
  float x3c_;
  bool x40_;
  bool x41_;
  bool x42_;
  bool x43_;
  bool x44_;

  SLdrPathControl();
  SLdrPathControl(SLdrPathControl&& other) = default;
  ~SLdrPathControl() override;
  SLdrPathControl& operator=(SLdrPathControl&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPathControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathControl& from, SLdrPathControl& to);
  static SLdrPathControl MakeCopy(const SLdrPathControl& from);
};
CHECK_SIZEOF(SLdrPathControl, 0x48);
