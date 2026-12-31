#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRegisterEntity final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrRegisterEntity();
  SLdrRegisterEntity(SLdrRegisterEntity&& other) = default;
  ~SLdrRegisterEntity() override;
  SLdrRegisterEntity& operator=(SLdrRegisterEntity&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRegisterEntity& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRegisterEntity& from, SLdrRegisterEntity& to);
  static SLdrRegisterEntity MakeCopy(const SLdrRegisterEntity& from);
};
CHECK_SIZEOF(SLdrRegisterEntity, 0x10);
