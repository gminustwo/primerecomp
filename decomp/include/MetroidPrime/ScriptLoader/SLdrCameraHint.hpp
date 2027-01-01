#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraControlReference.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraInterpolation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCinematicCameraSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

struct SLdrCameraHint final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  SLdrCameraFlags mCameraFlags;
  SLdrCinematicCameraSettings mCinematicCameraSettings;
  TSLdrVector< rstl::rc_ptr< SLdrICameraBehaviorData > > x88_;
  SLdrCameraInterpolation xb0_;
  SLdrCameraInterpolation x240_;
  CObjectId x3d0_;
  SLdrCameraControlReference mCameraControlReference;
  ELdrPlayerIndex mPlayerIndex;
  float x3ec_;
  float x3f0_;
  float x3f4_;
  ELdrLinkedAudioListenerType mLinkedAudioListenerType;
  bool x3fc_;
  bool x3fd_;
  bool x3fe_;
  bool x3ff_;
  bool x400_;

  SLdrCameraHint();
  SLdrCameraHint(SLdrCameraHint&& other) = default;
  ~SLdrCameraHint() override;
  SLdrCameraHint& operator=(SLdrCameraHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraHint& from, SLdrCameraHint& to);
  static SLdrCameraHint MakeCopy(const SLdrCameraHint& from);
};
CHECK_SIZEOF(SLdrCameraHint, 0x408);
