#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrObjectIdActionPayload final : STypedefInterfaceProperties {
  CObjectId x8_;

  SLdrObjectIdActionPayload();
  SLdrObjectIdActionPayload(SLdrObjectIdActionPayload&& other) = default;
  ~SLdrObjectIdActionPayload() override;
  SLdrObjectIdActionPayload& operator=(SLdrObjectIdActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrObjectIdActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrObjectIdActionPayload& from, SLdrObjectIdActionPayload& to);
  static SLdrObjectIdActionPayload MakeCopy(const SLdrObjectIdActionPayload& from);
};
CHECK_SIZEOF(SLdrObjectIdActionPayload, 0x18);
