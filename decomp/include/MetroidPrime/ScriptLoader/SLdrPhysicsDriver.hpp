#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhysicsDriver final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;

  SLdrPhysicsDriver();
  SLdrPhysicsDriver(SLdrPhysicsDriver&& other) = default;
  ~SLdrPhysicsDriver() override;
  SLdrPhysicsDriver& operator=(SLdrPhysicsDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhysicsDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhysicsDriver& from, SLdrPhysicsDriver& to);
  static SLdrPhysicsDriver MakeCopy(const SLdrPhysicsDriver& from);
};
CHECK_SIZEOF(SLdrPhysicsDriver, 0x18);
