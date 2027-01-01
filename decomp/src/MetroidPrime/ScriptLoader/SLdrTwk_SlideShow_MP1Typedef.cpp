// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_SlideShow_MP1Typedef.hpp"

SLdrTwk_SlideShow_MP1Typedef::SLdrTwk_SlideShow_MP1Typedef()
: mPakName(rstl::string_l("SlideShow"))
, mFontAssetName(rstl::string_l("FONT_Deface14B_O"))
, x60_(rstl::string_l("STRG_SlideShow"))
, mScanPercentInterval(5e+01f)
, x7c_(5e+01f)
, x80_(1e+01f)
, x84_(1e+01f)
, x88_(3.0f)
, x8c_(1.0f)
, x90_(0.5f)
, x94_(3.0f)
, x98_(0.5f)
, x9c_(0.001f)
, xa0_(2.0f) {}

SLdrTwk_SlideShow_MP1Typedef::~SLdrTwk_SlideShow_MP1Typedef() {}

void SLdrTwk_SlideShow_MP1Typedef::Load(SLdrTwk_SlideShow_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6d9fdced:
      to.mPakName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x25214a41:
      to.mFontAssetName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3194d986:
      SLdrColor_MP1Typedef::Load(to.mFontColor, in, context);
      break;
    case 0x1c0bd2b6:
      SLdrColor_MP1Typedef::Load(to.mOutlineColor, in, context);
      break;
    case 0xd6ccd67a:
      SLdrColor_MP1Typedef::Load(to.x50_, in, context);
      break;
    case 0x596ff8f6:
      to.x60_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xfa68bc9d:
      to.mScanPercentInterval = in.ReadReal32();
      break;
    case 0xb0552c37:
      to.x7c_ = in.ReadReal32();
      break;
    case 0xf4a67473:
      to.x80_ = in.ReadReal32();
      break;
    case 0x40848347:
      to.x84_ = in.ReadReal32();
      break;
    case 0x2fc2b855:
      to.x88_ = in.ReadReal32();
      break;
    case 0x7a3dc02c:
      to.x8c_ = in.ReadReal32();
      break;
    case 0x6939806a:
      to.x90_ = in.ReadReal32();
      break;
    case 0xfc90de11:
      to.x94_ = in.ReadReal32();
      break;
    case 0x1e6341b3:
      to.x98_ = in.ReadReal32();
      break;
    case 0xd8239278:
      to.x9c_ = in.ReadReal32();
      break;
    case 0xb55a4ac5:
      to.xa0_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_SlideShow_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3194d986:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1c0bd2b6:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd6ccd67a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_SlideShow_MP1Typedef::DeepCopyTo(const SLdrTwk_SlideShow_MP1Typedef& from, SLdrTwk_SlideShow_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mPakName, to.mPakName);
  NScriptLoader::DeepCopy(from.mFontAssetName, to.mFontAssetName);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mFontColor, to.mFontColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOutlineColor, to.mOutlineColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x50_, to.x50_);
  NScriptLoader::DeepCopy(from.x60_, to.x60_);
  to.mScanPercentInterval = from.mScanPercentInterval;
  to.x7c_ = from.x7c_;
  to.x80_ = from.x80_;
  to.x84_ = from.x84_;
  to.x88_ = from.x88_;
  to.x8c_ = from.x8c_;
  to.x90_ = from.x90_;
  to.x94_ = from.x94_;
  to.x98_ = from.x98_;
  to.x9c_ = from.x9c_;
  to.xa0_ = from.xa0_;
}

SLdrTwk_SlideShow_MP1Typedef SLdrTwk_SlideShow_MP1Typedef::MakeCopy(const SLdrTwk_SlideShow_MP1Typedef& from) {
  SLdrTwk_SlideShow_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
