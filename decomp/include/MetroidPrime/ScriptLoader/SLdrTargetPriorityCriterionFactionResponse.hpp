#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCommonData.hpp"

class CTargetPriorityCriterionFactionResponse;

struct SLdrTargetPriorityCriterionFactionResponse final : SLdrITargetPriorityCriterion {
  SLdrTargetPriorityCriterionCommonData mTargetPriorityCriterionCommonData;
  ELdrResponse mResponse;

  SLdrTargetPriorityCriterionFactionResponse();
  SLdrTargetPriorityCriterionFactionResponse(SLdrTargetPriorityCriterionFactionResponse&& other) = default;
  ~SLdrTargetPriorityCriterionFactionResponse() override;
  SLdrTargetPriorityCriterionFactionResponse& operator=(SLdrTargetPriorityCriterionFactionResponse&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetPriorityCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetPriorityCriterion >& self) const override;
  rstl::auto_ptr< CTargetPriorityCriterionFactionResponse > BuildTypedef(const rstl::rc_ptr< SLdrTargetPriorityCriterionFactionResponse >& self) const;

  static void Load(SLdrTargetPriorityCriterionFactionResponse& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionFactionResponse& from, SLdrTargetPriorityCriterionFactionResponse& to);
  static SLdrTargetPriorityCriterionFactionResponse MakeCopy(const SLdrTargetPriorityCriterionFactionResponse& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionFactionResponse, 0x10);
