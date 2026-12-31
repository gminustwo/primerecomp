#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrApplyDamageAlongPathActionPayload final : STypedefInterfaceProperties {
  float x8_;
  ELdrSplineAdvancementDirection mSplineAdvancementDirection;

  SLdrApplyDamageAlongPathActionPayload();
  SLdrApplyDamageAlongPathActionPayload(SLdrApplyDamageAlongPathActionPayload&& other) = default;
  ~SLdrApplyDamageAlongPathActionPayload() override;
  SLdrApplyDamageAlongPathActionPayload& operator=(SLdrApplyDamageAlongPathActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrApplyDamageAlongPathActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrApplyDamageAlongPathActionPayload& from, SLdrApplyDamageAlongPathActionPayload& to);
  static SLdrApplyDamageAlongPathActionPayload MakeCopy(const SLdrApplyDamageAlongPathActionPayload& from);
};
CHECK_SIZEOF(SLdrApplyDamageAlongPathActionPayload, 0x10);
