#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScorableTypeScoreBonus.hpp"

struct SLdrScoring final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x8_;
  rstl::string x30_;
  TSLdrVector< SLdrScorableTypeScoreBonus > x48_;
  SLdrCollisionFilters x70_;
  SLdrCollisionFilters x86_;
  CObjectId x9c_;
  float xac_;
  float xb0_;
  float xb4_;
  float xb8_;
  float xbc_;
  float xc0_;
  float xc4_;
  float xc8_;
  uint xcc_;
  bool xd0_;

  SLdrScoring();
  SLdrScoring(SLdrScoring&& other) = default;
  ~SLdrScoring() override;
  SLdrScoring& operator=(SLdrScoring&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScoring& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScoring& from, SLdrScoring& to);
  static SLdrScoring MakeCopy(const SLdrScoring& from);
};
CHECK_SIZEOF(SLdrScoring, 0xd8);
