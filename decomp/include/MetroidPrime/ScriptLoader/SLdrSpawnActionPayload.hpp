#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSpawnActionPayload final : STypedefInterfaceProperties {
  ELdrSpawnType mSpawnType;

  SLdrSpawnActionPayload();
  SLdrSpawnActionPayload(SLdrSpawnActionPayload&& other) = default;
  ~SLdrSpawnActionPayload() override;
  SLdrSpawnActionPayload& operator=(SLdrSpawnActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrSpawnActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpawnActionPayload& from, SLdrSpawnActionPayload& to);
  static SLdrSpawnActionPayload MakeCopy(const SLdrSpawnActionPayload& from);
};
CHECK_SIZEOF(SLdrSpawnActionPayload, 0x10);
