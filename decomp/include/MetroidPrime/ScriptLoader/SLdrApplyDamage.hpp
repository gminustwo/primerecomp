#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageInfo.hpp"

struct SLdrApplyDamage final : SGOComponentProperties {
  SLdrDamageInfo x8_;
  SLdrDamageInfo xe8_;
  bool x1c8_;
  bool x1c9_;
  bool x1ca_;
  bool x1cb_;
  bool x1cc_;

  SLdrApplyDamage();
  SLdrApplyDamage(SLdrApplyDamage&& other) = default;
  ~SLdrApplyDamage() override;
  SLdrApplyDamage& operator=(SLdrApplyDamage&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrApplyDamage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrApplyDamage& from, SLdrApplyDamage& to);
  static SLdrApplyDamage MakeCopy(const SLdrApplyDamage& from);
};
CHECK_SIZEOF(SLdrApplyDamage, 0x1d0);
