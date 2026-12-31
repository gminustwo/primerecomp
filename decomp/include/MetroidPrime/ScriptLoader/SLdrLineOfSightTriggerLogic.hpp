#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"

class CLineOfSightTriggerLogic;

struct SLdrLineOfSightTriggerLogic final : SLdrIGameTriggerLogic {
  rstl::rc_ptr< STypedefInterfaceProperties > mCollisionFilter;

  SLdrLineOfSightTriggerLogic();
  SLdrLineOfSightTriggerLogic(SLdrLineOfSightTriggerLogic&& other) = default;
  ~SLdrLineOfSightTriggerLogic() override;
  SLdrLineOfSightTriggerLogic& operator=(SLdrLineOfSightTriggerLogic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameTriggerLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameTriggerLogic >& self) const override;
  rstl::auto_ptr< CLineOfSightTriggerLogic > BuildTypedef(const rstl::rc_ptr< SLdrLineOfSightTriggerLogic >& self) const;

  static void Load(SLdrLineOfSightTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLineOfSightTriggerLogic& from, SLdrLineOfSightTriggerLogic& to);
  static SLdrLineOfSightTriggerLogic MakeCopy(const SLdrLineOfSightTriggerLogic& from);
};
CHECK_SIZEOF(SLdrLineOfSightTriggerLogic, 0x18);
