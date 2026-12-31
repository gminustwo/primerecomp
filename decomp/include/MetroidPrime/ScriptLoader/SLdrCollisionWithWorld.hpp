#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCollisionWithWorld final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  float x18_;

  SLdrCollisionWithWorld();
  SLdrCollisionWithWorld(SLdrCollisionWithWorld&& other) = default;
  ~SLdrCollisionWithWorld() override;
  SLdrCollisionWithWorld& operator=(SLdrCollisionWithWorld&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCollisionWithWorld& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionWithWorld& from, SLdrCollisionWithWorld& to);
  static SLdrCollisionWithWorld MakeCopy(const SLdrCollisionWithWorld& from);
};
CHECK_SIZEOF(SLdrCollisionWithWorld, 0x20);
