#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAiTargetType.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriteria.hpp"

struct SLdrCreatureTargeting final : SGOComponentProperties {
  SLdrAiTargetType mAiTargetType;
  SLdrFactionFlags mFactionFlags;
  TSLdrVector< rstl::rc_ptr< SLdrITargetSelector > > xd8_;
  TSLdrVector< rstl::rc_ptr< SLdrITargetPriorityCriterion > > x100_;
  TSLdrVector< SLdrTargetPriorityCriteria > x128_;
  float x150_;
  float x154_;
  float x158_;
  bool x15c_;
  bool x15d_;
  bool x15e_;
  bool x15f_;
  bool x160_;

  SLdrCreatureTargeting();
  SLdrCreatureTargeting(SLdrCreatureTargeting&& other) = default;
  ~SLdrCreatureTargeting() override;
  SLdrCreatureTargeting& operator=(SLdrCreatureTargeting&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureTargeting& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureTargeting& from, SLdrCreatureTargeting& to);
  static SLdrCreatureTargeting MakeCopy(const SLdrCreatureTargeting& from);
};
CHECK_SIZEOF(SLdrCreatureTargeting, 0x168);
