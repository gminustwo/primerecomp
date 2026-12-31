#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHealPayload final : STypedefInterfaceProperties {
  uint x8_;
  uint xc_;
  bool x10_;
  bool x11_;
  bool x12_;

  SLdrHealPayload();
  SLdrHealPayload(SLdrHealPayload&& other) = default;
  ~SLdrHealPayload() override;
  SLdrHealPayload& operator=(SLdrHealPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrHealPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHealPayload& from, SLdrHealPayload& to);
  static SLdrHealPayload MakeCopy(const SLdrHealPayload& from);
};
CHECK_SIZEOF(SLdrHealPayload, 0x18);
