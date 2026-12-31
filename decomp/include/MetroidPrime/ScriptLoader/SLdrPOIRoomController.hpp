#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPOIRoomController final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  float x18_;
  float x1c_;

  SLdrPOIRoomController();
  SLdrPOIRoomController(SLdrPOIRoomController&& other) = default;
  ~SLdrPOIRoomController() override;
  SLdrPOIRoomController& operator=(SLdrPOIRoomController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPOIRoomController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPOIRoomController& from, SLdrPOIRoomController& to);
  static SLdrPOIRoomController MakeCopy(const SLdrPOIRoomController& from);
};
CHECK_SIZEOF(SLdrPOIRoomController, 0x20);
