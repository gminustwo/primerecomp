#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerRoomTeleporter final : SGOComponentProperties {
  CObjectId x8_;
  CGuid x18_;
  uint x28_;
  uint x2c_;
  bool x30_;

  SLdrPlayerRoomTeleporter();
  SLdrPlayerRoomTeleporter(SLdrPlayerRoomTeleporter&& other) = default;
  ~SLdrPlayerRoomTeleporter() override;
  SLdrPlayerRoomTeleporter& operator=(SLdrPlayerRoomTeleporter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerRoomTeleporter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerRoomTeleporter& from, SLdrPlayerRoomTeleporter& to);
  static SLdrPlayerRoomTeleporter MakeCopy(const SLdrPlayerRoomTeleporter& from);
};
CHECK_SIZEOF(SLdrPlayerRoomTeleporter, 0x38);
