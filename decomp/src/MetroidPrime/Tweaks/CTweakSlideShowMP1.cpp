#include "MetroidPrime/Tweaks/CTweakSlideShowMP1.hpp"

#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_SlideShow_MP1Typedef.hpp"

CTweakSlideShowMP1::CTweakSlideShowMP1(const SLdrTwk_SlideShow_MP1Typedef& from)
: mPakName(from.mPakName)
, mFontAssetName(from.mFontAssetName)
, mFontColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mFontColor))
, mOutlineColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mOutlineColor))
, mScanPercentInterval(from.mScanPercentInterval)
, x5c_(from.x7c_)
, x60_(from.x80_)
, x64_(from.x84_)
, x68_(from.x88_)
, x6c_(NTypedefToMP1Type::SLdrColorToColor4f(from.x50_))
, x7c_(from.x8c_)
, x80_(from.x90_)
, x84_(from.x94_)
, x88_(from.x98_)
, x8c_(from.x9c_)
, x90_(from.xa0_)
, x98_(from.x60_) {}
