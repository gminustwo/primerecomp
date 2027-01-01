#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrLighting_MP1Typedef final {
  SLdrColor_MP1Typedef mColor;
  SLdrVector_MP1Typedef mVector;
  CColor4f x1c_;
  float mShadowScale;
  int mShadowTessellation;
  float mShadowAlpha;
  float mMaxShadowHeight;
  int x3c_;
  int x40_;
  int mMaxDynamicLights;
  int mMaxAreaLights;
  int mLayerIdx;
  float x50_;
  bool x54_;
  bool mCastShadow;
  bool mMakeLights;
  bool mAmbientChannelOverflow;
  bool x58_;
  bool x59_;
  bool x5a_;

  SLdrLighting_MP1Typedef();
  SLdrLighting_MP1Typedef(SLdrLighting_MP1Typedef&& other) = default;
  ~SLdrLighting_MP1Typedef();
  SLdrLighting_MP1Typedef& operator=(SLdrLighting_MP1Typedef&& other) = default;

  static void Load(SLdrLighting_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLighting_MP1Typedef& from, SLdrLighting_MP1Typedef& to);
  static SLdrLighting_MP1Typedef MakeCopy(const SLdrLighting_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrLighting_MP1Typedef, 0x5c);
