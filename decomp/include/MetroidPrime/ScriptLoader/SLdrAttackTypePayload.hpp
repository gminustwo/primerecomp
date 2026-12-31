#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAttackTypePayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrAttackTypePayload();
  SLdrAttackTypePayload(SLdrAttackTypePayload&& other) = default;
  ~SLdrAttackTypePayload() override;
  SLdrAttackTypePayload& operator=(SLdrAttackTypePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrAttackTypePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAttackTypePayload& from, SLdrAttackTypePayload& to);
  static SLdrAttackTypePayload MakeCopy(const SLdrAttackTypePayload& from);
};
CHECK_SIZEOF(SLdrAttackTypePayload, 0x10);
