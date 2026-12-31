#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSlotSelectActionPayload final : STypedefInterfaceProperties {
  ELdrSlotSelectType mSlotSelectType;

  SLdrSlotSelectActionPayload();
  SLdrSlotSelectActionPayload(SLdrSlotSelectActionPayload&& other) = default;
  ~SLdrSlotSelectActionPayload() override;
  SLdrSlotSelectActionPayload& operator=(SLdrSlotSelectActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrSlotSelectActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSlotSelectActionPayload& from, SLdrSlotSelectActionPayload& to);
  static SLdrSlotSelectActionPayload MakeCopy(const SLdrSlotSelectActionPayload& from);
};
CHECK_SIZEOF(SLdrSlotSelectActionPayload, 0x10);
