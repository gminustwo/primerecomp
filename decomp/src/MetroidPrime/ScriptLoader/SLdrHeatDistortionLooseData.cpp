// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHeatDistortionLooseData.hpp"

SLdrHeatDistortionLooseData::SLdrHeatDistortionLooseData()
: mTexture(CObjectId::Invalid())
, mSpeedX(0.0f)
, mSpeedY(0.0f)
, mScale(1.0f)
, x1c_(1.0f) {}

SLdrHeatDistortionLooseData::~SLdrHeatDistortionLooseData() {}

void SLdrHeatDistortionLooseData::Load(SLdrHeatDistortionLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c487ff6:
      to.mTexture = CObjectId(in);
      break;
    case 0x98ec8dff:
      to.mSpeedX = in.ReadReal32();
      break;
    case 0xfbffe9d1:
      to.mSpeedY = in.ReadReal32();
      break;
    case 0xe52a4011:
      to.mScale = in.ReadReal32();
      break;
    case 0xf68ad363:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHeatDistortionLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHeatDistortionLooseData::DeepCopyTo(const SLdrHeatDistortionLooseData& from, SLdrHeatDistortionLooseData& to) {
  to.mTexture = from.mTexture;
  to.mSpeedX = from.mSpeedX;
  to.mSpeedY = from.mSpeedY;
  to.mScale = from.mScale;
  to.x1c_ = from.x1c_;
}

SLdrHeatDistortionLooseData SLdrHeatDistortionLooseData::MakeCopy(const SLdrHeatDistortionLooseData& from) {
  SLdrHeatDistortionLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
