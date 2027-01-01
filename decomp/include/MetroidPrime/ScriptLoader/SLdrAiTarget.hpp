#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAiTargetType.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTeamSizeTargetPriorityModifiers.hpp"

struct SLdrAiTarget final : SGOComponentProperties {
  SLdrAiTargetType mAiTargetType;
  SLdrTeamSizeTargetPriorityModifiers mTeamSizeTargetPriorityModifiers;

  SLdrAiTarget();
  SLdrAiTarget(SLdrAiTarget&& other) = default;
  ~SLdrAiTarget() override;
  SLdrAiTarget& operator=(SLdrAiTarget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAiTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAiTarget& from, SLdrAiTarget& to);
  static SLdrAiTarget MakeCopy(const SLdrAiTarget& from);
};
CHECK_SIZEOF(SLdrAiTarget, 0x88);
