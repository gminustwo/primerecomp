#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxInteger.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrCreatureActionSequenceAnimation final {
  SLdrMinMaxInteger mMinMaxInteger;
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  ELdrActionSequenceAnim mActionSequenceAnim;
  float mPlaybackRate;
  float mDuration;
  int mLoopCount;
  float mTargetDistance;
  float mMinMovementScale;
  float mMaxMovementScale;
  bool mUseRandomLoopCount;
  bool mAssistDistance;
  bool mPredictTarget;
  bool mStayOnNavMesh;

  SLdrCreatureActionSequenceAnimation();
  SLdrCreatureActionSequenceAnimation(SLdrCreatureActionSequenceAnimation&& other) = default;
  ~SLdrCreatureActionSequenceAnimation();
  SLdrCreatureActionSequenceAnimation& operator=(SLdrCreatureActionSequenceAnimation&& other) = default;

  static void Load(SLdrCreatureActionSequenceAnimation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionSequenceAnimation& from, SLdrCreatureActionSequenceAnimation& to);
  static SLdrCreatureActionSequenceAnimation MakeCopy(const SLdrCreatureActionSequenceAnimation& from);
};
CHECK_SIZEOF(SLdrCreatureActionSequenceAnimation, 0x34);
