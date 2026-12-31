#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionPlayerTarget;

struct SLdrTargetPriorityCriterionPlayerTarget final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;

  SLdrTargetPriorityCriterionPlayerTarget();
  SLdrTargetPriorityCriterionPlayerTarget(SLdrTargetPriorityCriterionPlayerTarget&& other) = default;
  ~SLdrTargetPriorityCriterionPlayerTarget() override;
  SLdrTargetPriorityCriterionPlayerTarget& operator=(SLdrTargetPriorityCriterionPlayerTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionPlayerTarget > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionPlayerTarget >& self) const;

  static void Load(SLdrTargetPriorityCriterionPlayerTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionPlayerTarget& from, SLdrTargetPriorityCriterionPlayerTarget& to);
  static SLdrTargetPriorityCriterionPlayerTarget MakeCopy(const SLdrTargetPriorityCriterionPlayerTarget& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionPlayerTarget, 0x10);
