#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUnitVectorPayload final : STypedefInterfaceProperties {
  CVector3f x8_;

  SLdrUnitVectorPayload();
  SLdrUnitVectorPayload(SLdrUnitVectorPayload&& other) = default;
  ~SLdrUnitVectorPayload() override;
  SLdrUnitVectorPayload& operator=(SLdrUnitVectorPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrUnitVectorPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUnitVectorPayload& from, SLdrUnitVectorPayload& to);
  static SLdrUnitVectorPayload MakeCopy(const SLdrUnitVectorPayload& from);
};
CHECK_SIZEOF(SLdrUnitVectorPayload, 0x18);
