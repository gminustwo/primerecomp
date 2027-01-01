#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseRelay final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  TSLdrVector< CDataEnumValue > x18_;
  CMayaSpline mSpline;
  int x78_;
  bool x7c_;
  bool x7d_;

  SLdrPhaseRelay();
  SLdrPhaseRelay(SLdrPhaseRelay&& other) = default;
  ~SLdrPhaseRelay() override;
  SLdrPhaseRelay& operator=(SLdrPhaseRelay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhaseRelay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseRelay& from, SLdrPhaseRelay& to);
  static SLdrPhaseRelay MakeCopy(const SLdrPhaseRelay& from);
};
CHECK_SIZEOF(SLdrPhaseRelay, 0x80);
