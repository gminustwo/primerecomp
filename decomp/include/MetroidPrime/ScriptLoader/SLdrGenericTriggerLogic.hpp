#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionObjectTypes.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionStatesGroup.hpp"

class CGenericTriggerLogic;

struct SLdrGenericTriggerLogic final : SLdrIGameTriggerLogic {
  SLdrTriggerDetectionObjectTypes mTriggerDetectionObjectTypes;
  SLdrTriggerDetectionStatesGroup mTriggerDetectionStatesGroup;

  SLdrGenericTriggerLogic();
  SLdrGenericTriggerLogic(SLdrGenericTriggerLogic&& other) = default;
  ~SLdrGenericTriggerLogic() override;
  SLdrGenericTriggerLogic& operator=(SLdrGenericTriggerLogic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameTriggerLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameTriggerLogic >& self) const override;
  rstl::auto_ptr< CGenericTriggerLogic > BuildTypedef(const rstl::rc_ptr< SLdrGenericTriggerLogic >& self) const;

  static void Load(SLdrGenericTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGenericTriggerLogic& from, SLdrGenericTriggerLogic& to);
  static SLdrGenericTriggerLogic MakeCopy(const SLdrGenericTriggerLogic& from);
};
CHECK_SIZEOF(SLdrGenericTriggerLogic, 0x38);
