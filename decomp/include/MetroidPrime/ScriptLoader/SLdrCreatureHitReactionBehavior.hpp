#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureHitReactionBehavior final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  float x18_;
  int x1c_;
  float mWallCheckDistance;
  float x24_;
  bool x28_;

  SLdrCreatureHitReactionBehavior();
  SLdrCreatureHitReactionBehavior(SLdrCreatureHitReactionBehavior&& other) = default;
  ~SLdrCreatureHitReactionBehavior() override;
  SLdrCreatureHitReactionBehavior& operator=(SLdrCreatureHitReactionBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureHitReactionBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureHitReactionBehavior& from, SLdrCreatureHitReactionBehavior& to);
  static SLdrCreatureHitReactionBehavior MakeCopy(const SLdrCreatureHitReactionBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureHitReactionBehavior, 0x30);
