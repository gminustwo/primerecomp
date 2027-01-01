#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTransitionActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrTransitionActionPayload();
  SLdrTransitionActionPayload(SLdrTransitionActionPayload&& other) = default;
  ~SLdrTransitionActionPayload() override;
  SLdrTransitionActionPayload& operator=(SLdrTransitionActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrTransitionActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTransitionActionPayload& from, SLdrTransitionActionPayload& to);
  static SLdrTransitionActionPayload MakeCopy(const SLdrTransitionActionPayload& from);
};
CHECK_SIZEOF(SLdrTransitionActionPayload, 0x10);
