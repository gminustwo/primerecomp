#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"

struct SLdrTwk_SlideShow_MP1Typedef final {
  rstl::string mPakName;
  rstl::string mFontAssetName;
  SLdrColor_MP1Typedef mFontColor;
  SLdrColor_MP1Typedef mOutlineColor;
  SLdrColor_MP1Typedef x50_;
  rstl::string x60_;
  float mScanPercentInterval;
  float x7c_;
  float x80_;
  float x84_;
  float x88_;
  float x8c_;
  float x90_;
  float x94_;
  float x98_;
  float x9c_;
  float xa0_;

  SLdrTwk_SlideShow_MP1Typedef();
  SLdrTwk_SlideShow_MP1Typedef(SLdrTwk_SlideShow_MP1Typedef&& other) = default;
  ~SLdrTwk_SlideShow_MP1Typedef();
  SLdrTwk_SlideShow_MP1Typedef& operator=(SLdrTwk_SlideShow_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_SlideShow_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_SlideShow_MP1Typedef& from, SLdrTwk_SlideShow_MP1Typedef& to);
  static SLdrTwk_SlideShow_MP1Typedef MakeCopy(const SLdrTwk_SlideShow_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_SlideShow_MP1Typedef, 0xa8);
