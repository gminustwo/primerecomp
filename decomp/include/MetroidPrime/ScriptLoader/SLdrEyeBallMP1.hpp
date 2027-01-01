#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrEyeBallMP1 final : SGOComponentProperties {
  CObjectId mProjectile;
  CObjectId mBeamContactFxId;
  CObjectId mBeamPulseFxId;
  CObjectId mBeamTextureId;
  CObjectId mBeamGlowTextureId;
  rstl::string mAnim0;
  rstl::string mAnim1;
  rstl::string mAnim2;
  rstl::string mAnim3;
  CObjectId mBeamSfx;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  CObjectId x3e8_;
  int mFlavor;
  float mAttackDelay;
  float mAttackStartTime;
  bool mAttackDisabled;

  SLdrEyeBallMP1();
  SLdrEyeBallMP1(SLdrEyeBallMP1&& other) = default;
  ~SLdrEyeBallMP1() override;
  SLdrEyeBallMP1& operator=(SLdrEyeBallMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEyeBallMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEyeBallMP1& from, SLdrEyeBallMP1& to);
  static SLdrEyeBallMP1 MakeCopy(const SLdrEyeBallMP1& from);
};
CHECK_SIZEOF(SLdrEyeBallMP1, 0x408);
