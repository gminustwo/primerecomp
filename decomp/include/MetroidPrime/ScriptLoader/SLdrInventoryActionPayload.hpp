#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInventoryActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  uint xc_;

  SLdrInventoryActionPayload();
  SLdrInventoryActionPayload(SLdrInventoryActionPayload&& other) = default;
  ~SLdrInventoryActionPayload() override;
  SLdrInventoryActionPayload& operator=(SLdrInventoryActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrInventoryActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInventoryActionPayload& from, SLdrInventoryActionPayload& to);
  static SLdrInventoryActionPayload MakeCopy(const SLdrInventoryActionPayload& from);
};
CHECK_SIZEOF(SLdrInventoryActionPayload, 0x10);
