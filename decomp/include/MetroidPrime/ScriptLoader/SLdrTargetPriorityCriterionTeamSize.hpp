#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTeamSizeTargetPriorityModifiers.hpp"

class CTargetPriorityCriterionTeamSize;

struct SLdrTargetPriorityCriterionTeamSize final : SLdrITargetPriorityCriterion {
  SLdrTeamSizeTargetPriorityModifiers mPlayerModifiers;
  SLdrTeamSizeTargetPriorityModifiers mAiModifiers;

  SLdrTargetPriorityCriterionTeamSize();
  SLdrTargetPriorityCriterionTeamSize(SLdrTargetPriorityCriterionTeamSize&& other) = default;
  ~SLdrTargetPriorityCriterionTeamSize() override;
  SLdrTargetPriorityCriterionTeamSize& operator=(SLdrTargetPriorityCriterionTeamSize&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionTeamSize > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionTeamSize >& self) const;

  static void Load(SLdrTargetPriorityCriterionTeamSize& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionTeamSize& from, SLdrTargetPriorityCriterionTeamSize& to);
  static SLdrTargetPriorityCriterionTeamSize MakeCopy(const SLdrTargetPriorityCriterionTeamSize& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionTeamSize, 0x38);
