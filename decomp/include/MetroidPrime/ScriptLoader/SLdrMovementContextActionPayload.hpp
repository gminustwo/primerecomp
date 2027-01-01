#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMovementContextActionPayload final : STypedefInterfaceProperties {
  ELdrMovementContext mMovementContext;

  SLdrMovementContextActionPayload();
  SLdrMovementContextActionPayload(SLdrMovementContextActionPayload&& other) = default;
  ~SLdrMovementContextActionPayload() override;
  SLdrMovementContextActionPayload& operator=(SLdrMovementContextActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMovementContextActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMovementContextActionPayload& from, SLdrMovementContextActionPayload& to);
  static SLdrMovementContextActionPayload MakeCopy(const SLdrMovementContextActionPayload& from);
};
CHECK_SIZEOF(SLdrMovementContextActionPayload, 0x10);
