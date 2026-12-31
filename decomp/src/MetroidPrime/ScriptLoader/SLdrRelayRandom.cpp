// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayRandom.hpp"

SLdrRelayRandom::SLdrRelayRandom()
: x8_(50)
, xc_(1)
, x10_(1)
, x14_(50)
, x18_(50)
, x1c_(false)
, x1d_(false)
, x1e_(false)
, x1f_(false)
, x20_(false) {}

SLdrRelayRandom::~SLdrRelayRandom() {}

void SLdrRelayRandom::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayRandom::Load(SLdrRelayRandom& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa4c065db:
      to.x8_ = in.ReadInt32();
      break;
    case 0x2fb6bb5e:
      to.xc_ = in.ReadInt32();
      break;
    case 0xe43dae98:
      to.x10_ = in.ReadInt32();
      break;
    case 0xc5dab447:
      to.x14_ = in.ReadInt32();
      break;
    case 0x9c327fdf:
      to.x18_ = in.ReadInt32();
      break;
    case 0x2be9fabc:
      to.x1c_ = in.ReadBool();
      break;
    case 0x95934127:
      to.x1d_ = in.ReadBool();
      break;
    case 0x884d7a28:
      to.x1e_ = in.ReadBool();
      break;
    case 0x05c8faba:
      to.x1f_ = in.ReadBool();
      break;
    case 0x2360e302:
      to.x20_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayRandom::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelayRandom::DeepCopyTo(const SLdrRelayRandom& from, SLdrRelayRandom& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x1d_ = from.x1d_;
  to.x1e_ = from.x1e_;
  to.x1f_ = from.x1f_;
  to.x20_ = from.x20_;
}

SLdrRelayRandom SLdrRelayRandom::MakeCopy(const SLdrRelayRandom& from) {
  SLdrRelayRandom copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayRandom);
