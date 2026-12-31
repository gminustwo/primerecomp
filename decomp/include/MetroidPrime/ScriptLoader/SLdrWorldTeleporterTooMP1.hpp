#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrWorldTeleporterTooMP1 final : SGOComponentProperties {
  CObjectId mWorldId;
  CObjectId mAreaId;
  SLdrAnimSet_MP1Typedef mAnimSet;
  SLdrVector_MP1Typedef mPlayerScale;
  CObjectId mPlatformModel;
  SLdrVector_MP1Typedef mPlatformScale;
  CObjectId mBackgroundModel;
  SLdrVector_MP1Typedef mBackgroundScale;
  CObjectId mSoundId;
  CObjectId mFontId;
  CObjectId mStringId;
  rstl::string xe0_;
  int mVolume;
  int mPanning;
  float mCharFadeIn;
  float mCharsPerSecond;
  float mShowDelay;
  float x10c_;
  float x110_;
  float x114_;
  bool mUpElevator;
  bool x119_;
  bool mFadeWhite;
  bool x11b_;

  SLdrWorldTeleporterTooMP1();
  SLdrWorldTeleporterTooMP1(SLdrWorldTeleporterTooMP1&& other) = default;
  ~SLdrWorldTeleporterTooMP1() override;
  SLdrWorldTeleporterTooMP1& operator=(SLdrWorldTeleporterTooMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWorldTeleporterTooMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWorldTeleporterTooMP1& from, SLdrWorldTeleporterTooMP1& to);
  static SLdrWorldTeleporterTooMP1 MakeCopy(const SLdrWorldTeleporterTooMP1& from);
};
CHECK_SIZEOF(SLdrWorldTeleporterTooMP1, 0x120);
