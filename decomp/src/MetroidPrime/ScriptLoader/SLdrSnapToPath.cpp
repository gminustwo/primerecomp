// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSnapToPath.hpp"

SLdrSnapToPath::SLdrSnapToPath()
: x8_(CVector3f(0.0f, 1.0f, 0.0f))
, x14_(0)
, x18_(0)
, x1c_(false)
, x1d_(false)
, x1e_(false)
, x1f_(false) {}

SLdrSnapToPath::~SLdrSnapToPath() {}

void SLdrSnapToPath::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSnapToPath::Load(SLdrSnapToPath& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7b8c1ef3:
      to.x8_ = CVector3f(in);
      break;
    case 0xed7f8b1b:
      to.x14_ = in.ReadUint32();
      break;
    case 0xe6490062:
      to.x18_ = in.ReadUint32();
      break;
    case 0xf954fdfc:
      to.x1c_ = in.ReadBool();
      break;
    case 0x2c7d4dd6:
      to.x1d_ = in.ReadBool();
      break;
    case 0x853441d4:
      to.x1e_ = in.ReadBool();
      break;
    case 0xb003d30f:
      to.x1f_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSnapToPath::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSnapToPath::DeepCopyTo(const SLdrSnapToPath& from, SLdrSnapToPath& to) {
  to.x8_ = from.x8_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x1d_ = from.x1d_;
  to.x1e_ = from.x1e_;
  to.x1f_ = from.x1f_;
}

SLdrSnapToPath SLdrSnapToPath::MakeCopy(const SLdrSnapToPath& from) {
  SLdrSnapToPath copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSnapToPath);
