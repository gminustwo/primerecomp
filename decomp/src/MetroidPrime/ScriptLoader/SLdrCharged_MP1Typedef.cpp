// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCharged_MP1Typedef.hpp"

SLdrCharged_MP1Typedef::SLdrCharged_MP1Typedef()
: mPower(1)
, mIce(1)
, mWave(1)
, mPlasma(1)
, mDeflection(0)
, x14_(true) {}

SLdrCharged_MP1Typedef::~SLdrCharged_MP1Typedef() {}

void SLdrCharged_MP1Typedef::Load(SLdrCharged_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5595d105:
      to.mPower = in.ReadInt32();
      break;
    case 0x8dea0af4:
      to.mIce = in.ReadInt32();
      break;
    case 0x4c2c9793:
      to.mWave = in.ReadInt32();
      break;
    case 0x6316e645:
      to.mPlasma = in.ReadInt32();
      break;
    case 0xc5ac6dbc:
      to.mDeflection = in.ReadInt32();
      break;
    case 0xa4f36003:
      to.x14_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCharged_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCharged_MP1Typedef::DeepCopyTo(const SLdrCharged_MP1Typedef& from, SLdrCharged_MP1Typedef& to) {
  to.mPower = from.mPower;
  to.mIce = from.mIce;
  to.mWave = from.mWave;
  to.mPlasma = from.mPlasma;
  to.mDeflection = from.mDeflection;
  to.x14_ = from.x14_;
}

SLdrCharged_MP1Typedef SLdrCharged_MP1Typedef::MakeCopy(const SLdrCharged_MP1Typedef& from) {
  SLdrCharged_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
