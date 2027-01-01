#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrWallCrawlerSwarmMP1 final : SGOComponentProperties {
  SLdrAnimSet_MP1Typedef mAnimSet;
  rstl::string mLaunchAnim;
  rstl::string mAttractAnim;
  CObjectId mPart1;
  CObjectId mPart2;
  CObjectId mPart3;
  CObjectId mPart4;
  CObjectId mLaunchSfx;
  CObjectId mScatterSfx;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mCrabDamage;
  SLdrContactDamage_MP1Typedef mScarabExplodeDamage;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  CObjectId x290_;
  CDataEnumValue x2a0_;
  CObjectId x2a4_;
  CDataEnumValue x2b4_;
  CObjectId x2b8_;
  CDataEnumValue x2c8_;
  float x2cc_;
  int mFlavor;
  float mCrabDamageCooldown;
  float mBoidRadius;
  float mTouchRadius;
  float mPlayerTouchRadius;
  float mAnimPlaybackSpeed;
  int mNumBoids;
  int mMaxCreatedBoids;
  float mSeparationRadius;
  float mCohesionMagnitude;
  float mAlignmentWeight;
  float mSeparationMagnitude;
  float mMoveToWaypointWeight;
  float mAttractionMagnitude;
  float mAttractionRadius;
  float mBoidGenRate;
  int mMaxLaunches;
  float mScarabBoxMargin;
  float mScarabScatterXYVelocity;
  float mScarabTimeToExplode;

  SLdrWallCrawlerSwarmMP1();
  SLdrWallCrawlerSwarmMP1(SLdrWallCrawlerSwarmMP1&& other) = default;
  ~SLdrWallCrawlerSwarmMP1() override;
  SLdrWallCrawlerSwarmMP1& operator=(SLdrWallCrawlerSwarmMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWallCrawlerSwarmMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWallCrawlerSwarmMP1& from, SLdrWallCrawlerSwarmMP1& to);
  static SLdrWallCrawlerSwarmMP1 MakeCopy(const SLdrWallCrawlerSwarmMP1& from);
};
CHECK_SIZEOF(SLdrWallCrawlerSwarmMP1, 0x320);
