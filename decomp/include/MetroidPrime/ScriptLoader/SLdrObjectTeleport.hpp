#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrObjectTeleport final : SGOComponentProperties {
  CVector3f x8_;
  CVector3f x14_;
  ELdrObjectFollowInitialOffsetSpace mObjectFollowInitialOffsetSpace;
  ELdrObjectFollowOrientation mObjectFollowOrientation;
  bool x28_;
  bool x29_;
  bool x2a_;

  SLdrObjectTeleport();
  SLdrObjectTeleport(SLdrObjectTeleport&& other) = default;
  ~SLdrObjectTeleport() override;
  SLdrObjectTeleport& operator=(SLdrObjectTeleport&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrObjectTeleport& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrObjectTeleport& from, SLdrObjectTeleport& to);
  static SLdrObjectTeleport MakeCopy(const SLdrObjectTeleport& from);
};
CHECK_SIZEOF(SLdrObjectTeleport, 0x30);
