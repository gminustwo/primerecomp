#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"

struct SLdrCreaturePositioning final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreaturePositionLogic > > mPositionLogics;
  float mArrivalDistance;
  float mMinTimeAtPosition;
  float mRandomTimeAtPosition;
  float mCollisionRadius;
  float mMaxTimeWithoutValidPosition;
  bool mIgnoreHeight;

  SLdrCreaturePositioning();
  SLdrCreaturePositioning(SLdrCreaturePositioning&& other) = default;
  ~SLdrCreaturePositioning() override;
  SLdrCreaturePositioning& operator=(SLdrCreaturePositioning&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreaturePositioning& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositioning& from, SLdrCreaturePositioning& to);
  static SLdrCreaturePositioning MakeCopy(const SLdrCreaturePositioning& from);
};
CHECK_SIZEOF(SLdrCreaturePositioning, 0x48);
