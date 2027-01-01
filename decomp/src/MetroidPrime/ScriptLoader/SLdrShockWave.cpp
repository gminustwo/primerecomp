// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrShockWave.hpp"

SLdrShockWave::SLdrShockWave()
: x8_(CObjectId::Invalid())
, x18_(1e+01f)
, x1c_(0.5f)
, x20_(0)
, x24_(1.0f)
, x28_(1.8e+02f)
, x2c_(5.0f)
, x30_(0)
, x34_(0.5f)
, x38_(6e+01f)
, x3c_(false)
, x3d_(false)
, x3e_(false) {}

SLdrShockWave::~SLdrShockWave() {}

void SLdrShockWave::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrShockWave::Load(SLdrShockWave& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x276d29db:
      to.x8_ = CObjectId(in);
      break;
    case 0x907241cd:
      to.x18_ = in.ReadReal32();
      break;
    case 0xcf5e0ca9:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x76179f4f:
      to.x20_ = in.ReadUint32();
      break;
    case 0xb81ef4ac:
      to.x24_ = in.ReadReal32();
      break;
    case 0x06a228a5:
      to.x28_ = in.ReadReal32();
      break;
    case 0x1f25200e:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x313cfa67:
      to.x30_ = in.ReadUint32();
      break;
    case 0x39f8ef0f:
      to.x34_ = in.ReadReal32();
      break;
    case 0xaf6b3e0b:
      to.x38_ = in.ReadReal32();
      break;
    case 0x7d86cd89:
      to.x3c_ = in.ReadBool();
      break;
    case 0x3619a134:
      to.x3d_ = in.ReadBool();
      break;
    case 0x46a2e381:
      to.x3e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrShockWave::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrShockWave::DeepCopyTo(const SLdrShockWave& from, SLdrShockWave& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x3d_ = from.x3d_;
  to.x3e_ = from.x3e_;
}

SLdrShockWave SLdrShockWave::MakeCopy(const SLdrShockWave& from) {
  SLdrShockWave copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrShockWave);
