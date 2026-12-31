#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSoundMP1 final : SGOComponentProperties {
  CObjectId mSoundId;
  float mMaxDist;
  float mDistComp;
  float mStartDelay;
  int mMinVol;
  int mVol;
  int mPrio;
  int mPan;
  int mPitch;
  ELdrBooleanOverride x38_;
  ELdrBooleanOverride x3c_;
  bool mLooped;
  bool mNonEmitter;
  bool mAutoStart;
  bool mOcclusionTest;
  bool mAcoustics;
  bool mWorldSfx;
  bool mAllowDuplicates;
  bool x47_;

  SLdrSoundMP1();
  SLdrSoundMP1(SLdrSoundMP1&& other) = default;
  ~SLdrSoundMP1() override;
  SLdrSoundMP1& operator=(SLdrSoundMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSoundMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSoundMP1& from, SLdrSoundMP1& to);
  static SLdrSoundMP1 MakeCopy(const SLdrSoundMP1& from);
};
CHECK_SIZEOF(SLdrSoundMP1, 0x48);
