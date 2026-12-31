#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealValueRelay final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  TSLdrVector< CDataEnumValue > x18_;
  int x40_;
  bool x44_;

  SLdrRealValueRelay();
  SLdrRealValueRelay(SLdrRealValueRelay&& other) = default;
  ~SLdrRealValueRelay() override;
  SLdrRealValueRelay& operator=(SLdrRealValueRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRealValueRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealValueRelay& from, SLdrRealValueRelay& to);
  static SLdrRealValueRelay MakeCopy(const SLdrRealValueRelay& from);
};
CHECK_SIZEOF(SLdrRealValueRelay, 0x48);
