#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"

class CLogicalANDTriggerLogic;

struct SLdrLogicalANDTriggerLogic final : SLdrIGameTriggerLogic {
  TSLdrVector< rstl::rc_ptr< SLdrIGameTriggerLogic > > mLogics;

  SLdrLogicalANDTriggerLogic();
  SLdrLogicalANDTriggerLogic(SLdrLogicalANDTriggerLogic&& other) = default;
  ~SLdrLogicalANDTriggerLogic() override;
  SLdrLogicalANDTriggerLogic& operator=(SLdrLogicalANDTriggerLogic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameTriggerLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameTriggerLogic >& self) const override;
  rstl::auto_ptr< CLogicalANDTriggerLogic > BuildTypedef(const rstl::rc_ptr< SLdrLogicalANDTriggerLogic >& self) const;

  static void Load(SLdrLogicalANDTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLogicalANDTriggerLogic& from, SLdrLogicalANDTriggerLogic& to);
  static SLdrLogicalANDTriggerLogic MakeCopy(const SLdrLogicalANDTriggerLogic& from);
};
CHECK_SIZEOF(SLdrLogicalANDTriggerLogic, 0x30);
