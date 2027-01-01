#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrAThardusRockProjectileMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId x300_;
  CObjectId x310_;
  float x320_;
  bool x324_;
  bool x325_;

  SLdrAThardusRockProjectileMP1();
  SLdrAThardusRockProjectileMP1(SLdrAThardusRockProjectileMP1&& other) = default;
  ~SLdrAThardusRockProjectileMP1() override;
  SLdrAThardusRockProjectileMP1& operator=(SLdrAThardusRockProjectileMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAThardusRockProjectileMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAThardusRockProjectileMP1& from, SLdrAThardusRockProjectileMP1& to);
  static SLdrAThardusRockProjectileMP1 MakeCopy(const SLdrAThardusRockProjectileMP1& from);
};
CHECK_SIZEOF(SLdrAThardusRockProjectileMP1, 0x328);
