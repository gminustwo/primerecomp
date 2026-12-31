#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionClosestToForward;

struct SLdrAIPostScoringCriterionClosestToForward final : SLdrIAIPostScoringCriterion {
  float mScore;
  bool mEnabled;

  SLdrAIPostScoringCriterionClosestToForward();
  SLdrAIPostScoringCriterionClosestToForward(SLdrAIPostScoringCriterionClosestToForward&& other) = default;
  ~SLdrAIPostScoringCriterionClosestToForward() override;
  SLdrAIPostScoringCriterionClosestToForward& operator=(SLdrAIPostScoringCriterionClosestToForward&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAIPostScoringCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAIPostScoringCriterion >& self) const override;
  rstl::auto_ptr< CAIPostScoringCriterionClosestToForward > BuildTypedef(const rstl::rc_ptr< SLdrAIPostScoringCriterionClosestToForward >& self) const;

  static void Load(SLdrAIPostScoringCriterionClosestToForward& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIPostScoringCriterionClosestToForward& from, SLdrAIPostScoringCriterionClosestToForward& to);
  static SLdrAIPostScoringCriterionClosestToForward MakeCopy(const SLdrAIPostScoringCriterionClosestToForward& from);
};
CHECK_SIZEOF(SLdrAIPostScoringCriterionClosestToForward, 0x10);
