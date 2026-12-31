#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRumbleActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  float xc_;

  SLdrRumbleActionPayload();
  SLdrRumbleActionPayload(SLdrRumbleActionPayload&& other) = default;
  ~SLdrRumbleActionPayload() override;
  SLdrRumbleActionPayload& operator=(SLdrRumbleActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRumbleActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRumbleActionPayload& from, SLdrRumbleActionPayload& to);
  static SLdrRumbleActionPayload MakeCopy(const SLdrRumbleActionPayload& from);
};
CHECK_SIZEOF(SLdrRumbleActionPayload, 0x10);
