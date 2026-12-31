#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"

struct SLdrCameraFilterKeyframeMP1 final : SGOComponentProperties {
  SLdrColor_MP1Typedef mColor;
  CColor4f x18_;
  CObjectId mTexture;
  int mType;
  int mShape;
  int mFilterIdx;
  uint x44_;
  float mTimeIn;
  float mTimeOut;
  bool x50_;

  SLdrCameraFilterKeyframeMP1();
  SLdrCameraFilterKeyframeMP1(SLdrCameraFilterKeyframeMP1&& other) = default;
  ~SLdrCameraFilterKeyframeMP1() override;
  SLdrCameraFilterKeyframeMP1& operator=(SLdrCameraFilterKeyframeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraFilterKeyframeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraFilterKeyframeMP1& from, SLdrCameraFilterKeyframeMP1& to);
  static SLdrCameraFilterKeyframeMP1 MakeCopy(const SLdrCameraFilterKeyframeMP1& from);
};
CHECK_SIZEOF(SLdrCameraFilterKeyframeMP1, 0x58);
