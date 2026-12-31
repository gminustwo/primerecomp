#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/string.hpp"

struct SLdrTwk_SlideShow_MP1Typedef;

class CTweakSlideShowMP1 : public ITweakObjectMP1, public TOneStatic< CTweakSlideShowMP1 > {
public:
  CTweakSlideShowMP1(const SLdrTwk_SlideShow_MP1Typedef& from);

  inline const rstl::string& GetPakName() const { return mPakName; }
  inline const rstl::string& GetFont() const { return mFontAssetName; }
  inline const CColor4f& GetFontColor() const { return mFontColor; }
  inline const CColor4f& GetOutlineColor() const { return mOutlineColor; }
  inline float GetScanPercentInterval() const { return mScanPercentInterval; }
  inline float GetPanSpeed() const { return x60_; }
  inline float GetZoomSpeed() const { return x64_; }
  inline float GetSlideRepeatTime() const { return x68_; }
  inline const CColor4f& GetBorderColor() const { return x6c_; }
  inline float GetControlsFadeTime() const { return x7c_; }
  inline const float& GetCrossfadeTime() const { return x80_; }
  inline float GetSlideNumberIdleTime() const { return x84_; }
  inline const float& GetSlideNumberFadeTime() const { return x88_; }
  inline float GetFadeTime() const { return x8c_; }
  inline float GetMusicFadeTime() const { return x90_; }

  rstl::string mPakName;
  rstl::string mFontAssetName;
  CColor4f mFontColor;
  CColor4f mOutlineColor;
  float mScanPercentInterval;
  float x5c_;
  float x60_;
  float x64_;
  float x68_;
  CColor4f x6c_;
  float x7c_;
  float x80_;
  float x84_;
  float x88_;
  float x8c_;
  float x90_;
  rstl::string x98_;
};

CHECK_OFFSETOF(CTweakSlideShowMP1, mFontColor, 0x38);
CHECK_OFFSETOF(CTweakSlideShowMP1, mScanPercentInterval, 0x58);
CHECK_OFFSETOF(CTweakSlideShowMP1, x60_, 0x60);
CHECK_OFFSETOF(CTweakSlideShowMP1, x68_, 0x68);
CHECK_OFFSETOF(CTweakSlideShowMP1, x7c_, 0x7c);
CHECK_OFFSETOF(CTweakSlideShowMP1, x84_, 0x84);
CHECK_OFFSETOF(CTweakSlideShowMP1, x8c_, 0x8c);
CHECK_OFFSETOF(CTweakSlideShowMP1, x98_, 0x98);
CHECK_SIZEOF(CTweakSlideShowMP1, 0xb0);

extern CTweakSlideShowMP1* gpTweakSlideShow;
