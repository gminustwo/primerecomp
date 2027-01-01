#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPosturePayload final : STypedefInterfaceProperties {
  ELdrPosture mPosture;

  SLdrPosturePayload();
  SLdrPosturePayload(SLdrPosturePayload&& other) = default;
  ~SLdrPosturePayload() override;
  SLdrPosturePayload& operator=(SLdrPosturePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPosturePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPosturePayload& from, SLdrPosturePayload& to);
  static SLdrPosturePayload MakeCopy(const SLdrPosturePayload& from);
};
CHECK_SIZEOF(SLdrPosturePayload, 0x10);
