#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVectorActionPayload final : STypedefInterfaceProperties {
  CVector3f x8_;

  SLdrVectorActionPayload();
  SLdrVectorActionPayload(SLdrVectorActionPayload&& other) = default;
  ~SLdrVectorActionPayload() override;
  SLdrVectorActionPayload& operator=(SLdrVectorActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrVectorActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVectorActionPayload& from, SLdrVectorActionPayload& to);
  static SLdrVectorActionPayload MakeCopy(const SLdrVectorActionPayload& from);
};
CHECK_SIZEOF(SLdrVectorActionPayload, 0x18);
