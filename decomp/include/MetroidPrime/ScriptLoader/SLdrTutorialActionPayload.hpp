#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTutorialActionPayload final : STypedefInterfaceProperties {
  ELdrTutorialTypes mTutorialTypes;

  SLdrTutorialActionPayload();
  SLdrTutorialActionPayload(SLdrTutorialActionPayload&& other) = default;
  ~SLdrTutorialActionPayload() override;
  SLdrTutorialActionPayload& operator=(SLdrTutorialActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrTutorialActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTutorialActionPayload& from, SLdrTutorialActionPayload& to);
  static SLdrTutorialActionPayload MakeCopy(const SLdrTutorialActionPayload& from);
};
CHECK_SIZEOF(SLdrTutorialActionPayload, 0x10);
