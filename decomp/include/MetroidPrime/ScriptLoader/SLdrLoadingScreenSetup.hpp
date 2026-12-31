#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoadingScreenAreaImage.hpp"

struct SLdrLoadingScreenSetup final {
  TSLdrVector< CObjectId > mTickerImages;
  TSLdrVector< SLdrLoadingScreenAreaImage > mAreaImages;
  TSLdrVector< CObjectId > mStaticImages;
  float mTickerPositionX;
  float mTickerPositionY;
  float mTickerPeriod;
  float mTickerFrameRate;
  float mFadeTime;
  float mImageDelay;
  float mImageFadeInTime;
  float mImageHoldTime;
  float mImageFadeOutTime;
  float mImagePause;
  float mImageMaxAlpha;
  float mStaticFadeTime;
  float mStaticFrameRate;
  int mScreenWidth;
  int mScreenHeight;

  SLdrLoadingScreenSetup();
  SLdrLoadingScreenSetup(SLdrLoadingScreenSetup&& other) = default;
  ~SLdrLoadingScreenSetup();
  SLdrLoadingScreenSetup& operator=(SLdrLoadingScreenSetup&& other) = default;

  static void Load(SLdrLoadingScreenSetup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLoadingScreenSetup& from, SLdrLoadingScreenSetup& to);
  static SLdrLoadingScreenSetup MakeCopy(const SLdrLoadingScreenSetup& from);
};
CHECK_SIZEOF(SLdrLoadingScreenSetup, 0xb8);
