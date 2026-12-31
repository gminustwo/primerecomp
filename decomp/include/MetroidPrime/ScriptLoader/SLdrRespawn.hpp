#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMData.hpp"

struct SLdrRespawn final : SGOComponentProperties {
  rstl::rc_ptr< SLdrFSMData > x8_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  float x30_;
  float x34_;
  float x38_;
  float x3c_;
  float x40_;
  float x44_;
  bool x48_;
  bool x49_;
  bool x4a_;
  bool x4b_;
  bool x4c_;
  bool x4d_;
  bool x4e_;
  bool x4f_;
  bool x50_;
  bool x51_;
  bool x52_;
  bool x53_;
  bool x54_;
  bool x55_;
  bool x56_;
  bool x57_;
  bool x58_;
  bool x59_;

  SLdrRespawn();
  SLdrRespawn(SLdrRespawn&& other) = default;
  ~SLdrRespawn() override;
  SLdrRespawn& operator=(SLdrRespawn&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRespawn& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRespawn& from, SLdrRespawn& to);
  static SLdrRespawn MakeCopy(const SLdrRespawn& from);
};
CHECK_SIZEOF(SLdrRespawn, 0x60);
