#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionUnobstructedPath;

struct SLdrTargetPriorityCriterionUnobstructedPath final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;

  SLdrTargetPriorityCriterionUnobstructedPath();
  SLdrTargetPriorityCriterionUnobstructedPath(SLdrTargetPriorityCriterionUnobstructedPath&& other) = default;
  ~SLdrTargetPriorityCriterionUnobstructedPath() override;
  SLdrTargetPriorityCriterionUnobstructedPath& operator=(SLdrTargetPriorityCriterionUnobstructedPath&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionUnobstructedPath > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionUnobstructedPath >& self) const;

  static void Load(SLdrTargetPriorityCriterionUnobstructedPath& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionUnobstructedPath& from, SLdrTargetPriorityCriterionUnobstructedPath& to);
  static SLdrTargetPriorityCriterionUnobstructedPath MakeCopy(const SLdrTargetPriorityCriterionUnobstructedPath& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionUnobstructedPath, 0x10);
