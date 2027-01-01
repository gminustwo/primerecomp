#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionModifiers.hpp"

struct SLdrQueryPlayerStateActionPayload final : STypedefInterfaceProperties {
  SLdrTriggerDetectionModifiers x8_;
  SLdrTriggerDetectionModifiers xb_;

  SLdrQueryPlayerStateActionPayload();
  SLdrQueryPlayerStateActionPayload(SLdrQueryPlayerStateActionPayload&& other) = default;
  ~SLdrQueryPlayerStateActionPayload() override;
  SLdrQueryPlayerStateActionPayload& operator=(SLdrQueryPlayerStateActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrQueryPlayerStateActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrQueryPlayerStateActionPayload& from, SLdrQueryPlayerStateActionPayload& to);
  static SLdrQueryPlayerStateActionPayload MakeCopy(const SLdrQueryPlayerStateActionPayload& from);
};
CHECK_SIZEOF(SLdrQueryPlayerStateActionPayload, 0x10);
