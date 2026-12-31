// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrStreamedMovie.hpp"

SLdrStreamedMovie::SLdrStreamedMovie()
: x8_(CObjectId::Invalid())
, x18_(1.0f)
, x1c_(0.0f)
, x20_(0)
, x24_(0)
, x28_(false)
, x29_(false)
, x2a_(false) {}

SLdrStreamedMovie::~SLdrStreamedMovie() {}

void SLdrStreamedMovie::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrStreamedMovie::Load(SLdrStreamedMovie& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaed1ca4b:
      to.x8_ = CObjectId(in);
      break;
    case 0x769afb75:
      to.x18_ = in.ReadReal32();
      break;
    case 0x89390df2:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x27646a78:
      to.x20_ = in.ReadUint32();
      break;
    case 0x334fa053:
      to.x24_ = in.ReadUint32();
      break;
    case 0xd70874ad:
      to.x28_ = in.ReadBool();
      break;
    case 0xb1e9c362:
      to.x29_ = in.ReadBool();
      break;
    case 0xa4c93ce3:
      to.x2a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrStreamedMovie::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrStreamedMovie::DeepCopyTo(const SLdrStreamedMovie& from, SLdrStreamedMovie& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x29_ = from.x29_;
  to.x2a_ = from.x2a_;
}

SLdrStreamedMovie SLdrStreamedMovie::MakeCopy(const SLdrStreamedMovie& from) {
  SLdrStreamedMovie copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrStreamedMovie);
