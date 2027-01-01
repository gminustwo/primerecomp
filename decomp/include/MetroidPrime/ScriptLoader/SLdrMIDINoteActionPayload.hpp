#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDINoteActionPayload final : STypedefInterfaceProperties {
  uint x8_;
  uint xc_;
  uint x10_;
  uint x14_;
  uint x18_;

  SLdrMIDINoteActionPayload();
  SLdrMIDINoteActionPayload(SLdrMIDINoteActionPayload&& other) = default;
  ~SLdrMIDINoteActionPayload() override;
  SLdrMIDINoteActionPayload& operator=(SLdrMIDINoteActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDINoteActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDINoteActionPayload& from, SLdrMIDINoteActionPayload& to);
  static SLdrMIDINoteActionPayload MakeCopy(const SLdrMIDINoteActionPayload& from);
};
CHECK_SIZEOF(SLdrMIDINoteActionPayload, 0x20);
