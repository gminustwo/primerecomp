#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathMovementMagnetizationPoint final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  float x78_;
  float x7c_;
  bool x80_;
  bool x81_;
  bool x82_;
  bool x83_;
  bool x84_;

  SLdrPathMovementMagnetizationPoint();
  SLdrPathMovementMagnetizationPoint(SLdrPathMovementMagnetizationPoint&& other) = default;
  ~SLdrPathMovementMagnetizationPoint() override;
  SLdrPathMovementMagnetizationPoint& operator=(SLdrPathMovementMagnetizationPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPathMovementMagnetizationPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathMovementMagnetizationPoint& from, SLdrPathMovementMagnetizationPoint& to);
  static SLdrPathMovementMagnetizationPoint MakeCopy(const SLdrPathMovementMagnetizationPoint& from);
};
CHECK_SIZEOF(SLdrPathMovementMagnetizationPoint, 0x88);
