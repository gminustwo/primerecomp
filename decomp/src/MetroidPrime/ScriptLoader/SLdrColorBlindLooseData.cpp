// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorBlindLooseData.hpp"

SLdrColorBlindLooseData::SLdrColorBlindLooseData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(CObjectId::Invalid())
, x50_(CObjectId::Invalid())
, x60_(CObjectId::Invalid())
, x70_(CObjectId::Invalid())
, x80_(CObjectId::Invalid())
, x90_(CObjectId::Invalid()) {}

SLdrColorBlindLooseData::~SLdrColorBlindLooseData() {}

void SLdrColorBlindLooseData::Load(SLdrColorBlindLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x22c34370:
      to.x0_ = CObjectId(in);
      break;
    case 0x1068f112:
      to.x10_ = CObjectId(in);
      break;
    case 0x152eb31f:
      to.x20_ = CObjectId(in);
      break;
    case 0xde38c4d1:
      to.x30_ = CObjectId(in);
      break;
    case 0x25db9bdf:
      to.x40_ = CObjectId(in);
      break;
    case 0x19814de9:
      to.x50_ = CObjectId(in);
      break;
    case 0xdab86922:
      to.x60_ = CObjectId(in);
      break;
    case 0xbd3c3c6d:
      to.x70_ = CObjectId(in);
      break;
    case 0x2848fdee:
      to.x80_ = CObjectId(in);
      break;
    case 0xdc2c0ded:
      to.x90_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorBlindLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrColorBlindLooseData::DeepCopyTo(const SLdrColorBlindLooseData& from, SLdrColorBlindLooseData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x60_ = from.x60_;
  to.x70_ = from.x70_;
  to.x80_ = from.x80_;
  to.x90_ = from.x90_;
}

SLdrColorBlindLooseData SLdrColorBlindLooseData::MakeCopy(const SLdrColorBlindLooseData& from) {
  SLdrColorBlindLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
