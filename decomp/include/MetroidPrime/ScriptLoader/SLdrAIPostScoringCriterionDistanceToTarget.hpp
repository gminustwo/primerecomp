#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionDistanceToTarget;

struct SLdrAIPostScoringCriterionDistanceToTarget final : SLdrIAIPostScoringCriterion {
  ELdrRelationalOperator mRelationalOperator;
  float mDistance;
  float mScore;
  bool mEnabled;

  SLdrAIPostScoringCriterionDistanceToTarget();
  SLdrAIPostScoringCriterionDistanceToTarget(SLdrAIPostScoringCriterionDistanceToTarget&& other) = default;
  ~SLdrAIPostScoringCriterionDistanceToTarget() override;
  SLdrAIPostScoringCriterionDistanceToTarget& operator=(SLdrAIPostScoringCriterionDistanceToTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAIPostScoringCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAIPostScoringCriterion >& self) const override;
  rstl::auto_ptr< CAIPostScoringCriterionDistanceToTarget > BuildTypedef(const rstl::rc_ptr< SLdrAIPostScoringCriterionDistanceToTarget >& self) const;

  static void Load(SLdrAIPostScoringCriterionDistanceToTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIPostScoringCriterionDistanceToTarget& from, SLdrAIPostScoringCriterionDistanceToTarget& to);
  static SLdrAIPostScoringCriterionDistanceToTarget MakeCopy(const SLdrAIPostScoringCriterionDistanceToTarget& from);
};
CHECK_SIZEOF(SLdrAIPostScoringCriterionDistanceToTarget, 0x18);
