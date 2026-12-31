#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrObjectSelector final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  bool x18_;

  SLdrObjectSelector();
  SLdrObjectSelector(SLdrObjectSelector&& other) = default;
  ~SLdrObjectSelector() override;
  SLdrObjectSelector& operator=(SLdrObjectSelector&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrObjectSelector& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrObjectSelector& from, SLdrObjectSelector& to);
  static SLdrObjectSelector MakeCopy(const SLdrObjectSelector& from);
};
CHECK_SIZEOF(SLdrObjectSelector, 0x20);
