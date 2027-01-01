#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMusicTrackDataList final {
  uint x0_;
  uint x4_;
  uint x8_;
  uint xc_;
  uint x10_;
  uint x14_;
  uint x18_;
  uint x1c_;
  uint x20_;
  uint x24_;
  uint x28_;
  uint x2c_;
  uint x30_;
  uint x34_;
  uint x38_;
  uint x3c_;
  uint x40_;
  uint x44_;
  uint x48_;
  uint x4c_;

  SLdrMusicTrackDataList();
  SLdrMusicTrackDataList(SLdrMusicTrackDataList&& other) = default;
  ~SLdrMusicTrackDataList();
  SLdrMusicTrackDataList& operator=(SLdrMusicTrackDataList&& other) = default;

  static void Load(SLdrMusicTrackDataList& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMusicTrackDataList& from, SLdrMusicTrackDataList& to);
  static SLdrMusicTrackDataList MakeCopy(const SLdrMusicTrackDataList& from);
};
CHECK_SIZEOF(SLdrMusicTrackDataList, 0x50);
