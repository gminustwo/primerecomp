#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMusicDataTracks final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
  CObjectId x40_;
  CObjectId x50_;
  CObjectId x60_;
  CObjectId x70_;
  CObjectId x80_;
  CObjectId x90_;
  CObjectId xa0_;
  CObjectId xb0_;
  CObjectId xc0_;
  CObjectId xd0_;
  CObjectId xe0_;
  CObjectId xf0_;
  CObjectId x100_;
  CObjectId x110_;
  CObjectId x120_;
  CObjectId x130_;
  ELdrMusicDataRetronomeTrack mMusicDataRetronomeTrack;

  SLdrMusicDataTracks();
  SLdrMusicDataTracks(SLdrMusicDataTracks&& other) = default;
  ~SLdrMusicDataTracks();
  SLdrMusicDataTracks& operator=(SLdrMusicDataTracks&& other) = default;

  static void Load(SLdrMusicDataTracks& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMusicDataTracks& from, SLdrMusicDataTracks& to);
  static SLdrMusicDataTracks MakeCopy(const SLdrMusicDataTracks& from);
};
CHECK_SIZEOF(SLdrMusicDataTracks, 0x144);
