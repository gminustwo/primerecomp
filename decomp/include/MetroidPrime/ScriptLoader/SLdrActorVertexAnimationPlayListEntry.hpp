#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorVertexAnimationPlayListEntry final {
  rstl::string x0_;
  ELdrVertexAnimationPlayDirection mVertexAnimationPlayDirection;
  ELdrVertexAnimationPlayWrapMode mVertexAnimationPlayWrapMode;
  float x20_;
  uint x24_;
  uint x28_;
  bool x2c_;
  bool x2d_;

  SLdrActorVertexAnimationPlayListEntry();
  SLdrActorVertexAnimationPlayListEntry(SLdrActorVertexAnimationPlayListEntry&& other) = default;
  ~SLdrActorVertexAnimationPlayListEntry();
  SLdrActorVertexAnimationPlayListEntry& operator=(SLdrActorVertexAnimationPlayListEntry&& other) = default;

  static void Load(SLdrActorVertexAnimationPlayListEntry& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorVertexAnimationPlayListEntry& from, SLdrActorVertexAnimationPlayListEntry& to);
  static SLdrActorVertexAnimationPlayListEntry MakeCopy(const SLdrActorVertexAnimationPlayListEntry& from);
};
CHECK_SIZEOF(SLdrActorVertexAnimationPlayListEntry, 0x30);
