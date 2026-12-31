#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBounceJumpEventCriteria final : STypedefInterfaceProperties {
  ELdrBounceJumpType mBounceJumpType;

  SLdrBounceJumpEventCriteria();
  SLdrBounceJumpEventCriteria(SLdrBounceJumpEventCriteria&& other) = default;
  ~SLdrBounceJumpEventCriteria() override;
  SLdrBounceJumpEventCriteria& operator=(SLdrBounceJumpEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrBounceJumpEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBounceJumpEventCriteria& from, SLdrBounceJumpEventCriteria& to);
  static SLdrBounceJumpEventCriteria MakeCopy(const SLdrBounceJumpEventCriteria& from);
};
CHECK_SIZEOF(SLdrBounceJumpEventCriteria, 0x10);
