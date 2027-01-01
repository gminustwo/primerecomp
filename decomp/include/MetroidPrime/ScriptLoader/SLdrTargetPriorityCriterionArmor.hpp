#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionArmor;

struct SLdrTargetPriorityCriterionArmor final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;

  SLdrTargetPriorityCriterionArmor();
  SLdrTargetPriorityCriterionArmor(SLdrTargetPriorityCriterionArmor&& other) = default;
  ~SLdrTargetPriorityCriterionArmor() override;
  SLdrTargetPriorityCriterionArmor& operator=(SLdrTargetPriorityCriterionArmor&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionArmor > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionArmor >& self) const;

  static void Load(SLdrTargetPriorityCriterionArmor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionArmor& from, SLdrTargetPriorityCriterionArmor& to);
  static SLdrTargetPriorityCriterionArmor MakeCopy(const SLdrTargetPriorityCriterionArmor& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionArmor, 0x10);
