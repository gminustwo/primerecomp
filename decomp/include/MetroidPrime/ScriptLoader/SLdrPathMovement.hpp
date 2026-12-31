#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"

struct SLdrPathMovement final : SGOComponentProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  CMayaSpline x10_;
  CMayaSpline x48_;
  CMayaSpline x80_;
  CMayaSpline xb8_;
  CMayaSpline xf0_;
  CMayaSpline x128_;
  CVector3f x160_;
  CVector3f x16c_;
  SLdrCollisionFilters x178_;
  SLdrCollisionFilters x18e_;
  float x1a4_;
  float x1a8_;
  float x1ac_;
  float x1b0_;
  uint x1b4_;
  float x1b8_;
  float x1bc_;
  float x1c0_;
  float x1c4_;
  float x1c8_;
  float x1cc_;
  uint x1d0_;
  bool x1d4_;
  bool x1d5_;
  bool x1d6_;
  bool x1d7_;
  bool x1d8_;
  bool x1d9_;

  SLdrPathMovement();
  SLdrPathMovement(SLdrPathMovement&& other) = default;
  ~SLdrPathMovement() override;
  SLdrPathMovement& operator=(SLdrPathMovement&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPathMovement& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathMovement& from, SLdrPathMovement& to);
  static SLdrPathMovement MakeCopy(const SLdrPathMovement& from);
};
CHECK_SIZEOF(SLdrPathMovement, 0x1e0);
