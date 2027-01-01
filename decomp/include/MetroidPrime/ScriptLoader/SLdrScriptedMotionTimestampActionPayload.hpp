#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedMotionTimestampActionPayload final : STypedefInterfaceProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;

  SLdrScriptedMotionTimestampActionPayload();
  SLdrScriptedMotionTimestampActionPayload(SLdrScriptedMotionTimestampActionPayload&& other) = default;
  ~SLdrScriptedMotionTimestampActionPayload() override;
  SLdrScriptedMotionTimestampActionPayload& operator=(SLdrScriptedMotionTimestampActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScriptedMotionTimestampActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionTimestampActionPayload& from, SLdrScriptedMotionTimestampActionPayload& to);
  static SLdrScriptedMotionTimestampActionPayload MakeCopy(const SLdrScriptedMotionTimestampActionPayload& from);
};
CHECK_SIZEOF(SLdrScriptedMotionTimestampActionPayload, 0x18);
