#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionActionPayload.hpp"

struct SLdrScriptedMotionDirectionActionPayloadWithTag final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  rstl::rc_ptr< SLdrScriptedMotionDirectionActionPayload > x10_;

  SLdrScriptedMotionDirectionActionPayloadWithTag();
  SLdrScriptedMotionDirectionActionPayloadWithTag(SLdrScriptedMotionDirectionActionPayloadWithTag&& other) = default;
  ~SLdrScriptedMotionDirectionActionPayloadWithTag() override;
  SLdrScriptedMotionDirectionActionPayloadWithTag& operator=(SLdrScriptedMotionDirectionActionPayloadWithTag&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScriptedMotionDirectionActionPayloadWithTag& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionDirectionActionPayloadWithTag& from, SLdrScriptedMotionDirectionActionPayloadWithTag& to);
  static SLdrScriptedMotionDirectionActionPayloadWithTag MakeCopy(const SLdrScriptedMotionDirectionActionPayloadWithTag& from);
};
CHECK_SIZEOF(SLdrScriptedMotionDirectionActionPayloadWithTag, 0x20);
