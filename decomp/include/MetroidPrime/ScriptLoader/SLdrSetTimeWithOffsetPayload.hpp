#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSetTimeWithOffsetPayload final : STypedefInterfaceProperties {
  ELdrSetTimeWithOffsetBase mSetTimeWithOffsetBase;
  uint xc_;
  bool x10_;

  SLdrSetTimeWithOffsetPayload();
  SLdrSetTimeWithOffsetPayload(SLdrSetTimeWithOffsetPayload&& other) = default;
  ~SLdrSetTimeWithOffsetPayload() override;
  SLdrSetTimeWithOffsetPayload& operator=(SLdrSetTimeWithOffsetPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrSetTimeWithOffsetPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSetTimeWithOffsetPayload& from, SLdrSetTimeWithOffsetPayload& to);
  static SLdrSetTimeWithOffsetPayload MakeCopy(const SLdrSetTimeWithOffsetPayload& from);
};
CHECK_SIZEOF(SLdrSetTimeWithOffsetPayload, 0x18);
