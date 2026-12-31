#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags6_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrPlayerActorMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef x8_;
  SLdrVector_MP1Typedef x14_;
  CObjectId x20_;
  CObjectId x30_;
  SLdrAnimSet_MP1Typedef mAnimSet;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrFlags6_MP1Typedef mFlags;
  float mMass;
  float mZMomentum;
  int mBeam;
  float x1fc_;
  bool mLoop;
  bool mImmovable;
  bool mSolid;
  bool x203_;
  bool x204_;

  SLdrPlayerActorMP1();
  SLdrPlayerActorMP1(SLdrPlayerActorMP1&& other) = default;
  ~SLdrPlayerActorMP1() override;
  SLdrPlayerActorMP1& operator=(SLdrPlayerActorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerActorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerActorMP1& from, SLdrPlayerActorMP1& to);
  static SLdrPlayerActorMP1 MakeCopy(const SLdrPlayerActorMP1& from);
};
CHECK_SIZEOF(SLdrPlayerActorMP1, 0x208);
