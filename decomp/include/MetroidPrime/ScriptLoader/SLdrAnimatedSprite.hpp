#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimatedSprite final : SGOComponentProperties {
  TSLdrVector< CObjectId > x8_;
  int x30_;
  float x34_;
  ELdrAnimatedSpriteSourceType mAnimatedSpriteSourceType;
  bool x3c_;
  bool x3d_;
  bool x3e_;

  SLdrAnimatedSprite();
  SLdrAnimatedSprite(SLdrAnimatedSprite&& other) = default;
  ~SLdrAnimatedSprite() override;
  SLdrAnimatedSprite& operator=(SLdrAnimatedSprite&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimatedSprite& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimatedSprite& from, SLdrAnimatedSprite& to);
  static SLdrAnimatedSprite MakeCopy(const SLdrAnimatedSprite& from);
};
CHECK_SIZEOF(SLdrAnimatedSprite, 0x40);
