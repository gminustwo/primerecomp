#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDockMessagePayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrDockMessagePayload();
  SLdrDockMessagePayload(SLdrDockMessagePayload&& other) = default;
  ~SLdrDockMessagePayload() override;
  SLdrDockMessagePayload& operator=(SLdrDockMessagePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDockMessagePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDockMessagePayload& from, SLdrDockMessagePayload& to);
  static SLdrDockMessagePayload MakeCopy(const SLdrDockMessagePayload& from);
};
CHECK_SIZEOF(SLdrDockMessagePayload, 0x10);
