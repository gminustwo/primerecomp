#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerMorphBallStateMP1EventCriteria final : STypedefInterfaceProperties {
  ELdrPlayerMorphBallStateMP1 mPlayerMorphBallStateMP1;

  SLdrPlayerMorphBallStateMP1EventCriteria();
  SLdrPlayerMorphBallStateMP1EventCriteria(SLdrPlayerMorphBallStateMP1EventCriteria&& other) = default;
  ~SLdrPlayerMorphBallStateMP1EventCriteria() override;
  SLdrPlayerMorphBallStateMP1EventCriteria& operator=(SLdrPlayerMorphBallStateMP1EventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPlayerMorphBallStateMP1EventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerMorphBallStateMP1EventCriteria& from, SLdrPlayerMorphBallStateMP1EventCriteria& to);
  static SLdrPlayerMorphBallStateMP1EventCriteria MakeCopy(const SLdrPlayerMorphBallStateMP1EventCriteria& from);
};
CHECK_SIZEOF(SLdrPlayerMorphBallStateMP1EventCriteria, 0x10);
