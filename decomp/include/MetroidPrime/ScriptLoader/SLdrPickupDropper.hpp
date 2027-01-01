#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupDropper final : SGOComponentProperties {
  CVector3f x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x18_;
  CDataEnumValue x28_;
  ELdrPickupDropEvent mPickupDropEvent;
  bool x30_;
  bool x31_;
  bool x32_;
  bool x33_;

  SLdrPickupDropper();
  SLdrPickupDropper(SLdrPickupDropper&& other) = default;
  ~SLdrPickupDropper() override;
  SLdrPickupDropper& operator=(SLdrPickupDropper&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPickupDropper& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupDropper& from, SLdrPickupDropper& to);
  static SLdrPickupDropper MakeCopy(const SLdrPickupDropper& from);
};
CHECK_SIZEOF(SLdrPickupDropper, 0x38);
