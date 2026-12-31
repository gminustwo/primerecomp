#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWindImpulseData.hpp"

struct SLdrWindImpulseDataActionPayload final : STypedefInterfaceProperties {
  SLdrWindImpulseData mWindImpulseData;

  SLdrWindImpulseDataActionPayload();
  SLdrWindImpulseDataActionPayload(SLdrWindImpulseDataActionPayload&& other) = default;
  ~SLdrWindImpulseDataActionPayload() override;
  SLdrWindImpulseDataActionPayload& operator=(SLdrWindImpulseDataActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrWindImpulseDataActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWindImpulseDataActionPayload& from, SLdrWindImpulseDataActionPayload& to);
  static SLdrWindImpulseDataActionPayload MakeCopy(const SLdrWindImpulseDataActionPayload& from);
};
CHECK_SIZEOF(SLdrWindImpulseDataActionPayload, 0x50);
