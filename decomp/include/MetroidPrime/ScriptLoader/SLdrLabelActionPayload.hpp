#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLabelActionPayload final : STypedefInterfaceProperties {
  rstl::string x8_;
  CDataEnumValue x20_;
  ELdrLabelPositionId mLabelPositionId;
  float x28_;
  bool x2c_;
  bool x2d_;

  SLdrLabelActionPayload();
  SLdrLabelActionPayload(SLdrLabelActionPayload&& other) = default;
  ~SLdrLabelActionPayload() override;
  SLdrLabelActionPayload& operator=(SLdrLabelActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrLabelActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLabelActionPayload& from, SLdrLabelActionPayload& to);
  static SLdrLabelActionPayload MakeCopy(const SLdrLabelActionPayload& from);
};
CHECK_SIZEOF(SLdrLabelActionPayload, 0x30);
