#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundRoutingSettings.hpp"

struct SLdrSound final : SGOComponentProperties {
  CObjectId x8_;
  SLdrSoundRoutingSettings mSoundRoutingSettings;
  CVector3f x28_;
  CVector3f x34_;
  float x40_;
  float x44_;
  float x48_;
  uint x4c_;
  float x50_;
  float x54_;
  uint x58_;
  uint x5c_;
  uint x60_;
  float x64_;
  float x68_;
  float x6c_;
  float x70_;
  uint x74_;
  uint x78_;
  ELdrBooleanOverride x7c_;
  ELdrBooleanOverride x80_;
  ELdrSequenceRhythm mSequenceRhythm;
  int x88_;
  uint x8c_;
  bool x90_;
  bool x91_;
  bool x92_;
  bool x93_;
  bool x94_;
  bool x95_;
  bool x96_;
  bool x97_;
  bool x98_;
  bool x99_;
  bool x9a_;
  bool x9b_;
  bool x9c_;
  bool x9d_;
  bool x9e_;

  SLdrSound();
  SLdrSound(SLdrSound&& other) = default;
  ~SLdrSound() override;
  SLdrSound& operator=(SLdrSound&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSound& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSound& from, SLdrSound& to);
  static SLdrSound MakeCopy(const SLdrSound& from);
};
CHECK_SIZEOF(SLdrSound, 0xa0);
