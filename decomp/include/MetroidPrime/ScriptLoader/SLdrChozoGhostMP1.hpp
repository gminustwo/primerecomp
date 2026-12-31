#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFar_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrChozoGhostMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mProjectile1;
  CObjectId mProjectile2;
  CObjectId mSoundImpact;
  CObjectId mSfxFadeIn;
  CObjectId mSfxFadeOut;
  CObjectId mProjectileVisor;
  CObjectId mSoundProjectileVisor;
  SLdrContactDamage_MP1Typedef mProjectileDamage1;
  SLdrContactDamage_MP1Typedef mProjectileDamage2;
  SLdrFar_MP1Typedef mBehaveChance3;
  SLdrFar_MP1Typedef mBehaveChance2;
  SLdrFar_MP1Typedef mBehaveChance1;
  float mHearingRadius;
  float mFadeOutDelay;
  float mAttackDelay;
  float mFreezeTime;
  float x430_;
  int mBehaviorEnabled;
  float x438_;
  int x43c_;
  float mHurlRecoverTime;
  float x444_;
  float x448_;
  int mNearChance;
  int mMidChance;
  bool x454_;

  SLdrChozoGhostMP1();
  SLdrChozoGhostMP1(SLdrChozoGhostMP1&& other) = default;
  ~SLdrChozoGhostMP1() override;
  SLdrChozoGhostMP1& operator=(SLdrChozoGhostMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrChozoGhostMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChozoGhostMP1& from, SLdrChozoGhostMP1& to);
  static SLdrChozoGhostMP1 MakeCopy(const SLdrChozoGhostMP1& from);
};
CHECK_SIZEOF(SLdrChozoGhostMP1, 0x458);
