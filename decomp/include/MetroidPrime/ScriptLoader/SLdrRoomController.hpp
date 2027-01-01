#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRoomController final : SGOComponentProperties {
  CObjectId x8_;

  SLdrRoomController();
  SLdrRoomController(SLdrRoomController&& other) = default;
  ~SLdrRoomController() override;
  SLdrRoomController& operator=(SLdrRoomController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRoomController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRoomController& from, SLdrRoomController& to);
  static SLdrRoomController MakeCopy(const SLdrRoomController& from);
};
CHECK_SIZEOF(SLdrRoomController, 0x18);
