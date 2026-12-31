#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRoomResourceLinkData final : STypedefInterfaceProperties {
  CObjectId x8_;

  SLdrRoomResourceLinkData();
  SLdrRoomResourceLinkData(SLdrRoomResourceLinkData&& other) = default;
  ~SLdrRoomResourceLinkData() override;
  SLdrRoomResourceLinkData& operator=(SLdrRoomResourceLinkData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRoomResourceLinkData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRoomResourceLinkData& from, SLdrRoomResourceLinkData& to);
  static SLdrRoomResourceLinkData MakeCopy(const SLdrRoomResourceLinkData& from);
};
CHECK_SIZEOF(SLdrRoomResourceLinkData, 0x18);
