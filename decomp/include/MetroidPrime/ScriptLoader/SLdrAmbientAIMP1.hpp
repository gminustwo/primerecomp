#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrAmbientAIMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mCollisionExtent;
  SLdrVector_MP1Typedef mCollisionOffset;
  SLdrAnimSet_MP1Typedef mAnimSet;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  SLdrActorInformation_MP1Typedef mActorInformation;
  float mMass;
  float mAlertRange;
  float mImpactRange;
  int mAlertAnim;
  int mImpactAnim;
  bool x1dc_;

  SLdrAmbientAIMP1();
  SLdrAmbientAIMP1(SLdrAmbientAIMP1&& other) = default;
  ~SLdrAmbientAIMP1() override;
  SLdrAmbientAIMP1& operator=(SLdrAmbientAIMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAmbientAIMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAmbientAIMP1& from, SLdrAmbientAIMP1& to);
  static SLdrAmbientAIMP1 MakeCopy(const SLdrAmbientAIMP1& from);
};
CHECK_SIZEOF(SLdrAmbientAIMP1, 0x1e0);
