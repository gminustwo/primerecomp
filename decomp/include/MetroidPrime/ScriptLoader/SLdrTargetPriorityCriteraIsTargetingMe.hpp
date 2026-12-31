#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriteraIsTargetingMe;

struct SLdrTargetPriorityCriteraIsTargetingMe final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;

  SLdrTargetPriorityCriteraIsTargetingMe();
  SLdrTargetPriorityCriteraIsTargetingMe(SLdrTargetPriorityCriteraIsTargetingMe&& other) = default;
  ~SLdrTargetPriorityCriteraIsTargetingMe() override;
  SLdrTargetPriorityCriteraIsTargetingMe& operator=(SLdrTargetPriorityCriteraIsTargetingMe&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriteraIsTargetingMe > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriteraIsTargetingMe >& self) const;

  static void Load(SLdrTargetPriorityCriteraIsTargetingMe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriteraIsTargetingMe& from, SLdrTargetPriorityCriteraIsTargetingMe& to);
  static SLdrTargetPriorityCriteraIsTargetingMe MakeCopy(const SLdrTargetPriorityCriteraIsTargetingMe& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriteraIsTargetingMe, 0x10);
