#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTakeDamage final : SGOComponentProperties {
  bool x8_;
  bool x9_;
  bool xa_;

  SLdrTakeDamage();
  SLdrTakeDamage(SLdrTakeDamage&& other) = default;
  ~SLdrTakeDamage() override;
  SLdrTakeDamage& operator=(SLdrTakeDamage&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTakeDamage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTakeDamage& from, SLdrTakeDamage& to);
  static SLdrTakeDamage MakeCopy(const SLdrTakeDamage& from);
};
CHECK_SIZEOF(SLdrTakeDamage, 0x10);
