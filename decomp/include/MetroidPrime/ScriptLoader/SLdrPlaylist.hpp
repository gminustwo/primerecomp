#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlaylistActions.hpp"

struct SLdrPlaylist final : SGOComponentProperties {
  TSLdrVector< SLdrPlaylistActions > x8_;

  SLdrPlaylist();
  SLdrPlaylist(SLdrPlaylist&& other) = default;
  ~SLdrPlaylist() override;
  SLdrPlaylist& operator=(SLdrPlaylist&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlaylist& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlaylist& from, SLdrPlaylist& to);
  static SLdrPlaylist MakeCopy(const SLdrPlaylist& from);
};
CHECK_SIZEOF(SLdrPlaylist, 0x30);
