#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMixStateData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMusicDataTracks.hpp"

struct SLdrMusicData final : SGOComponentProperties {
  SLdrMusicDataTracks mMusicDataTracks;
  TSLdrVector< SLdrMixStateData > x150_;
  CObjectId x178_;

  SLdrMusicData();
  SLdrMusicData(SLdrMusicData&& other) = default;
  ~SLdrMusicData() override;
  SLdrMusicData& operator=(SLdrMusicData&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMusicData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMusicData& from, SLdrMusicData& to);
  static SLdrMusicData MakeCopy(const SLdrMusicData& from);
};
CHECK_SIZEOF(SLdrMusicData, 0x188);
