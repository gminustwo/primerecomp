#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionDamagedBy;

struct SLdrTargetPriorityCriterionDamagedBy final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;
  float mMaxTime;

  SLdrTargetPriorityCriterionDamagedBy();
  SLdrTargetPriorityCriterionDamagedBy(SLdrTargetPriorityCriterionDamagedBy&& other) = default;
  ~SLdrTargetPriorityCriterionDamagedBy() override;
  SLdrTargetPriorityCriterionDamagedBy& operator=(SLdrTargetPriorityCriterionDamagedBy&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionDamagedBy > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionDamagedBy >& self) const;

  static void Load(SLdrTargetPriorityCriterionDamagedBy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionDamagedBy& from, SLdrTargetPriorityCriterionDamagedBy& to);
  static SLdrTargetPriorityCriterionDamagedBy MakeCopy(const SLdrTargetPriorityCriterionDamagedBy& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionDamagedBy, 0x10);
