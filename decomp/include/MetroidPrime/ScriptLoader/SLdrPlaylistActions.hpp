#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlaylistActions final {
  TSLdrVector< int > x0_;
  int x28_;

  SLdrPlaylistActions();
  SLdrPlaylistActions(SLdrPlaylistActions&& other) = default;
  ~SLdrPlaylistActions();
  SLdrPlaylistActions& operator=(SLdrPlaylistActions&& other) = default;

  static void Load(SLdrPlaylistActions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlaylistActions& from, SLdrPlaylistActions& to);
  static SLdrPlaylistActions MakeCopy(const SLdrPlaylistActions& from);
};
CHECK_SIZEOF(SLdrPlaylistActions, 0x30);
