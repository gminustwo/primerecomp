#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCinematicActor final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  bool x18_;
  bool x19_;
  bool x1a_;

  SLdrCinematicActor();
  SLdrCinematicActor(SLdrCinematicActor&& other) = default;
  ~SLdrCinematicActor() override;
  SLdrCinematicActor& operator=(SLdrCinematicActor&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCinematicActor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCinematicActor& from, SLdrCinematicActor& to);
  static SLdrCinematicActor MakeCopy(const SLdrCinematicActor& from);
};
CHECK_SIZEOF(SLdrCinematicActor, 0x20);
