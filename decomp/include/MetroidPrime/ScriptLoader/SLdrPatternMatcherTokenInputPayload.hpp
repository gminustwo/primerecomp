#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPatternMatcherTokenInputPayload final : STypedefInterfaceProperties {
  ELdrPatternMatcherTokens mPatternMatcherTokens;

  SLdrPatternMatcherTokenInputPayload();
  SLdrPatternMatcherTokenInputPayload(SLdrPatternMatcherTokenInputPayload&& other) = default;
  ~SLdrPatternMatcherTokenInputPayload() override;
  SLdrPatternMatcherTokenInputPayload& operator=(SLdrPatternMatcherTokenInputPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPatternMatcherTokenInputPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPatternMatcherTokenInputPayload& from, SLdrPatternMatcherTokenInputPayload& to);
  static SLdrPatternMatcherTokenInputPayload MakeCopy(const SLdrPatternMatcherTokenInputPayload& from);
};
CHECK_SIZEOF(SLdrPatternMatcherTokenInputPayload, 0x10);
