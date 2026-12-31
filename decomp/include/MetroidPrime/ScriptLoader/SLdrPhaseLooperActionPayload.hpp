#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseLooperActionPayload final : STypedefInterfaceProperties {
  uint x8_;
  float xc_;
  float x10_;
  uint x14_;
  bool x18_;

  SLdrPhaseLooperActionPayload();
  SLdrPhaseLooperActionPayload(SLdrPhaseLooperActionPayload&& other) = default;
  ~SLdrPhaseLooperActionPayload() override;
  SLdrPhaseLooperActionPayload& operator=(SLdrPhaseLooperActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPhaseLooperActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseLooperActionPayload& from, SLdrPhaseLooperActionPayload& to);
  static SLdrPhaseLooperActionPayload MakeCopy(const SLdrPhaseLooperActionPayload& from);
};
CHECK_SIZEOF(SLdrPhaseLooperActionPayload, 0x20);
