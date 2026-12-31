#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionFacingTarget;

struct SLdrTargetPriorityCriterionFacingTarget final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;
  float mAngle;
  bool mPlayerFacing;
  bool mNotBehindCurrentTarget;

  SLdrTargetPriorityCriterionFacingTarget();
  SLdrTargetPriorityCriterionFacingTarget(SLdrTargetPriorityCriterionFacingTarget&& other) = default;
  ~SLdrTargetPriorityCriterionFacingTarget() override;
  SLdrTargetPriorityCriterionFacingTarget& operator=(SLdrTargetPriorityCriterionFacingTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionFacingTarget > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionFacingTarget >& self) const;

  static void Load(SLdrTargetPriorityCriterionFacingTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionFacingTarget& from, SLdrTargetPriorityCriterionFacingTarget& to);
  static SLdrTargetPriorityCriterionFacingTarget MakeCopy(const SLdrTargetPriorityCriterionFacingTarget& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionFacingTarget, 0x18);
