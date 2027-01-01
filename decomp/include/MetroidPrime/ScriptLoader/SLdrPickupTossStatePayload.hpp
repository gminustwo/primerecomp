#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupTossStatePayload final : STypedefInterfaceProperties {
  ELdrPickupTossState mPickupTossState;

  SLdrPickupTossStatePayload();
  SLdrPickupTossStatePayload(SLdrPickupTossStatePayload&& other) = default;
  ~SLdrPickupTossStatePayload() override;
  SLdrPickupTossStatePayload& operator=(SLdrPickupTossStatePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPickupTossStatePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupTossStatePayload& from, SLdrPickupTossStatePayload& to);
  static SLdrPickupTossStatePayload MakeCopy(const SLdrPickupTossStatePayload& from);
};
CHECK_SIZEOF(SLdrPickupTossStatePayload, 0x10);
