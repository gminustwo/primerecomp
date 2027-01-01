#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"

class CLogicalORTriggerLogic;

struct SLdrLogicalORTriggerLogic final : SLdrIGameTriggerLogic {
  TSLdrVector< rstl::rc_ptr< SLdrIGameTriggerLogic > > mLogics;

  SLdrLogicalORTriggerLogic();
  SLdrLogicalORTriggerLogic(SLdrLogicalORTriggerLogic&& other) = default;
  ~SLdrLogicalORTriggerLogic() override;
  SLdrLogicalORTriggerLogic& operator=(SLdrLogicalORTriggerLogic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameTriggerLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameTriggerLogic >& self) const override;
  rstl::auto_ptr< CLogicalORTriggerLogic > BuildTypedef(const rstl::rc_ptr< SLdrLogicalORTriggerLogic >& self) const;

  static void Load(SLdrLogicalORTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLogicalORTriggerLogic& from, SLdrLogicalORTriggerLogic& to);
  static SLdrLogicalORTriggerLogic MakeCopy(const SLdrLogicalORTriggerLogic& from);
};
CHECK_SIZEOF(SLdrLogicalORTriggerLogic, 0x30);
