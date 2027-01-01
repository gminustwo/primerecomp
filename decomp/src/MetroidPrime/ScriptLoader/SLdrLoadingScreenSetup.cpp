// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLoadingScreenSetup.hpp"

SLdrLoadingScreenSetup::SLdrLoadingScreenSetup()
: mTickerPositionX(0.0f)
, mTickerPositionY(0.0f)
, mTickerPeriod(0.0f)
, mTickerFrameRate(0.0f)
, mFadeTime(1.0f)
, mImageDelay(5.0f)
, mImageFadeInTime(2.0f)
, mImageHoldTime(1.0f)
, mImageFadeOutTime(2.0f)
, mImagePause(1.0f)
, mImageMaxAlpha(0.8f)
, mStaticFadeTime(0.5f)
, mStaticFrameRate(0.0f)
, mScreenWidth(1280)
, mScreenHeight(720) {}

SLdrLoadingScreenSetup::~SLdrLoadingScreenSetup() {}

void SLdrLoadingScreenSetup::Load(SLdrLoadingScreenSetup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf669b2f0:
      NScriptLoader::LoadValues(to.mTickerImages, in, context);
      break;
    case 0xa88612ca:
      NScriptLoader::LoadStructures(to.mAreaImages, in, context);
      break;
    case 0x980af56c:
      NScriptLoader::LoadValues(to.mStaticImages, in, context);
      break;
    case 0x32d3b3a4:
      to.mTickerPositionX = in.ReadReal32();
      break;
    case 0xc2bcad6b:
      to.mTickerPositionY = in.ReadReal32();
      break;
    case 0xa518961b:
      to.mTickerPeriod = in.ReadReal32();
      break;
    case 0x18e450bf:
      to.mTickerFrameRate = in.ReadReal32();
      break;
    case 0x0b6c3a5c:
      to.mFadeTime = in.ReadReal32();
      break;
    case 0xcb01cf3b:
      to.mImageDelay = in.ReadReal32();
      break;
    case 0xfb9a7905:
      to.mImageFadeInTime = in.ReadReal32();
      break;
    case 0x55d2dad7:
      to.mImageHoldTime = in.ReadReal32();
      break;
    case 0x3745885e:
      to.mImageFadeOutTime = in.ReadReal32();
      break;
    case 0x9a88af35:
      to.mImagePause = in.ReadReal32();
      break;
    case 0x07217271:
      to.mImageMaxAlpha = in.ReadReal32();
      break;
    case 0xd704f429:
      to.mStaticFadeTime = in.ReadReal32();
      break;
    case 0xdc183613:
      to.mStaticFrameRate = in.ReadReal32();
      break;
    case 0x81ca5e98:
      to.mScreenWidth = in.ReadInt32();
      break;
    case 0xff4738d0:
      to.mScreenHeight = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLoadingScreenSetup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf669b2f0:
      NScriptLoader::AddValuesSize< CObjectId >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xa88612ca:
      NScriptLoader::AddListSize< SLdrLoadingScreenAreaImage >(size, in);
      break;
    case 0x980af56c:
      NScriptLoader::AddValuesSize< CObjectId >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLoadingScreenSetup::DeepCopyTo(const SLdrLoadingScreenSetup& from, SLdrLoadingScreenSetup& to) {
  to.mTickerImages = from.mTickerImages;
  NScriptLoader::DeepCopy(from.mAreaImages, to.mAreaImages);
  to.mStaticImages = from.mStaticImages;
  to.mTickerPositionX = from.mTickerPositionX;
  to.mTickerPositionY = from.mTickerPositionY;
  to.mTickerPeriod = from.mTickerPeriod;
  to.mTickerFrameRate = from.mTickerFrameRate;
  to.mFadeTime = from.mFadeTime;
  to.mImageDelay = from.mImageDelay;
  to.mImageFadeInTime = from.mImageFadeInTime;
  to.mImageHoldTime = from.mImageHoldTime;
  to.mImageFadeOutTime = from.mImageFadeOutTime;
  to.mImagePause = from.mImagePause;
  to.mImageMaxAlpha = from.mImageMaxAlpha;
  to.mStaticFadeTime = from.mStaticFadeTime;
  to.mStaticFrameRate = from.mStaticFrameRate;
  to.mScreenWidth = from.mScreenWidth;
  to.mScreenHeight = from.mScreenHeight;
}

SLdrLoadingScreenSetup SLdrLoadingScreenSetup::MakeCopy(const SLdrLoadingScreenSetup& from) {
  SLdrLoadingScreenSetup copy;
  DeepCopyTo(from, copy);
  return copy;
}
