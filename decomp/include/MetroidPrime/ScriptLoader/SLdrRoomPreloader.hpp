#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRoomPreloader final : SGOComponentProperties {
  CObjectId x8_;
  bool x18_;

  SLdrRoomPreloader();
  SLdrRoomPreloader(SLdrRoomPreloader&& other) = default;
  ~SLdrRoomPreloader() override;
  SLdrRoomPreloader& operator=(SLdrRoomPreloader&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRoomPreloader& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRoomPreloader& from, SLdrRoomPreloader& to);
  static SLdrRoomPreloader MakeCopy(const SLdrRoomPreloader& from);
};
CHECK_SIZEOF(SLdrRoomPreloader, 0x20);
