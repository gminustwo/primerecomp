#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrArpeggiatorModeActionPayload final : STypedefInterfaceProperties {
  ELdrArpeggiatorMode mArpeggiatorMode;

  SLdrArpeggiatorModeActionPayload();
  SLdrArpeggiatorModeActionPayload(SLdrArpeggiatorModeActionPayload&& other) = default;
  ~SLdrArpeggiatorModeActionPayload() override;
  SLdrArpeggiatorModeActionPayload& operator=(SLdrArpeggiatorModeActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrArpeggiatorModeActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrArpeggiatorModeActionPayload& from, SLdrArpeggiatorModeActionPayload& to);
  static SLdrArpeggiatorModeActionPayload MakeCopy(const SLdrArpeggiatorModeActionPayload& from);
};
CHECK_SIZEOF(SLdrArpeggiatorModeActionPayload, 0x10);
