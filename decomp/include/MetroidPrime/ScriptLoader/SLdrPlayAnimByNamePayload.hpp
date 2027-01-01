#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayAnimByNamePayload final : STypedefInterfaceProperties {
  rstl::string x8_;
  bool x20_;

  SLdrPlayAnimByNamePayload();
  SLdrPlayAnimByNamePayload(SLdrPlayAnimByNamePayload&& other) = default;
  ~SLdrPlayAnimByNamePayload() override;
  SLdrPlayAnimByNamePayload& operator=(SLdrPlayAnimByNamePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPlayAnimByNamePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayAnimByNamePayload& from, SLdrPlayAnimByNamePayload& to);
  static SLdrPlayAnimByNamePayload MakeCopy(const SLdrPlayAnimByNamePayload& from);
};
CHECK_SIZEOF(SLdrPlayAnimByNamePayload, 0x28);
