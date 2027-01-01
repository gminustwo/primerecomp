#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnalogMovementCurves.hpp"

struct SLdrControllerAnalogMovement final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  CMayaSpline x78_;
  CMayaSpline xb0_;
  CDataEnumValue xe8_;
  CDataEnumValue xec_;
  CDataEnumValue xf0_;
  CDataEnumValue xf4_;
  TSLdrVector< SLdrAnalogMovementCurves > xf8_;
  bool x120_;

  SLdrControllerAnalogMovement();
  SLdrControllerAnalogMovement(SLdrControllerAnalogMovement&& other) = default;
  ~SLdrControllerAnalogMovement() override;
  SLdrControllerAnalogMovement& operator=(SLdrControllerAnalogMovement&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControllerAnalogMovement& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControllerAnalogMovement& from, SLdrControllerAnalogMovement& to);
  static SLdrControllerAnalogMovement MakeCopy(const SLdrControllerAnalogMovement& from);
};
CHECK_SIZEOF(SLdrControllerAnalogMovement, 0x128);
