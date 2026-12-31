#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMusicTrackDataList.hpp"

struct SLdrMixStateData final {
  SLdrMusicTrackDataList mMusicTrackDataList;
  CMayaSpline x50_;
  CMayaSpline x88_;
  ELdrMixStateType mMixStateType;
  ELdrMusicFadeTimeUnitType mMusicFadeTimeUnitType;
  uint xc8_;

  SLdrMixStateData();
  SLdrMixStateData(SLdrMixStateData&& other) = default;
  ~SLdrMixStateData();
  SLdrMixStateData& operator=(SLdrMixStateData&& other) = default;

  static void Load(SLdrMixStateData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMixStateData& from, SLdrMixStateData& to);
  static SLdrMixStateData MakeCopy(const SLdrMixStateData& from);
};
CHECK_SIZEOF(SLdrMixStateData, 0xd0);
