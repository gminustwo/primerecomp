#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAITeleportProxy final : SGOComponentProperties {
  SLdrAITeleportProxy();
  SLdrAITeleportProxy(SLdrAITeleportProxy&& other) = default;
  ~SLdrAITeleportProxy() override;
  SLdrAITeleportProxy& operator=(SLdrAITeleportProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAITeleportProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAITeleportProxy& from, SLdrAITeleportProxy& to);
  static SLdrAITeleportProxy MakeCopy(const SLdrAITeleportProxy& from);
};
CHECK_SIZEOF(SLdrAITeleportProxy, 0x8);
