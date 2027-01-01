#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"

class CPlayerProjectileTriggerLogic;

struct SLdrPlayerProjectileTriggerLogic final : SLdrIGameTriggerLogic {
  SLdrPlayerProjectileTriggerLogic();
  SLdrPlayerProjectileTriggerLogic(SLdrPlayerProjectileTriggerLogic&& other) = default;
  ~SLdrPlayerProjectileTriggerLogic() override;
  SLdrPlayerProjectileTriggerLogic& operator=(SLdrPlayerProjectileTriggerLogic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameTriggerLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameTriggerLogic >& self) const override;
  rstl::auto_ptr< CPlayerProjectileTriggerLogic > BuildTypedef(const rstl::rc_ptr< SLdrPlayerProjectileTriggerLogic >& self) const;

  static void Load(SLdrPlayerProjectileTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerProjectileTriggerLogic& from, SLdrPlayerProjectileTriggerLogic& to);
  static SLdrPlayerProjectileTriggerLogic MakeCopy(const SLdrPlayerProjectileTriggerLogic& from);
};
CHECK_SIZEOF(SLdrPlayerProjectileTriggerLogic, 0x8);
