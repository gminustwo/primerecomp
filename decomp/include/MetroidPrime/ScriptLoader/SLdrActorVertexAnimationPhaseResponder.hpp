#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorVertexAnimationPhaseResponder final : SGOComponentProperties {
  uint x8_;

  SLdrActorVertexAnimationPhaseResponder();
  SLdrActorVertexAnimationPhaseResponder(SLdrActorVertexAnimationPhaseResponder&& other) = default;
  ~SLdrActorVertexAnimationPhaseResponder() override;
  SLdrActorVertexAnimationPhaseResponder& operator=(SLdrActorVertexAnimationPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorVertexAnimationPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorVertexAnimationPhaseResponder& from, SLdrActorVertexAnimationPhaseResponder& to);
  static SLdrActorVertexAnimationPhaseResponder MakeCopy(const SLdrActorVertexAnimationPhaseResponder& from);
};
CHECK_SIZEOF(SLdrActorVertexAnimationPhaseResponder, 0x10);
