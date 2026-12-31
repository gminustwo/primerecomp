#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionFaction;

struct SLdrTargetPriorityCriterionFaction final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;
  CDataEnumValue mFaction;

  SLdrTargetPriorityCriterionFaction();
  SLdrTargetPriorityCriterionFaction(SLdrTargetPriorityCriterionFaction&& other) = default;
  ~SLdrTargetPriorityCriterionFaction() override;
  SLdrTargetPriorityCriterionFaction& operator=(SLdrTargetPriorityCriterionFaction&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionFaction > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionFaction >& self) const;

  static void Load(SLdrTargetPriorityCriterionFaction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionFaction& from, SLdrTargetPriorityCriterionFaction& to);
  static SLdrTargetPriorityCriterionFaction MakeCopy(const SLdrTargetPriorityCriterionFaction& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionFaction, 0x10);
