#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerRespawnData.hpp"

struct SLdrPlayerTeleport final : SGOComponentProperties {
  SLdrPlayerRespawnData mPlayerRespawnData;
  float x1c_;
  float x20_;
  bool x24_;
  bool x25_;

  SLdrPlayerTeleport();
  SLdrPlayerTeleport(SLdrPlayerTeleport&& other) = default;
  ~SLdrPlayerTeleport() override;
  SLdrPlayerTeleport& operator=(SLdrPlayerTeleport&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerTeleport& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerTeleport& from, SLdrPlayerTeleport& to);
  static SLdrPlayerTeleport MakeCopy(const SLdrPlayerTeleport& from);
};
CHECK_SIZEOF(SLdrPlayerTeleport, 0x28);
