#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionDistance;

struct SLdrTargetPriorityCriterionDistance final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;
  float mMaxDistance;
  bool mFromPlayer;
  bool mPreferFar;

  SLdrTargetPriorityCriterionDistance();
  SLdrTargetPriorityCriterionDistance(SLdrTargetPriorityCriterionDistance&& other) = default;
  ~SLdrTargetPriorityCriterionDistance() override;
  SLdrTargetPriorityCriterionDistance& operator=(SLdrTargetPriorityCriterionDistance&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionDistance > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionDistance >& self) const;

  static void Load(SLdrTargetPriorityCriterionDistance& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionDistance& from, SLdrTargetPriorityCriterionDistance& to);
  static SLdrTargetPriorityCriterionDistance MakeCopy(const SLdrTargetPriorityCriterionDistance& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionDistance, 0x18);
