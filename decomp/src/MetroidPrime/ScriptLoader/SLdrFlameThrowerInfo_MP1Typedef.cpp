// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlameThrowerInfo_MP1Typedef.hpp"

SLdrFlameThrowerInfo_MP1Typedef::SLdrFlameThrowerInfo_MP1Typedef()
: mFlameFxId(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, mAttributes(0)
, mLength(10)
, x28_(0.1f)
, x2c_(2e+01f)
, x30_(1.0f)
, x34_(true) {}

SLdrFlameThrowerInfo_MP1Typedef::~SLdrFlameThrowerInfo_MP1Typedef() {}

void SLdrFlameThrowerInfo_MP1Typedef::Load(SLdrFlameThrowerInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01246c1e:
      to.mFlameFxId = CObjectId(in);
      break;
    case 0x44e11576:
      to.x10_ = CObjectId(in);
      break;
    case 0x429c16e5:
      to.mAttributes = in.ReadInt32();
      break;
    case 0x7edd6308:
      to.mLength = in.ReadInt32();
      break;
    case 0x85fcb745:
      to.x28_ = in.ReadReal32();
      break;
    case 0x05419a63:
      to.x2c_ = in.ReadReal32();
      break;
    case 0xe794174b:
      to.x30_ = in.ReadReal32();
      break;
    case 0xeaeae7d6:
      to.x34_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlameThrowerInfo_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlameThrowerInfo_MP1Typedef::DeepCopyTo(const SLdrFlameThrowerInfo_MP1Typedef& from, SLdrFlameThrowerInfo_MP1Typedef& to) {
  to.mFlameFxId = from.mFlameFxId;
  to.x10_ = from.x10_;
  to.mAttributes = from.mAttributes;
  to.mLength = from.mLength;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
}

SLdrFlameThrowerInfo_MP1Typedef SLdrFlameThrowerInfo_MP1Typedef::MakeCopy(const SLdrFlameThrowerInfo_MP1Typedef& from) {
  SLdrFlameThrowerInfo_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
