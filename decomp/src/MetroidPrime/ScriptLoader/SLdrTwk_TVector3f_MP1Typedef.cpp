// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TVector3f_MP1Typedef.hpp"

SLdrTwk_TVector3f_MP1Typedef::SLdrTwk_TVector3f_MP1Typedef()
: mX(-0.45f)
, mY(0.075f)
, mZ(-0.175f) {}

SLdrTwk_TVector3f_MP1Typedef::~SLdrTwk_TVector3f_MP1Typedef() {}

void SLdrTwk_TVector3f_MP1Typedef::Load(SLdrTwk_TVector3f_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9aea3bfe:
      to.mX = in.ReadReal32();
      break;
    case 0xd4f054c9:
      to.mY = in.ReadReal32();
      break;
    case 0x37d7aaa0:
      to.mZ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TVector3f_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_TVector3f_MP1Typedef::DeepCopyTo(const SLdrTwk_TVector3f_MP1Typedef& from, SLdrTwk_TVector3f_MP1Typedef& to) {
  to.mX = from.mX;
  to.mY = from.mY;
  to.mZ = from.mZ;
}

SLdrTwk_TVector3f_MP1Typedef SLdrTwk_TVector3f_MP1Typedef::MakeCopy(const SLdrTwk_TVector3f_MP1Typedef& from) {
  SLdrTwk_TVector3f_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
