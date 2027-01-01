#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorVertexAnimationPlayListEntry.hpp"

struct SLdrActorVertexAnimationPlayList final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< SLdrActorVertexAnimationPlayListEntry > x18_;
  int x40_;
  int x44_;
  bool x48_;
  bool x49_;
  bool x4a_;
  bool x4b_;

  SLdrActorVertexAnimationPlayList();
  SLdrActorVertexAnimationPlayList(SLdrActorVertexAnimationPlayList&& other) = default;
  ~SLdrActorVertexAnimationPlayList() override;
  SLdrActorVertexAnimationPlayList& operator=(SLdrActorVertexAnimationPlayList&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorVertexAnimationPlayList& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorVertexAnimationPlayList& from, SLdrActorVertexAnimationPlayList& to);
  static SLdrActorVertexAnimationPlayList MakeCopy(const SLdrActorVertexAnimationPlayList& from);
};
CHECK_SIZEOF(SLdrActorVertexAnimationPlayList, 0x50);
