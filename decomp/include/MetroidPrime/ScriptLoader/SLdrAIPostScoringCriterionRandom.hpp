#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionRandom;

struct SLdrAIPostScoringCriterionRandom final : SLdrIAIPostScoringCriterion {
  float mMaxScore;
  bool mEnabled;

  SLdrAIPostScoringCriterionRandom();
  SLdrAIPostScoringCriterionRandom(SLdrAIPostScoringCriterionRandom&& other) = default;
  ~SLdrAIPostScoringCriterionRandom() override;
  SLdrAIPostScoringCriterionRandom& operator=(SLdrAIPostScoringCriterionRandom&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAIPostScoringCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAIPostScoringCriterion >& self) const override;
  rstl::auto_ptr< CAIPostScoringCriterionRandom > BuildTypedef(const rstl::rc_ptr< SLdrAIPostScoringCriterionRandom >& self) const;

  static void Load(SLdrAIPostScoringCriterionRandom& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIPostScoringCriterionRandom& from, SLdrAIPostScoringCriterionRandom& to);
  static SLdrAIPostScoringCriterionRandom MakeCopy(const SLdrAIPostScoringCriterionRandom& from);
};
CHECK_SIZEOF(SLdrAIPostScoringCriterionRandom, 0x10);
