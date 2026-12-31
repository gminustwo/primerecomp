#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageInfo.hpp"

struct SLdrDamageInfoPayload final : STypedefInterfaceProperties {
  SLdrDamageInfo mDamageInfo;

  SLdrDamageInfoPayload();
  SLdrDamageInfoPayload(SLdrDamageInfoPayload&& other) = default;
  ~SLdrDamageInfoPayload() override;
  SLdrDamageInfoPayload& operator=(SLdrDamageInfoPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDamageInfoPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageInfoPayload& from, SLdrDamageInfoPayload& to);
  static SLdrDamageInfoPayload MakeCopy(const SLdrDamageInfoPayload& from);
};
CHECK_SIZEOF(SLdrDamageInfoPayload, 0xe8);
