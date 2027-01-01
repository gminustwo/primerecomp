#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControllerAnalogShapeAction final : SGOComponentProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  CDataEnumValue x10_;
  CDataEnumValue x14_;
  ELdrPlayerIndex mPlayerIndex;
  uint x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  bool x30_;
  bool x31_;
  bool x32_;
  bool x33_;

  SLdrControllerAnalogShapeAction();
  SLdrControllerAnalogShapeAction(SLdrControllerAnalogShapeAction&& other) = default;
  ~SLdrControllerAnalogShapeAction() override;
  SLdrControllerAnalogShapeAction& operator=(SLdrControllerAnalogShapeAction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControllerAnalogShapeAction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControllerAnalogShapeAction& from, SLdrControllerAnalogShapeAction& to);
  static SLdrControllerAnalogShapeAction MakeCopy(const SLdrControllerAnalogShapeAction& from);
};
CHECK_SIZEOF(SLdrControllerAnalogShapeAction, 0x38);
