#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestampActionPayload.hpp"

struct SLdrScriptedMotionTimestampActionPayloadWithTag final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  rstl::rc_ptr< SLdrScriptedMotionTimestampActionPayload > x10_;

  SLdrScriptedMotionTimestampActionPayloadWithTag();
  SLdrScriptedMotionTimestampActionPayloadWithTag(SLdrScriptedMotionTimestampActionPayloadWithTag&& other) = default;
  ~SLdrScriptedMotionTimestampActionPayloadWithTag() override;
  SLdrScriptedMotionTimestampActionPayloadWithTag& operator=(SLdrScriptedMotionTimestampActionPayloadWithTag&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScriptedMotionTimestampActionPayloadWithTag& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionTimestampActionPayloadWithTag& from, SLdrScriptedMotionTimestampActionPayloadWithTag& to);
  static SLdrScriptedMotionTimestampActionPayloadWithTag MakeCopy(const SLdrScriptedMotionTimestampActionPayloadWithTag& from);
};
CHECK_SIZEOF(SLdrScriptedMotionTimestampActionPayloadWithTag, 0x20);
