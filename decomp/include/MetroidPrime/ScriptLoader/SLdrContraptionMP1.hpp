#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrContraptionMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mCollisionExtent;
  SLdrVector_MP1Typedef mCollisionOffset;
  SLdrAnimSet_MP1Typedef mAnimSet;
  CObjectId x60_;
  CObjectId x70_;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mContactDamage;
  float mMass;
  float mZMomentum;

  SLdrContraptionMP1();
  SLdrContraptionMP1(SLdrContraptionMP1&& other) = default;
  ~SLdrContraptionMP1() override;
  SLdrContraptionMP1& operator=(SLdrContraptionMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrContraptionMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContraptionMP1& from, SLdrContraptionMP1& to);
  static SLdrContraptionMP1 MakeCopy(const SLdrContraptionMP1& from);
};
CHECK_SIZEOF(SLdrContraptionMP1, 0x218);
