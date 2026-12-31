#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDistanceComparePayload final : STypedefInterfaceProperties {
  uint x8_;

  SLdrDistanceComparePayload();
  SLdrDistanceComparePayload(SLdrDistanceComparePayload&& other) = default;
  ~SLdrDistanceComparePayload() override;
  SLdrDistanceComparePayload& operator=(SLdrDistanceComparePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDistanceComparePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDistanceComparePayload& from, SLdrDistanceComparePayload& to);
  static SLdrDistanceComparePayload MakeCopy(const SLdrDistanceComparePayload& from);
};
CHECK_SIZEOF(SLdrDistanceComparePayload, 0x10);
