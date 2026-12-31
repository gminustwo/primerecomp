// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlare1_MP1Typedef.hpp"

SLdrFlare1_MP1Typedef::SLdrFlare1_MP1Typedef()
: mTexture(CObjectId::Invalid())
, mPosition(0.0f)
, mScale(1.0f)
, x28_(true) {}

SLdrFlare1_MP1Typedef::~SLdrFlare1_MP1Typedef() {}

void SLdrFlare1_MP1Typedef::Load(SLdrFlare1_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x170c5d58:
      to.mTexture = CObjectId(in);
      break;
    case 0x86f3f0ca:
      SLdrColor_MP1Typedef::Load(to.mColor, in, context);
      break;
    case 0xaea33af7:
      to.mPosition = in.ReadReal32();
      break;
    case 0xc29e0d1c:
      to.mScale = in.ReadReal32();
      break;
    case 0x04decba4:
      to.x28_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlare1_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x86f3f0ca:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlare1_MP1Typedef::DeepCopyTo(const SLdrFlare1_MP1Typedef& from, SLdrFlare1_MP1Typedef& to) {
  to.mTexture = from.mTexture;
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColor, to.mColor);
  to.mPosition = from.mPosition;
  to.mScale = from.mScale;
  to.x28_ = from.x28_;
}

SLdrFlare1_MP1Typedef SLdrFlare1_MP1Typedef::MakeCopy(const SLdrFlare1_MP1Typedef& from) {
  SLdrFlare1_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
