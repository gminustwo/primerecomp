#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedMotionDirectionActionPayload final : STypedefInterfaceProperties {
  ELdrScriptedMotionDirection mScriptedMotionDirection;

  SLdrScriptedMotionDirectionActionPayload();
  SLdrScriptedMotionDirectionActionPayload(SLdrScriptedMotionDirectionActionPayload&& other) = default;
  ~SLdrScriptedMotionDirectionActionPayload() override;
  SLdrScriptedMotionDirectionActionPayload& operator=(SLdrScriptedMotionDirectionActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScriptedMotionDirectionActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionDirectionActionPayload& from, SLdrScriptedMotionDirectionActionPayload& to);
  static SLdrScriptedMotionDirectionActionPayload MakeCopy(const SLdrScriptedMotionDirectionActionPayload& from);
};
CHECK_SIZEOF(SLdrScriptedMotionDirectionActionPayload, 0x10);
