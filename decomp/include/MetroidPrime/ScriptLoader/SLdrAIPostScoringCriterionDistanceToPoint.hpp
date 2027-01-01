#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionDistanceToPoint;

struct SLdrAIPostScoringCriterionDistanceToPoint final : SLdrIAIPostScoringCriterion {
  float mMaxScore;
  float mMaxDistance;

  SLdrAIPostScoringCriterionDistanceToPoint();
  SLdrAIPostScoringCriterionDistanceToPoint(SLdrAIPostScoringCriterionDistanceToPoint&& other) = default;
  ~SLdrAIPostScoringCriterionDistanceToPoint() override;
  SLdrAIPostScoringCriterionDistanceToPoint& operator=(SLdrAIPostScoringCriterionDistanceToPoint&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAIPostScoringCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAIPostScoringCriterion >& self) const override;
  rstl::auto_ptr< CAIPostScoringCriterionDistanceToPoint > BuildTypedef(const rstl::rc_ptr< SLdrAIPostScoringCriterionDistanceToPoint >& self) const;

  static void Load(SLdrAIPostScoringCriterionDistanceToPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIPostScoringCriterionDistanceToPoint& from, SLdrAIPostScoringCriterionDistanceToPoint& to);
  static SLdrAIPostScoringCriterionDistanceToPoint MakeCopy(const SLdrAIPostScoringCriterionDistanceToPoint& from);
};
CHECK_SIZEOF(SLdrAIPostScoringCriterionDistanceToPoint, 0x10);
