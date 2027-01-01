#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLocomotionAnimationPayload final : STypedefInterfaceProperties {
  ELdrLocomotionAnimation mLocomotionAnimation;

  SLdrLocomotionAnimationPayload();
  SLdrLocomotionAnimationPayload(SLdrLocomotionAnimationPayload&& other) = default;
  ~SLdrLocomotionAnimationPayload() override;
  SLdrLocomotionAnimationPayload& operator=(SLdrLocomotionAnimationPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrLocomotionAnimationPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLocomotionAnimationPayload& from, SLdrLocomotionAnimationPayload& to);
  static SLdrLocomotionAnimationPayload MakeCopy(const SLdrLocomotionAnimationPayload& from);
};
CHECK_SIZEOF(SLdrLocomotionAnimationPayload, 0x10);
