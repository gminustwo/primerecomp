#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerRespawnData.hpp"

struct SLdrPlayerDeathFall final : SGOComponentProperties {
  SLdrPlayerRespawnData mPlayerRespawnData;
  CDataEnumValue x1c_;
  uint x20_;
  bool x24_;
  bool x25_;

  SLdrPlayerDeathFall();
  SLdrPlayerDeathFall(SLdrPlayerDeathFall&& other) = default;
  ~SLdrPlayerDeathFall() override;
  SLdrPlayerDeathFall& operator=(SLdrPlayerDeathFall&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerDeathFall& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerDeathFall& from, SLdrPlayerDeathFall& to);
  static SLdrPlayerDeathFall MakeCopy(const SLdrPlayerDeathFall& from);
};
CHECK_SIZEOF(SLdrPlayerDeathFall, 0x28);
