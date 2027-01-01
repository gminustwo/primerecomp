#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPatrolSpeedActionPayload final : STypedefInterfaceProperties {
  ELdrLocomotionAnimation mLocomotionAnimation;

  SLdrPatrolSpeedActionPayload();
  SLdrPatrolSpeedActionPayload(SLdrPatrolSpeedActionPayload&& other) = default;
  ~SLdrPatrolSpeedActionPayload() override;
  SLdrPatrolSpeedActionPayload& operator=(SLdrPatrolSpeedActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPatrolSpeedActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPatrolSpeedActionPayload& from, SLdrPatrolSpeedActionPayload& to);
  static SLdrPatrolSpeedActionPayload MakeCopy(const SLdrPatrolSpeedActionPayload& from);
};
CHECK_SIZEOF(SLdrPatrolSpeedActionPayload, 0x10);
