#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseCombinator final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  TSLdrVector< CDataEnumValue > x18_;
  int x40_;
  bool x44_;

  SLdrPhaseCombinator();
  SLdrPhaseCombinator(SLdrPhaseCombinator&& other) = default;
  ~SLdrPhaseCombinator() override;
  SLdrPhaseCombinator& operator=(SLdrPhaseCombinator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhaseCombinator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseCombinator& from, SLdrPhaseCombinator& to);
  static SLdrPhaseCombinator MakeCopy(const SLdrPhaseCombinator& from);
};
CHECK_SIZEOF(SLdrPhaseCombinator, 0x48);
