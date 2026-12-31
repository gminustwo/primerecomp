#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnalogControlTranslation.hpp"

struct SLdrControllerAnalogInputDriver final : SGOComponentProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  CDataEnumValue x10_;
  CDataEnumValue x14_;
  SLdrAnalogControlTranslation mAnalogControlTranslation;
  float xe8_;

  SLdrControllerAnalogInputDriver();
  SLdrControllerAnalogInputDriver(SLdrControllerAnalogInputDriver&& other) = default;
  ~SLdrControllerAnalogInputDriver() override;
  SLdrControllerAnalogInputDriver& operator=(SLdrControllerAnalogInputDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControllerAnalogInputDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControllerAnalogInputDriver& from, SLdrControllerAnalogInputDriver& to);
  static SLdrControllerAnalogInputDriver MakeCopy(const SLdrControllerAnalogInputDriver& from);
};
CHECK_SIZEOF(SLdrControllerAnalogInputDriver, 0xf0);
