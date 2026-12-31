#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerDetectionStatesGroup.hpp"

class CTouchTagsTriggerLogic;

struct SLdrTouchTagsTriggerLogic final : SLdrIGameTriggerLogic {
  CDataEnumBitField mTags;
  CDataEnumBitField mExcludedTags;
  SLdrTriggerDetectionStatesGroup mTriggerDetectionStatesGroup;

  SLdrTouchTagsTriggerLogic();
  SLdrTouchTagsTriggerLogic(SLdrTouchTagsTriggerLogic&& other) = default;
  ~SLdrTouchTagsTriggerLogic() override;
  SLdrTouchTagsTriggerLogic& operator=(SLdrTouchTagsTriggerLogic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameTriggerLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameTriggerLogic >& self) const override;
  rstl::auto_ptr< CTouchTagsTriggerLogic > BuildTypedef(const rstl::rc_ptr< SLdrTouchTagsTriggerLogic >& self) const;

  static void Load(SLdrTouchTagsTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTouchTagsTriggerLogic& from, SLdrTouchTagsTriggerLogic& to);
  static SLdrTouchTagsTriggerLogic MakeCopy(const SLdrTouchTagsTriggerLogic& from);
};
CHECK_SIZEOF(SLdrTouchTagsTriggerLogic, 0x100);
