#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrChoreographyColorPayload final : STypedefInterfaceProperties {
  ELdrChoreographyColor mChoreographyColor;

  SLdrChoreographyColorPayload();
  SLdrChoreographyColorPayload(SLdrChoreographyColorPayload&& other) = default;
  ~SLdrChoreographyColorPayload() override;
  SLdrChoreographyColorPayload& operator=(SLdrChoreographyColorPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrChoreographyColorPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChoreographyColorPayload& from, SLdrChoreographyColorPayload& to);
  static SLdrChoreographyColorPayload MakeCopy(const SLdrChoreographyColorPayload& from);
};
CHECK_SIZEOF(SLdrChoreographyColorPayload, 0x10);
