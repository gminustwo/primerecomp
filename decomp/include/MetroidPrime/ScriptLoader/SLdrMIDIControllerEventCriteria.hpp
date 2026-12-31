#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIControllerEventCriteria final : STypedefInterfaceProperties {
  ELdrMIDIControllerMessage mMIDIControllerMessage;

  SLdrMIDIControllerEventCriteria();
  SLdrMIDIControllerEventCriteria(SLdrMIDIControllerEventCriteria&& other) = default;
  ~SLdrMIDIControllerEventCriteria() override;
  SLdrMIDIControllerEventCriteria& operator=(SLdrMIDIControllerEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDIControllerEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIControllerEventCriteria& from, SLdrMIDIControllerEventCriteria& to);
  static SLdrMIDIControllerEventCriteria MakeCopy(const SLdrMIDIControllerEventCriteria& from);
};
CHECK_SIZEOF(SLdrMIDIControllerEventCriteria, 0x10);
