#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDeleteMySetAfterOneShotsActionPayload final : STypedefInterfaceProperties {
  bool x8_;

  SLdrDeleteMySetAfterOneShotsActionPayload();
  SLdrDeleteMySetAfterOneShotsActionPayload(SLdrDeleteMySetAfterOneShotsActionPayload&& other) = default;
  ~SLdrDeleteMySetAfterOneShotsActionPayload() override;
  SLdrDeleteMySetAfterOneShotsActionPayload& operator=(SLdrDeleteMySetAfterOneShotsActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDeleteMySetAfterOneShotsActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDeleteMySetAfterOneShotsActionPayload& from, SLdrDeleteMySetAfterOneShotsActionPayload& to);
  static SLdrDeleteMySetAfterOneShotsActionPayload MakeCopy(const SLdrDeleteMySetAfterOneShotsActionPayload& from);
};
CHECK_SIZEOF(SLdrDeleteMySetAfterOneShotsActionPayload, 0x10);
