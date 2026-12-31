#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRumbleEmitter final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrRumbleEmitter();
  SLdrRumbleEmitter(SLdrRumbleEmitter&& other) = default;
  ~SLdrRumbleEmitter() override;
  SLdrRumbleEmitter& operator=(SLdrRumbleEmitter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRumbleEmitter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRumbleEmitter& from, SLdrRumbleEmitter& to);
  static SLdrRumbleEmitter MakeCopy(const SLdrRumbleEmitter& from);
};
CHECK_SIZEOF(SLdrRumbleEmitter, 0x10);
