#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriteriaEvadeCreature;

struct SLdrTargetPriorityCriteriaEvadeCreature final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;

  SLdrTargetPriorityCriteriaEvadeCreature();
  SLdrTargetPriorityCriteriaEvadeCreature(SLdrTargetPriorityCriteriaEvadeCreature&& other) = default;
  ~SLdrTargetPriorityCriteriaEvadeCreature() override;
  SLdrTargetPriorityCriteriaEvadeCreature& operator=(SLdrTargetPriorityCriteriaEvadeCreature&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriteriaEvadeCreature > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriteriaEvadeCreature >& self) const;

  static void Load(SLdrTargetPriorityCriteriaEvadeCreature& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriteriaEvadeCreature& from, SLdrTargetPriorityCriteriaEvadeCreature& to);
  static SLdrTargetPriorityCriteriaEvadeCreature MakeCopy(const SLdrTargetPriorityCriteriaEvadeCreature& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriteriaEvadeCreature, 0x10);
