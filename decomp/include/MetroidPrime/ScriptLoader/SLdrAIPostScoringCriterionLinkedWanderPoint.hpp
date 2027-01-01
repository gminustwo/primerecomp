#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionLinkedWanderPoint;

struct SLdrAIPostScoringCriterionLinkedWanderPoint final : SLdrIAIPostScoringCriterion {
  float mScore;
  bool mEnabled;

  SLdrAIPostScoringCriterionLinkedWanderPoint();
  SLdrAIPostScoringCriterionLinkedWanderPoint(SLdrAIPostScoringCriterionLinkedWanderPoint&& other) = default;
  ~SLdrAIPostScoringCriterionLinkedWanderPoint() override;
  SLdrAIPostScoringCriterionLinkedWanderPoint& operator=(SLdrAIPostScoringCriterionLinkedWanderPoint&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAIPostScoringCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAIPostScoringCriterion >& self) const override;
  rstl::auto_ptr< CAIPostScoringCriterionLinkedWanderPoint > BuildTypedef(const rstl::rc_ptr< SLdrAIPostScoringCriterionLinkedWanderPoint >& self) const;

  static void Load(SLdrAIPostScoringCriterionLinkedWanderPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIPostScoringCriterionLinkedWanderPoint& from, SLdrAIPostScoringCriterionLinkedWanderPoint& to);
  static SLdrAIPostScoringCriterionLinkedWanderPoint MakeCopy(const SLdrAIPostScoringCriterionLinkedWanderPoint& from);
};
CHECK_SIZEOF(SLdrAIPostScoringCriterionLinkedWanderPoint, 0x10);
